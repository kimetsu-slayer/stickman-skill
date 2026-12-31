# Stickman Stories PH — Master Roadmap (v4 — C++ `cartoon-shorts` Engine Locked)

> **Goal:** Magtayo ng high-retention, copyright-safe, scalable **9:16 Portrait 3D-Set Inked Cartoon Storytelling** system sa Pilipinas na kayang mag-cross-post sa **TikTok, Facebook Reels, Instagram Reels, at YouTube Shorts** — powered by **C++20 + OpenGL 4.1 + FFmpeg (`cartoon-shorts` skill)** running with **Gemini**, zero Blender, zero Remotion, zero CapCut, zero AI-video paywalls.

---

## 1. Strategic Overview (The 3-Page Story Portfolio)

| Page | Core Content Niche | Primary Emotion / Trigger | Target Engagement Behavior |
| :--- | :--- | :--- | :--- |
| **Page 1 (`page1-sad`)** | **Real-Life Sad / School Love / Family Stories** *(Pamilya, School Romance, OFW, Breadwinner)* | Luha, Kilig-to-Hugot, Empathy | Shares sa pamilya/friends, Saves, "Relate" comments |
| **Page 2 (`page2-comedy`)** | **Masaya / Relatable Pinoy Comedy** *(Pinoy street/driving chaos, Barkada skits, Awkward moments)* | Tawa, Nostalgia, Relatability | Friend Tags, Barkada Shares, High Completion Rate |
| **Page 3 (`page3-twist`)** | **2nd-Watch Twist Stories** *(Double-meaning stories, Hidden 3D visual clues, Moral dilemmas)* | Curiosity, Shock, Debate | **200%+ Rewatch Rate**, Comment-section decoding |

### Locked Production Rules
- **Animation Engine:** **C++20 + OpenGL 4.1 + FFmpeg** via `cartoon-shorts/scripts/short.py` *(strictly read-only skill; all films live in `films/`)*. Legacy Remotion/Three.js/SVG experiments have been cleanly removed.
- **Format:** `1080×1920` (9:16 Vertical), `30fps`, `libx264` `.mp4` — compiled in optimized mode (`-O2`), multi-core CPU rendering, **one cached `.mp4` per shot** (`films/out/<film>/shots/`) for instant single-shot fixes.
- **Duration & Pacing (LOCKED):** **Story-driven natural duration (zero filler, no rigid minimum)** — tight `45s–75s` for crisp comedy/dual-POV Shorts, or longer when deeper drama/twist arcs earn it (`160–175 WPM`, **`1.5–4.0s` shot cuts**, constant camera creep/motion, eye-leads-head + blink-before-expression acting).
- **Audio & Captions (HARD LOCK):**
  - **ZERO Background Music / Instruments (No BGM).**
  - **Grounded Non-Generic Foley SFX Only** (optional realistic ambient/foley — zero cheesy stock SFX).
  - **Mandatory Audio-Synced Captions:** `1–4 words` per beat at ~70% screen height (`62–78%` band kept clear of faces/hands), script-corrected Taglish spelling.
- **QC Gates:** Text Shot List → Stills (`3–6` self-review rounds) → Contact Sheet (`SHORT sheet`) → Fresh Second-Agent Director Critique (max 2 rounds) → Half-Res Preview (`SHORT preview`) → Final Full HD (`SHORT film`).
- **Copyright-Safe IP Rule:** Scraped PH radio/YouTube channels (**Barangay LS 97.1**, **MOR Entertainment**, **Pinoy Stickman**) are **strictly R&D references**. Every story we write is **100% original IP**.

---

## 2. Locked Tech & Tool Stack (C++ `cartoon-shorts` Pipeline)

