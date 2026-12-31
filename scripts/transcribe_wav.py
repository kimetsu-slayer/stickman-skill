"""
Reusable 16kHz NumPy Offline Word-Timestamp Transcriber for Stickman Stories PH / Kwentukutu.
Avoids PyAV metadata_errors mismatch in .venv by decoding WAV via Python's stdlib wave + numpy.

Usage:
  .venv\Scripts\python.exe scripts\transcribe_wav.py audio\episodes\p2-ep002\voice.wav
"""
import argparse
import json
import wave
from pathlib import Path
import numpy as np
from faster_whisper import WhisperModel


def main() -> None:
    ap = argparse.ArgumentParser(description="Extract word-level timestamps from a single-file WAV voiceover.")
    ap.add_argument("wav_path", help="Path to input .wav file")
    ap.add_argument("--model", default="base", help="Whisper model size: tiny, base, small (default: base)")
    ap.add_argument("--language", default="tl", help="Language hint (default: tl)")
    ap.add_argument("--out", default="", help="Optional output JSON path (default: words.json next to wav)")
    args = ap.parse_args()

    p = Path(args.wav_path)
    if not p.exists():
        raise SystemExit(f"WAV file not found: {p}")

    with wave.open(str(p), "rb") as wf:
        sr = wf.getframerate()
        ch = wf.getnchannels()
        nf = wf.getnframes()
        raw = wf.readframes(nf)
        dur = nf / float(sr)

    pcm = np.frombuffer(raw, dtype=np.int16).astype(np.float32) / 32768.0
    if ch > 1:
        pcm = pcm.reshape(-1, ch).mean(axis=1)

    n16 = int(round(len(pcm) * 16000.0 / sr))
    samples = np.interp(
        np.linspace(0.0, 1.0, n16, endpoint=False),
        np.linspace(0.0, 1.0, len(pcm), endpoint=False),
        pcm,
    ).astype(np.float32)

    print(f"WAV: {dur:.3f}s  sr={sr}  ch={ch}")
    model = WhisperModel(args.model, device="cpu", compute_type="int8")
    segs, _ = model.transcribe(samples, language=args.language, word_timestamps=True, vad_filter=False)
    out = [
        {"w": w.word.strip(), "s": round(w.start, 3), "e": round(w.end, 3)}
        for seg in segs
        for w in (seg.words or [])
        if w.word.strip()
    ]

    out_path = Path(args.out) if args.out else p.parent / "words.json"
    out_path.write_text(json.dumps(out, ensure_ascii=False, indent=2), encoding="utf-8")
    print(f"Saved {len(out)} words -> {out_path}")
    for x in out:
        print(f"{x['s']:6.2f} - {x['e']:6.2f}  {x['w']}")


if __name__ == "__main__":
    main()
