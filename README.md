# Stickman Stories PH — End-to-End Animated Shorts Studio & Playbook

An end-to-end, AI-agent-friendly production workflow for creating **9:16 Portrait Animated Storytelling Shorts** (Facebook Reels, TikTok, Instagram Reels, YouTube Shorts) using the **C++20 / OpenGL 4.1 `cartoon-shorts` engine**, first-party niche R&D scrapers, modular custom 3D asset libraries, offline Whisper word-level caption sync, and a strict **6-Gate Quality Control** loop.

> [!IMPORTANT]
> **REFERENCE IMPLEMENTATION ONLY — CRITICAL RULE FOR CREATORS & AI AGENTS:**
> Everything specific to **`Kwentukutu` (`@kwentukutu`)** in this repository — including the characters, outfits, and 3D sets in [`assets_ph/`](./assets_ph/README.md), the brand kit in [`brand/kwentukutu/`](./brand/kwentukutu/BRAND_DESIGN_SYSTEM.md), the Episode 1 script/C++ film ([`films/ep001_nakatitig.cpp`](./films/ep001_nakatitig.cpp), [`content/page2-comedy/`](./content/page2-comedy/)), and the distilled story seeds in [`research/insights/`](./research/insights/) — is provided **strictly as a working reference implementation**.
>
> **If you (or your AI agent) are using this repo to launch your own page/channel:**
> 1. **DO NOT reuse `@kwentukutu` characters (`marco`, `claire`, `kuya`, `nanay`, `tatay`, `paolo`, `bea`) verbatim.** Clone the modular pattern in `assets_ph/pinoy_cast.h` and build your own distinct cast (new hairstyles, proportions, color palettes, outfits, and names).
> 2. **DO NOT reuse signature 3D set signage or branding verbatim** (e.g., `"ALING NENA'S SARI-SARI STORE"`, `"CUBAO - QUIAPO"` jeepney signage, or `brand/kwentukutu/` logos/watermarks). Customize store names, color palettes, props, and branding for your own channel.
> 3. **DO NOT copy scripts or unreleased story seeds verbatim.** Run the R&D scrapers to generate fresh insights and write 100% original stories.
> 4. **Why this matters:** Visual overlap across separate pages triggers viewer confusion and **Facebook/TikTok Limited Originality of Content (LOC)** monetization flags. Treat this repo as your **architecture + workflow blueprint**, not a copy-paste template.

> [!CAUTION]
> **REQUIRED PREREQUISITE (`cartoon-shorts/` IS INTENTIONALLY EXCLUDED):**
> The `cartoon-shorts/` C++20/OpenGL animation engine is a third-party licensed skill and is **excluded from this repository via `.gitignore`** in compliance with its license.
> To build and render films, you MUST obtain your own personal copy from **Caffeinated AI Studio on Skool** and place the `cartoon-shorts/` folder directly at the repository root (`./cartoon-shorts/`). **Never commit or redistribute `cartoon-shorts/`.**

---

## Agent Quick-Start: Complete End-to-End Video Generation Flow

Any AI coding agent (or creator) picking up this repository should follow these **8 phases in order** to take a brand-new animated Shorts channel from zero to published HD Reels:

### Phase 0 — Environment & Prerequisite Setup
1. Place your licensed `cartoon-shorts/` folder at the repo root (read `cartoon-shorts/SKILL.md` completely before coding any film).
2. Ensure the following are installed on Windows (or equivalent on macOS/Linux):
   - **Python 3.12** inside `.venv` (`faster-whisper`, `numpy`, `requests`, `yt-dlp`, `Pillow`)
   - **C++20 compiler** (`clang++` via LLVM-MinGW UCRT)
   - **OpenGL 4.1+ GPU**
   - **FFmpeg** (`libx264`)
3. *(Optional for Phase 1 R&D)* Create a local `.env` (gitignored) with `YOUTUBE_API_KEY=your_key` to fetch enriched stats and top comments via the official YouTube Data API v3.
4. Verify the entire toolchain is green (PowerShell):
   ```powershell
   .\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" check
   ```

