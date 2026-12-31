# Audio, Voiceover & Caption Sync Pipeline (`cartoon-shorts` C++ Edition)

> **Goal:** Crisp multi-character Taglish voiceovers → **exact word-level timestamps & pause detection** (`ffprobe` + `ffmpeg silencedetect` + local `scripts/audio_sync.py`) → frame-accurate C++ shot timing, character acting beats, & built-in captions via `cartoon-shorts/scripts/short.py` — **zero CapCut, zero BGM instruments, zero generic stock SFX!**

---

## 1. Audio & Subtitle Lock Rules (HARD LOCK — NON-NEGOTIABLE)

1. **LOCK RULE #1 — ZERO Background Music / Instruments (No BGM):**
   - Huwag maglagay ng piano, guitar, synth, o anumang musical instrument tracks.
2. **LOCK RULE #2 — Grounded Non-Generic Foley SFX Only:**
   - Pwede ang subtle, realistic scene-specific foley/ambient sounds (hal. paper rustle/tear, soft rain, footsteps, car engine, distant school bell) — **strictly NO generic/cheesy stock SFX** (walang cartoon boings, generic whooshes, artificial pops).
3. **LOCK RULE #3 — Fast Voice Pacing & Tight Pauses:**
   - Target speaking cadence: **`160–175 WPM`** (`ElevenLabs Speed 1.02x–1.05x`), tight `0.10s–0.18s` clip gaps, with one intentional `0.45s–0.5s` quiet beat right before the climax/punchline.
4. **LOCK RULE #4 — Mandatory Audio-Synced Captions (62–78% Band):**
   - `1–4 words` at a time (~3 caption beats/sec, zero gaps), **always corrected against the approved Taglish script** (never raw Whisper typos!).
   - Rendered cleanly at ~70% screen height via `cartoon-shorts` `f.captions` — keep faces, eyes, and hands out of the `62–78%` band.
5. **Visual-First Prototype Option:**
   - Pwede muna mag-render nang **walang voiceover** (`SHORT preview films/<name>.cpp`) para i-check ang full-body acting, camera angles, at pacing bago mag-record ng boses.

---

## 2. Directory Layout (`audio/`)

```text
audio/
├── sfx/                         # Optional grounded non-generic foley only (no BGM!)
└── episodes/
    └── <episode-id>/            # e.g., p1-ep001, p1-ep002
        ├── 01_narrator.mp3      # Individual voice clips (or single master voice.mp3)
        ├── ...
        ├── voice_master.mp3     # Stitched master voice track passed to --voice
        └── timeline_sync.json   # Word & pause timing map from scripts/audio_sync.py
```

---

## 3. Step-by-Step Voice-to-Film Workflow (C++ `cartoon-shorts`)

1. **Choose Voice Source:**
   - **ElevenLabs Web App** *(best quality; upgrade to commercial Starter/Creator plan before monetizing public uploads)*
   - **Free / Open Alternatives (from reference transcript):** **Google AI Studio TTS** or open-source **Voicebox** (local voice cloning / pre-built voices).
2. **Analyze Exact Length & Pauses:**
   - Single recording:
     ```powershell
     ffprobe -v error -show_entries format=duration -of csv=p=0 "audio\episodes\<id>\voice_master.mp3"
     ffmpeg -i "audio\episodes\<id>\voice_master.mp3" -af silencedetect=noise=-35dB:d=0.2 -f null -
     ```
   - Multi-clip `NN_<speaker>.mp3` folder: run offline Whisper word-timing via `.\.venv\Scripts\python.exe scripts\audio_sync.py --episode <id>` (and align/correct any Taglish Whisper typos against the approved script before pasting into `f.captions`).
3. **Align Shot Cuts & Reactions to Exact Words:**
   - Set shot durations in `films/<name>_timing.txt` so each cut lands cleanly on a new thought/pause.
   - Trigger `.face`, `.gaze`, `.pop`, and `.talk` keys on the exact second the key word is spoken.
4. **Render Final Video with Voice:**
   ```powershell
   .\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" film "films\<name>.cpp" --voice "audio\episodes\<id>\voice_master.mp3"
   ```

---

## 4. Voice Consistency Registry

| Role / Page | Voice Tool & Voice Name | Settings | Tone Notes |
| :--- | :--- | :--- | :--- |
| **Page 1 Narrator (Sad / School Love)** | *(TBD — ElevenLabs / AI Studio / Voicebox)* | `Speed 1.02x–1.05x` | Warm, sincere conversational Taglish storyteller |
| **Page 2 Narrator (Comedy)** | *(TBD)* | `Speed 1.05x` | Energetic, witty, fast-paced barkada vibe |
| **Page 3 Narrator (2nd-Watch Twist)** | *(TBD)* | `Speed 1.02x` | Crisp, grounded, subtle mystery tension |
| **p1-ep001 Prototype Clips (Saved)** | ElevenLabs Free-tier test (`audio/episodes/p1-ep001/`) | Multilingual v2 (`Stability 45%`, `Speed 0.95x`) | Saved reference clips for Migo & Nanay Elena |
