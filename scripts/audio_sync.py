"""
Local Offline Audio Auto-Sync Pipeline for Stickman Stories PH
--------------------------------------------------------------
Reads manually downloaded ElevenLabs MP3 clips named `NN_<speaker>.mp3`
from `engine/public/audio/episodes/<episode-id>/`, stitches their timeline
automatically, extracts:
  1. Exact duration & start/end frame per clip (with natural pauses)
  2. Per-character speaker routing (`narrator`, `migo`, `nanay`, `tatay`, etc.)
  3. 30fps RMS lip-sync envelope (`mouthOpen` array 0.0..1.0)
  4. Exact word-level timestamps via offline `faster-whisper` (free, no API!)

Outputs: `audio/episodes/<episode-id>/timeline_sync.json`

Usage:
  .venv\\Scripts\\python.exe scripts\\audio_sync.py --episode p1-ep001
  .venv\\Scripts\\python.exe scripts\\audio_sync.py --episode p1-ep001 --model base
  .venv\\Scripts\\python.exe scripts\\audio_sync.py --episode p1-ep001 --no-whisper
"""

import argparse
import json
import re
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple

import av
import numpy as np

PROJECT_ROOT = Path(__file__).resolve().parent.parent
EPISODES_AUDIO_DIR = PROJECT_ROOT / "audio" / "episodes"
CONTENT_DIR = PROJECT_ROOT / "content"

CLIP_PATTERN = re.compile(r"^(\d{2})_([a-z0-9-]+)\.mp3$", re.IGNORECASE)


def decode_mp3_mono(mp3_path: Path, target_sr: int = 16000) -> Tuple[np.ndarray, float]:
    """Decode any MP3 into mono float32 samples at target_sr using bundled PyAV/FFmpeg."""
    container = av.open(str(mp3_path))
    audio_stream = next((s for s in container.streams if s.type == "audio"), None)
    if audio_stream is None:
        raise RuntimeError(f"No audio stream found in {mp3_path}")

    resampler = av.AudioResampler(format="flt", layout="mono", rate=target_sr)
    chunks: List[np.ndarray] = []
    for frame in container.decode(audio_stream):
        resampled = resampler.resample(frame)
        if resampled is None:
            continue
        frames_out = resampled if isinstance(resampled, list) else [resampled]
        for rf in frames_out:
            arr = rf.to_ndarray()
            chunks.append(arr.reshape(-1))
    container.close()

    if not chunks:
        return np.zeros(0, dtype=np.float32), 0.0
    samples = np.concatenate(chunks).astype(np.float32)
    duration_sec = float(len(samples)) / float(target_sr)
    return samples, duration_sec


def compute_lipsync_envelope(samples: np.ndarray, sr: int, fps: int) -> List[float]:
    """Compute smoothed 0.0..1.0 per-frame mouthOpen envelope from audio RMS energy."""
    if len(samples) == 0:
        return []
    frame_samples = max(1, int(sr / fps))
    num_frames = max(1, int(np.ceil(len(samples) / frame_samples)))
    rms_vals = np.zeros(num_frames, dtype=np.float32)

    for i in range(num_frames):
        s0 = i * frame_samples
        s1 = min(len(samples), s0 + frame_samples)
        seg = samples[s0:s1]
        if len(seg) > 0:
            rms_vals[i] = float(np.sqrt(np.mean(seg * seg)))

    # Normalize robustly using 95th percentile so loud peaks don't crush normal speech
    ref = float(np.percentile(rms_vals, 95)) if np.any(rms_vals > 0) else 1.0
    ref = max(ref, 1e-4)
    norm = np.clip(rms_vals / ref, 0.0, 1.0)
    # Noise gate below 0.09 so mouth closes cleanly during pauses
    norm[norm < 0.09] = 0.0

    # Gentle 3-frame smoothing so mouth motion looks natural, not jittery
    smoothed = np.copy(norm)
    for i in range(1, num_frames - 1):
        smoothed[i] = 0.25 * norm[i - 1] + 0.5 * norm[i] + 0.25 * norm[i + 1]

    return [round(float(v), 3) for v in smoothed]


def find_episode_spec(episode_id: str) -> Optional[Dict[str, Any]]:
    """Search content/ for matching episode scene spec JSON."""
    for p in CONTENT_DIR.rglob("*.json"):
        try:
            data = json.loads(p.read_text(encoding="utf-8"))
            if data.get("episodeId") == episode_id:
                return data
        except Exception:
            continue
    return None


def fallback_word_timings(text: str, duration_sec: float) -> List[Dict[str, Any]]:
    """Evenly distribute fallback script words if Whisper is skipped."""
    words = [w.strip() for w in text.split() if w.strip()]
    if not words or duration_sec <= 0:
        return []
    total_chars = sum(max(2, len(w)) for w in words)
    cur = 0.0
    out = []
    for w in words:
        w_dur = duration_sec * (max(2, len(w)) / total_chars)
        out.append({"word": w, "start": round(cur, 3), "end": round(cur + w_dur, 3)})
        cur += w_dur
    return out


def transcribe_words(model: Any, samples: np.ndarray, language: Optional[str]) -> List[Dict[str, Any]]:
    """Extract word-level timestamps from decoded 16kHz float32 audio using offline faster-whisper."""
    segments, _info = model.transcribe(
        samples,
        language=language,
        word_timestamps=True,
        vad_filter=True,
    )
    words: List[Dict[str, Any]] = []
    for seg in segments:
        if not seg.words:
            continue
        for w in seg.words:
            token = (w.word or "").strip()
            if token:
                words.append({
                    "word": token,
                    "start": round(float(w.start), 3),
                    "end": round(float(w.end), 3),
                })
    return words