---

### Phase 1 — Niche R&D & First-Party Data Scraping (`research/`)
**Never guess what goes viral — measure real audience behavior first.**
1. Add target niche channels/keywords in [`research/seed-links.txt`](./research/seed-links.txt).
2. Run the included R&D collectors to dump raw metrics into `research/raw/` (gitignored):
   ```powershell
   # Collect YouTube video titles, views, durations & outlier scores
   .\.venv\Scripts\python.exe "research\scrapers\youtube_rnd_scraper.py" --search "stickman story tagalog" --limit 15

   # Mine high-debate / high-relatability Pinoy community topics (themes only — never copy posts!)
   .\.venv\Scripts\python.exe "research\scrapers\reddit_ph_miner.py" --subreddits OffMyChestPH AkoBaYungGago CasualPH AskPH --time month --limit 15
   ```
3. Distill your findings into original pattern guides inside `research/insights/` (see our reference examples: [`competitor-gaps.md`](./research/insights/competitor-gaps.md), [`hook-bank.md`](./research/insights/hook-bank.md), [`story-seeds.md`](./research/insights/story-seeds.md)):
   - Identify **opening hook formulas** (first 0–5s), **emotional/comedic physical props**, **pacing & duration sweet spots**, and **comment-magnet questions**.
   - **Rule:** Study *structure and emotional triggers* only — write 100% original IP.

---

### Phase 2 — Channel Roadmap & Brand Design System
Before animating Episode 1, lock your channel's identity so every Reel looks unmistakably yours in the feed:
1. Define your niche positioning, visual directing rules, and multi-phase rollout (see references: [`BRAND_BIBLE.md`](./BRAND_BIBLE.md) & [`ROADMAP.md`](./ROADMAP.md)).
2. Create `brand/<your-page>/BRAND_DESIGN_SYSTEM.md` (see reference: [`brand/kwentukutu/BRAND_DESIGN_SYSTEM.md`](./brand/kwentukutu/BRAND_DESIGN_SYSTEM.md)) covering:
   - Page name, `@handle`, bio, profile photo (`1080×1080`), and cover banner (`1640×624`).
   - Transparent **`1080×1920` anti-theft watermark PNG** positioned in a feed-safe zone.
   - Locked **`1080×1920` Split-Frame Reel Thumbnail spec** (using 100% native 3D C++ renders — zero mismatched AI art!).

---

### Phase 3 — Reusable Custom 3D Cast, Outfits, Props & Sets (`assets_ph/` Pattern)
Keep `cartoon-shorts/` **100% read-only**. Build all custom reusable assets in your own folder (modeled after [`assets_ph/README.md`](./assets_ph/README.md)) and include them in films via `#include "../assets_ph/..."`:
1. **Custom Cast & Modular Outfits (`pinoy_cast.h` pattern):** Link directly against `kit/people_int.h` so custom characters inherit 100% of built-in faces, poses, 3D walk cycles, blinks, eye-leads-head gaze, lip-sync, hand grips, and shadows.
   - **Customize for your own channel:** Create brand-new hairstyles, accessories, skin tones, and outfits — do not reuse `@kwentukutu` cast verbatim.
2. **Custom Props, 3D Sets & Vehicles (`pinoy_props.h`, `pinoy_school.h`, `pinoy_rooms.h`, `pinoy_street.h`, `pinoy_vehicles.h` patterns):** Build reusable sets using `rk::box`, `rk::bar`, `rk::wall`, `rk::mesh`, `rk::decal`, `rk::surf`, and `rk::bake()`.
3. **Mandatory Still Verification:** Build a showcase sheet (like [`films/pinoy_cast_sheet.cpp`](./films/pinoy_cast_sheet.cpp) / [`films/pinoy_sets_sheet.cpp`](./films/pinoy_sets_sheet.cpp)) and inspect every new character/set with `short.py stills ... --full` **before** animating a full episode.