| Layer | Tool / Tech | Purpose |
| :--- | :--- | :--- |
| **Animation & 3D Render Engine** | **`cartoon-shorts` (`C++20` via `LLVM-MinGW clang++` + `OpenGL 4.1` + `FFmpeg libx264`)** | Real 3D OpenGL sets, inked 2D full-body characters, cars/weather/lighting, camera paths, per-shot caching, & built-in captions |
| **Director / Scene Authoring** | **Gemini** following `cartoon-shorts/SKILL.md` + `reference/directing.md` + `reference/api.md` | Writes `films/<name>.cpp`, `films/<name>_props.cpp`, and `films/<name>_timing.txt`, runs stills/sheets/critique rounds |
| **Voiceover Options** | **ElevenLabs** *(upgrade to commercial plan before monetization)*, **Google AI Studio TTS**, or open-source **Voicebox** | Crisp `1.02x–1.05x` conversational Taglish narration & character voices |
| **Offline Audio & Word Sync** | Local Python `.venv` (`scripts/audio_sync.py` with `faster-whisper` + `ffprobe` / `ffmpeg silencedetect`) | Exact word timestamps → C++ `f.captions` tuples & exact shot durations aligned to speech pauses |
| **R&D & Data Mining** | Local Python `.venv` (`research/scrapers/` — YouTube Data API v3, `yt-dlp`, Reddit PH) | Outlier scores (`Views ÷ Subs`), viral PH transcripts, & comment-trigger mining |

---

## 3. Clean Workspace Folder Structure

```text
Stickman Stories/
├── README.md                                                                # Quick-start map & SHORT commands
├── ROADMAP.md                                                               # Master roadmap (this file, v4)
├── BRAND_BIBLE.md                                                           # FINALIZED v6 C++ cartoon-shorts & PH rules
├── HANDOFF.md                                                               # Current setup state & immediate next steps
├── how-to-make-viral-ricks-clips-shorts-with-claude-opus-5-6-transcript.txt # Read-only master workflow transcript
├── cartoon-shorts/                                                          # Read-only C++20/OpenGL engine & SKILL.md (DO NOT EDIT!)
├── brand/
│   └── kwentukutu/                                                          # Official Page 2 Brand Kit (@kwentukutu): Profile, Cover, Watermark, Thumbnail Spec & Covers
├── films/                                                                   # ALL our C++ episode films (.cpp, _props.cpp, _timing.txt, out/)
├── assets_ph/                                                               # Reusable Pinoy cast, modular outfits, 3D sets, Jeepney & props (.h)
│   ├── README.md                                                            # Complete Pinoy asset API, catalog, and authoring workflow
│   ├── pinoy_cast.h                                                         # 5 starter Pinoy characters + 8 modular outfits + 4 mix skin tones
│   ├── pinoy_props.h                                                        # Yellow pad, payong, phone, backpack, armchairs, monobloc, spinning fan
│   ├── pinoy_school.h                                                       # School hallway, classroom, & rainy waiting shed
│   ├── pinoy_rooms.h                                                        # Pinoy sala/dining & student bedroom
│   ├── pinoy_vehicles.h                                                     # Driving 3D Philippine Jeepney with spinning wheels & route boards
│   └── pinoy_street.h                                                       # Barangay street, Aling Nena's Sari-Sari Store & utility wires
├── content/
│   ├── MASTER_SCRIPT_GUIDE.md                                               # Story-driven natural duration formula, 1.5–4s shot lists & captions
│   ├── AUDIO_PIPELINE.md                                                    # Voiceover, ffprobe/Whisper sync, zero-BGM rules
│   ├── page1-sad/                                                           # Page 1 episode scripts
│   ├── page2-comedy/                                                        # Page 2 episode scripts
│   └── page3-twist/                                                         # Page 3 episode scripts
├── audio/
│   └── episodes/                                                            # Per-episode voiceover clips + timeline_sync.json
├── scripts/
│   └── audio_sync.py                                                        # Offline Whisper word/timing analyzer
├── research/                                                                # 57-video PH R&D, viral transcripts, hooks, scrapers
├── .venv/                                                                   # Python 3.12 runtime (runs short.py + audio_sync.py + scrapers)
├── .env / .gitignore
```

---