def main() -> None:
    parser = argparse.ArgumentParser(description="Local Offline Audio Sync for Stickman Stories PH")
    parser.add_argument("--episode", required=True, help="Episode ID folder name (e.g., p1-ep001)")
    parser.add_argument("--fps", type=int, default=30, help="Target video FPS (default: 30)")
    parser.add_argument("--default-pause", type=float, default=0.35, help="Default pause after each clip in seconds")
    parser.add_argument("--model", default="base", help="faster-whisper model size: tiny, base, small (default: base)")
    parser.add_argument("--language", default="tl", help="Whisper language hint (default: tl for Tagalog/Taglish)")
    parser.add_argument("--no-whisper", action="store_true", help="Skip Whisper and use fallback script text alignment")
    args = parser.parse_args()

    ep_dir = EPISODES_AUDIO_DIR / args.episode
    if not ep_dir.exists():
        raise SystemExit(f"[ERROR] Episode audio folder not found: {ep_dir}")

    mp3_files: List[Tuple[int, str, Path]] = []
    for f in sorted(ep_dir.iterdir()):
        m = CLIP_PATTERN.match(f.name)
        if m:
            mp3_files.append((int(m.group(1)), m.group(2).lower(), f))
    mp3_files.sort(key=lambda x: x[0])

    if not mp3_files:
        raise SystemExit(
            f"[ERROR] No NN_<speaker>.mp3 files found in {ep_dir}\n"
            "Expected files like: 01_narrator.mp3, 02_nanay.mp3, 03_migo.mp3"
        )

    spec = find_episode_spec(args.episode)
    spec_by_file = {c["file"].lower(): c for c in (spec.get("clips", []) if spec else [])}

    whisper_model = None
    if not args.no_whisper:
        try:
            from faster_whisper import WhisperModel
            print(f"[1/3] Loading local offline faster-whisper model '{args.model}' (CPU int8)...")
            whisper_model = WhisperModel(args.model, device="cpu", compute_type="int8")
        except Exception as exc:
            print(f"[WARN] Could not load faster-whisper ({exc}); falling back to script timing.")

    timeline_clips: List[Dict[str, Any]] = []
    cursor_sec = 0.25  # Small 0.25s breath at video start

    print(f"[2/3] Syncing {len(mp3_files)} audio clips for episode '{args.episode}'...")
    for seq_num, speaker, mp3_path in mp3_files:
        samples, dur_sec = decode_mp3_mono(mp3_path, target_sr=16000)
        lip_env = compute_lipsync_envelope(samples, sr=16000, fps=args.fps)
        clip_spec = spec_by_file.get(mp3_path.name.lower(), {})
        pause_after = float(clip_spec.get("pauseAfterSec", args.default_pause))

        if whisper_model is not None:
            local_words = transcribe_words(whisper_model, samples, language=args.language)
        else:
            local_words = fallback_word_timings(clip_spec.get("fallbackText", ""), dur_sec)

        # Shift word timestamps to global episode timeline
        global_words = [
            {
                "word": w["word"],
                "startSec": round(cursor_sec + w["start"], 3),
                "endSec": round(cursor_sec + w["end"], 3),
                "startFrame": int(round((cursor_sec + w["start"]) * args.fps)),
                "endFrame": int(round((cursor_sec + w["end"]) * args.fps)),
            }
            for w in local_words
        ]

        start_frame = int(round(cursor_sec * args.fps))
        end_frame = int(round((cursor_sec + dur_sec) * args.fps))

        timeline_clips.append({
            "seq": seq_num,
            "file": mp3_path.name,
            "publicPath": f"audio/episodes/{args.episode}/{mp3_path.name}",
            "speaker": speaker,
            "startSec": round(cursor_sec, 3),
            "endSec": round(cursor_sec + dur_sec, 3),
            "durationSec": round(dur_sec, 3),
            "startFrame": start_frame,
            "endFrame": end_frame,
            "pauseAfterSec": pause_after,
            "world3D": clip_spec.get("world3D"),
            "cameraShot": clip_spec.get("cameraShot"),
            "highlightWords": clip_spec.get("highlightWords", []),
            "sfx": clip_spec.get("sfx", []),
            "words": global_words,
            "lipSync30fps": lip_env,
        })
        print(f"      {mp3_path.name:18s} | speaker={speaker:9s} | {dur_sec:5.2f}s | words={len(global_words):2d}")
        cursor_sec += dur_sec + pause_after

    total_frames = int(round(cursor_sec * args.fps))
    out_payload = {
        "episodeId": args.episode,
        "fps": args.fps,
        "totalDurationSec": round(cursor_sec, 3),
        "totalFrames": total_frames,
        "bgm": spec.get("bgm") if spec else None,
        "clips": timeline_clips,
    }

    out_path = ep_dir / "timeline_sync.json"
    out_path.write_text(json.dumps(out_payload, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"[3/3] Done! Total length: {cursor_sec:.2f}s ({total_frames} frames @ {args.fps}fps)")
    print(f"      Saved: {out_path}")


if __name__ == "__main__":
    main()