---

### Phase 4 — Story Brainstorm, Script & Text Shot List (`0` Render Cost)
Follow [`content/MASTER_SCRIPT_GUIDE.md`](./content/MASTER_SCRIPT_GUIDE.md):
1. Write a tight, zero-filler script in `content/<page>/<ep-slug>.md` at its **natural story-driven duration** (e.g. `45s–75s` for crisp comedy/Dual-POV, or longer if a deeper drama earns it; `160–175 WPM`).
2. Draft the complete **Text Shot List** before writing any C++:
   - Every shot is **`1.5–4.0s`** (zero long static holds).
   - Visual hook in **Frame 1** (`0:00–0:01`).
   - Consecutive cuts clearly change **shot size** (wide → close-up) or **camera angle (>30°)**.
   - Keep the **`62–78%` vertical caption band** clear of faces, eyes, and key props.
3. Get creator sign-off on the script + shot list before recording voiceover or coding C++.

---

### Phase 5 — Multi-Speaker Voiceover & Word-Level Audio Sync
Follow [`content/AUDIO_PIPELINE.md`](./content/AUDIO_PIPELINE.md):
1. Generate natural multi-speaker Taglish voiceover in one coherent take (e.g., **Google AI Studio Gemini Flash Multi-Speaker TTS**, Temp `1.0–1.1`, inline vocal cues like `<chuckle>`, `<sigh>`, `<gasp>`) and save to `audio/episodes/<ep>/voice.wav`.
2. Extract exact word-level timestamps (`words.json`) offline using our 16kHz NumPy Whisper utility:
   ```powershell
   .\.venv\Scripts\python.exe "scripts\transcribe_wav.py" "audio\episodes\<ep>\voice.wav"
   ```
3. Layer grounded, non-generic **Foley SFX** (`master_mix.wav`) — **keep zero BGM baked into the C++ master** (any ultra-subtle `-23` to `-25 dB` copyright-cleared BGM is layered optionally at final publish).

---

### Phase 6 — C++ Animation Authoring & Mandatory 6-Gate QC Loop
Write the episode in `films/<slug>.cpp` (see reference: [`films/ep001_nakatitig.cpp`](./films/ep001_nakatitig.cpp)) using `words.json` to drive frame-accurate acting beats, lip-sync, 2-frame blinks (`0.03s` before major expression changes), eye-leads-head gaze, constant camera creep/flights, and script-corrected `1–4 word` captions.

**Never skip any of the 6 Quality Gates:**
1. **Gate 1 — Locked Script, Shot List & `words.json`:** Timing and dialogue locked before C++ coding.
2. **Gate 2 — Keyframe Stills (`3–6` Self-Polish Rounds):** Run `short.py stills` on key moments and visually inspect `sheet_stills.jpg` yourself — fix framing, clipping, lighting, eye-lines, and caption clearance until clean.
3. **Gate 3 — Full Contact Sheet:** Run `short.py sheet` covering the first and last frame of every shot to verify visual continuity and zero head/prop clipping during moves.
4. **Gate 4 — Cold Second-Agent Director Critic (Max 2 Rounds):** Launch a fresh subagent with zero prior context to critique the stills/contact sheet harshly and fix any real directing flaws.
5. **Gate 5 — Half-Res Preview with Audio:** Run `short.py preview "films\<slug>.cpp" --voice "audio\episodes\<ep>\master_mix.wav"` and review pacing/audio sync before committing to HD.
6. **Gate 6 — Full HD Master (`1080×1920 30fps`):** Run `short.py film "films\<slug>.cpp" --voice "audio\episodes\<ep>\master_mix.wav"`.

---

### Phase 7 — Packaging, Watermarking, Split Thumbnail & Upload
1. **Apply Anti-Theft Watermark** (zero audio re-encode, high-bitrate H.264):
   ```powershell
   .\.venv\Scripts\python.exe "scripts\watermark_video.py" "films\out\<slug>\<slug>.mp4" --watermark "brand\<your-page>\watermark_1080x1920.png"
   ```