## 4. Phased Execution Plan

### Phase 1: PH Niche R&D & Viral Transcript Analysis *(Completed)*
- [x] Scraped 57 PH YouTube videos (Outlier Scores up to 231x) across Barangay LS 97.1, MOR Entertainment, & PH Stickman channels.
- [x] Analyzed 6 viral PH transcripts (147K–971K views) into `research/insights/{competitor-gaps,hook-bank,story-seeds}.md`.

### Phase 2: Architecture Pivot & Workspace Cleanup *(Completed)*
- [x] Tested & evaluated legacy Remotion / Three.js / SVG prototypes → identified need for true 3D sets, fast per-shot caching, and studio-grade toon cartoon quality.
- [x] Adopted **`cartoon-shorts` (C++20 / OpenGL 4.1 + FFmpeg)** + Ricks Clips multi-agent polish workflow.
- [x] Cleaned up legacy `engine/` Remotion bloat, relocated reusable `audio/` & `scripts/`, created clean `films/` workspace, and locked all v6 documentation.

### Phase 3: C++ Environment Setup & First Gemini-Directed `cartoon-shorts` Film *(Current Phase)*
- [x] Install missing Windows dependencies (`LLVM-MinGW` C++20 compiler & `Gyan.FFmpeg`) and verify 100% green `short.py check` (`NVIDIA GeForce RTX 3060 Ti`, OpenGL 4.1.0!).
- [x] Run a quick **Gemini Capability Benchmark** (`films/pa_cool_test.cpp`: `SHORT stills` → `SHORT sheet` → second-agent director critique → `SHORT film` 1080×1920 30fps master approved!).
- [x] Build & visually verify the **Modular Custom Pinoy Cast Library** (`assets_ph/pinoy_cast.h` + `films/pinoy_cast_sheet.cpp`: 5 Pinoy characters, 8 swappable outfits, 4 mix skin tones, 100% built-in engine animation inherited).
- [x] Build & visually verify **All 4 Reusable Pinoy 3D Set & Prop Packs** (`assets_ph/{pinoy_props,pinoy_school,pinoy_rooms,pinoy_vehicles,pinoy_street}.h` + `films/pinoy_sets_sheet.cpp`: 6 complete 3D sets + interactive props + driving 3D Jeepney!).
- [x] Brainstorm, script, and produce our **first voiced Pinoy episode** (`films/ep001_nakatitig.cpp` → `films/out/ep001_nakatitig/ep001_nakatitig.mp4`: `1080×1920 30fps`, `73.00s`, Format A Dual-POV Rom-Com *"Lagi Siyang Nakatitig Sa'kin"*, Google AI Studio Multi-Speaker TTS + grounded foley SFX + zero BGM + synced captions + full 6-Gate QC!).

### Phase 4: Facebook Launch (`Kwentukutu`), 30-Day Consistency & Community Story Flywheel *(Current Phase!)*
- [x] Finalize unique Page 2 brand identity (**`Kwentukutu` / `@kwentukutu`** — *"Kwento ko 'to!"*), build cohesive 3D C++ Profile Photo, Cover Photo, reusable `@kwentukutu` watermark, and locked Split-Frame Thumbnail Design System (`brand/kwentukutu/BRAND_DESIGN_SYSTEM.md`).
- [x] Publish **Episode 1 (`"Lagi Siyang Nakatitig Sa'kin"`)** live as a copyright-clean 9:16 HD Facebook Reel (`facebook.com/kwentukutu`)!
- [ ] Post **3–4 Reels/week** on `Kwentukutu` (anthology Pinoy comedy with varied characters/sets from `assets_ph/`) + mandatory **Pinned Comment Question** + cross-post to TikTok, IG Reels, & YouTube Shorts.
- [ ] Weekly Analytics Review (3-Second Hold >70%, Completion >80%, Rewatch & Comment Triggers) + expand into sibling pages (Page 1 Drama / Page 3 Twist) & Google Form Anonymous Listener Story Submission Flywheel.