2. **Render Custom `1080×1920` Reel Cover Thumbnail:** Export caption-free `--full` stills directly from your episode's C++ scene (matching your brand's Split-Frame layout) and inspect visually before upload.
3. **Publish Checklist (FB Reels / TikTok / Shorts):**
   - If layering subtle copyright-safe BGM in CapCut/editor, verify **Ratio = `9:16`**, `1080p`, `30fps`, `H.264`, and platform copyright check (`© Your reel is safe to publish!`).
   - Write 1 short curiosity caption (zero spoiler, zero engagement-bait) + **5 targeted hashtags**.
   - Within 1 minute of publishing, post and **Pin** 1 relatable/debate question comment.

---

## Repository Map

| Path | Purpose | Reuse Status |
| :--- | :--- | :--- |
| `cartoon-shorts/` *(gitignored)* | Licensed C++20/OpenGL animation engine (must install your own copy) | **Private / Licensed** |
| [`scripts/`](./scripts/) | `transcribe_wav.py` (16kHz Whisper word timestamps), `watermark_video.py` (FFmpeg overlay), `audio_sync.py` | **Reusable directly** |
| [`research/scrapers/`](./research/scrapers/) | `youtube_rnd_scraper.py` & `reddit_ph_miner.py` first-party niche R&D tools | **Reusable directly** |
| [`research/insights/`](./research/insights/) | Distilled PH hook bank, competitor gaps & story seeds | **Reference only — run your own R&D** |
| [`assets_ph/`](./assets_ph/README.md) | Custom Pinoy characters, outfits, props, 3D sets & driving jeepney | **Reference only — customize cast/sets!** |
| [`brand/kwentukutu/`](./brand/kwentukutu/BRAND_DESIGN_SYSTEM.md) | Live `@kwentukutu` brand design system, thumbnails & watermark spec | **Reference only — build your own brand!** |
| [`content/`](./content/MASTER_SCRIPT_GUIDE.md) | Script & Shot-List Guide, Audio Pipeline Guide & Ep 1 example script | **Guides reusable; Ep 1 script reference only** |
| [`films/`](./films/README.md) | C++ showcase sheets (`pinoy_cast_sheet.cpp`, `pinoy_sets_sheet.cpp`) & Ep 1 (`ep001_nakatitig.cpp`) | **Reference examples** |
| [`BRAND_BIBLE.md`](./BRAND_BIBLE.md), [`ROADMAP.md`](./ROADMAP.md), [`HANDOFF.md`](./HANDOFF.md) | Master strategy, directing rules, phased roadmap & live session log | **Reference blueprint** |

---

## Quick Commands (Windows PowerShell 5.1)

Run from the repository root (`SHORT` = `.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py"`):

```powershell
# 1. Verify C++20 compiler, OpenGL 4.1 GPU, and FFmpeg (libx264)
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" check

# 2. Scaffold a new film in films/ (never inside cartoon-shorts/)
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" new walker my_film --to "films"

# 3. Render fast stills for visual inspection (Gate 2)
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" stills "films\my_film.cpp" shot1:0,shot1:1.2,shot2:0.6

# 4. Generate a full-episode contact sheet (Gate 3)
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" sheet "films\my_film.cpp"

# 5. Render half-res preview (Gate 5) or full 1080x1920 30fps master (Gate 6)
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" preview "films\my_film.cpp" --voice "audio\episodes\...\master_mix.wav"
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" film "films\my_film.cpp" --voice "audio\episodes\...\master_mix.wav"

# 6. Extract word timestamps from WAV voiceover
.\.venv\Scripts\python.exe "scripts\transcribe_wav.py" "audio\episodes\...\voice.wav"

# 7. Apply 1080x1920 anti-theft watermark
.\.venv\Scripts\python.exe "scripts\watermark_video.py" "films\out\my_film\my_film.mp4" --watermark "brand\<your-page>\watermark_1080x1920.png"
```
