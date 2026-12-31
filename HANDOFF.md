# Session Handoff — Stickman Stories PH (`Kwentukutu` Ep 1 & Ep 2 LIVE on FB Reels!)

> **Status:** **2 EPISODES LIVE!** Facebook Page **`Kwentukutu` (`@kwentukutu`)** is live with **Episode 1 (`"Lagi Siyang Nakatitig Sa'kin"`, `73s`)** AND **Episode 2 (`"OTW Na Ako, Promise!"`, `40.93s` upgraded viral flow)** published as `1080×1920 30fps` 9:16 Facebook Reels with matching Split-Frame thumbnails, `@kwentukutu` watermark, rotated hashtags, and pinned comments! GitHub repo synced at `https://github.com/kimetsu-slayer/stickman-skill` (`cartoon-shorts/` strictly gitignored). Ready for **Episode 3**!

---

## 1. Protected Read-Only Assets (NEVER MODIFY!)
- `cartoon-shorts/` — Complete C++20/OpenGL cartoon engine, `SKILL.md`, `reference/` (`directing.md`, `api.md`, `names.md`, `cookbook.md`, `cast.jpg`, `faces.jpg`, `poses.jpg`, `cookbook.jpg`, `troubleshooting.md`), `templates/`, `cookbook/`, and `scripts/short.py`.
- `how-to-make-viral-ricks-clips-shorts-with-claude-opus-5-6-transcript.txt` — Master YouTube workflow transcript reference.
- **Licence Note (`cartoon-shorts/LICENSE.txt`):** Rendered videos are 100% commercial-safe/monetizable; never share, upload, or resell the `cartoon-shorts/` skill folder.

---

## 2. Verified Environment (`short.py check` — 100% GREEN)
Run via `.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" check`:
- **Python:** `OK` (`3.12.10` in `.venv`)
- **Compiler (C++20):** `OK` (`x86_64-w64-mingw32-clang++` via LLVM-MinGW UCRT)
- **Graphics (OpenGL 4.1):** `OK` (`NVIDIA GeForce RTX 3060 Ti/PCIe/SSE2, OpenGL 4.1.0 NVIDIA 566.36`)
- **FFmpeg (`libx264`):** `OK` (`FFmpeg 9.1` via `Gyan.FFmpeg`)
- **Disk:** `OK` (`799 GB free`)
- **Verified Speed:** ~2s incremental C++ rebuild (`-O2`, auto-tracks `assets_ph/*.h` via `-MMD`), ~6–7s per 2s `1080×1920 30fps` shot.

---

## 3. Workspace Layout & Reusable Asset Architecture
- `assets_ph/` — **Reusable Pinoy Characters, Outfits, 3D Sets & Props Library** (included via `#include "../assets_ph/..."`, zero edits to `cartoon-shorts/`):
  - `assets_ph/README.md` — Full API reference, character/outfit catalog, valid face names, and step-by-step guide for adding new characters, outfits, sets, or props.
  - `assets_ph/pinoy_cast.h` — **BUILT & VERIFIED!** Links directly against `kit/people_int.h` so every custom Pinoy character inherits **100% of built-in engine animations** (31 faces, 25+ poses, planted-foot 3D walk cycle, blinks, eye-leads-head gaze, sweat, lip-sync, hand grips, finger press, shades, ground shadows):
    - **7 Starter Characters:** `marco`, `claire`, `kuya`, `nanay`, `tatay`, `paolo`, `bea`
    - **8 Modular Swappable Outfits:** `SchoolBoy`, `SchoolGirl`, `CasualTee`, `Hoodie`, `PambahaySando`, `DasterApron`, `PoloBarong`, `DriverTee` *(standing height stays consistent automatically across skirt/dress vs. trousers)*
    - **4 Mix Skin Tones:** `Fair`, `Warm`, `Moreno`, `DeepTan`
  - `assets_ph/pinoy_props.h` — **BUILT & VERIFIED!** (`yellowPad`, `umbrella`, `smartphone`, `backpack`, `openBackpack`, `fallenYellowPad`, `monoblocChair`, `schoolArmchair`, live spinning `electricFan` w/ optional `oscillate`, `coffeeMug`, **`tabo`**, **`timba`**, **`pinoyMealPlate`**, **`patisBottle`**, **`bathTowel`**, **`alarmClock`**, **`alarmPhone`**, **`hookBannerCard`**, **`gcBubbleCard`**, **`gcPhotoCard`**).
  - `assets_ph/pinoy_school.h` — **BUILT & VERIFIED!** (`schoolHallway`, `schoolClassroom` w/ full back wall + `"CLEANERS OF THE DAY"` board, rainy/dry `waitingShed` with `w.shelter`).
  - `assets_ph/pinoy_rooms.h` — **BUILT & VERIFIED!** (`pinoySala`, `pinoyBedroom`, parameterized daytime **`pinoyBedroomStyled`**, tiled Pinoy bathroom **`pinoyCR`** w/ chrome shower/gripo, frosted jalousie window, soap shelf, towel rail & red `timba`).
  - `assets_ph/pinoy_vehicles.h` — **BUILT & VERIFIED!** (3D driving Philippine `jeepney` with stainless hood, route signboards & live `roll()` spinning wheels).
  - `assets_ph/pinoy_street.h` — **BUILT & VERIFIED!** (`pinoyStreet` with `"ALING NENA'S SARI-SARI STORE"`, utility poles + sagging wires, yellow/black curb & pastel PH houses).
- `brand/kwentukutu/` — **Official Brand Identity & Thumbnail System (`Kwentukutu` / `@kwentukutu`):**
  - `BRAND_DESIGN_SYSTEM.md` — Locked thumbnail design spec (split-frame layout, bundled fonts, colors, safe zones), anti-theft FFmpeg watermark command, and Facebook Reels algorithm/upload checklist!
  - `profile_photo_1080x1080.png`, `cover_photo_1640x624.png`, `watermark_1080x1920.png`, `ep001_thumbnail_1080x1920.png`, **`ep002_thumbnail_1080x1920.png`**.
- `films/` — All C++ episode scenes (`.cpp`, `<film>_props.cpp`, `<film>_timing.txt`, `out/`). **Never create films inside `cartoon-shorts/`.**
  - **`films/ep002_otw.cpp`** → **`films/out/ep002_otw/ep002_otw_kwentukutu.mp4`** (**PUBLISHED EPISODE 2!** `1080×1920 30fps`, `40.93s`, upgraded viral flow: `0:00.05` loud hook + 3s muted-friendly banner, ping-pong Messenger GC lies, tiled `pinoyCR` + `tabo`/`timba`, red twin-bell alarm clock, 3D camera pull-out electric fan twist + tabo wink callback; script in `content/page2-comedy/ep002-otw-na-ako.md`, audio in `audio/episodes/p2-ep002/{voice.wav,master_mix.wav,words.json}`).
  - **`films/ep001_nakatitig.cpp`** → **`films/out/ep001_nakatitig/ep001_nakatitig_kwentukutu.mp4`** (**PUBLISHED EPISODE 1!** `1080×1920 30fps`, `73.00s`, watermarked HD master; script in `content/page2-comedy/ep001-lagi-siyang-nakatitig.md`, audio in `audio/episodes/p2-ep001/{voice.wav,master_mix.wav,words.json}`).
  - `films/kwentukutu_brand.cpp` — Custom 3D C++ studio renders for `Kwentukutu` profile photo, cover banner, and Episode 1 thumbnail.
  - `films/pa_cool_test.cpp` → `films/out/pa_cool_test/pa_cool_test.mp4` (verified 8.1s 4-shot benchmark).
  - `films/pinoy_cast_sheet.cpp` → `films/out/pinoy_cast_sheet/stills/sheet_stills.jpg` (verified Pinoy cast & modular outfit showcase).
  - `films/pinoy_sets_sheet.cpp` → `films/out/pinoy_sets_sheet/stills/sheet_stills.jpg` (verified 6 Pinoy 3D sets, props & driving Jeepney showcase).
- `content/` — Locked guides (`MASTER_SCRIPT_GUIDE.md`, `AUDIO_PIPELINE.md`) + clean episode folders (`page1-sad/`, `page2-comedy/`, `page3-twist/`).
- `audio/episodes/` — Clean folder ready for new episode voiceovers + `timeline_sync.json`.
- `scripts/` — Reusable local utilities (run with `.\.venv\Scripts\python.exe`):
  - `scripts/transcribe_wav.py` — Clean 16kHz numpy `faster-whisper` word-timestamp extractor (`words.json`) for single-file Google AI Studio Multi-Speaker `.wav` clips.
  - `scripts/watermark_video.py` — One-command FFmpeg anti-theft `@kwentukutu` watermark applicator (`<ep>_kwentukutu.mp4`, `-crf 17`, `-c:a copy`).
  - `scripts/audio_sync.py` — Legacy multi-clip MP3 audio sync script.
- `research/` — 57-video PH R&D, 6 viral transcripts (`147K–971K` views), `insights/{competitor-gaps,hook-bank,story-seeds}.md`, and scrapers.
- Core docs synced & locked: `BRAND_BIBLE.md` (v6), `ROADMAP.md` (v4), `README.md`, `films/README.md`, `assets_ph/README.md`.

---

## 4. End-to-End Production Workflow (Exact Step-by-Step for Every New Session)
> **Rule:** Always re-read `cartoon-shorts/SKILL.md` and `assets_ph/README.md` before coding/rendering a new film or asset!

1. **Step 1 — Story Brainstorm, Script & Text Shot List (`0` render cost):**
   - Ground original IP in `research/insights/` (never copy scraped scripts).
   - Write a tight, zero-filler Taglish script at its **natural story-driven duration** (full creative freedom — e.g., `45s–75s` for crisp comedy/dual-POV Shorts, or longer when a deeper drama/twist genuinely earns it; `160–175 WPM`) + Text Shot List (`1.5–4.0s` per shot, visual hook in first 1s, `62–78%` caption safe band) in `content/<page>/<slug>.md`. Get user approval before coding.
2. **Step 2 — Reusable Asset Audit & Still Verification (`assets_ph/`):**
   - Reuse existing characters/outfits from `assets_ph/pinoy_cast.h` and any existing `assets_ph/pinoy_*.h` sets/props.
   - **Never skip missing assets or leave busy scenes empty:** If the story calls for any missing character (e.g., teacher, best friend, tindera), **background crowd / extra tao** (classmates, commuters, passersby using varied outfits/colors/skin tones or new hair), handheld props, vehicles, or Pinoy 3D sets, build them cleanly inside `assets_ph/` (so they stay reusable across future episodes) and verify with `SHORT stills ... --full` BEFORE animating the full episode.
3. **Step 3 — Author Episode C++ Scene (`films/<slug>.cpp` + `<slug>_timing.txt`):**
   - Include `"kit.h"` + `"../assets_ph/pinoy_cast.h"` (and any needed `assets_ph/` set headers).
   - Use constant camera creep/flights, 2-frame blinks `0.03s` before major expression changes, eye-leads-head gaze, and continuous acting beats every `0.4–0.6s` (zero dead holds).
4. **Step 4 — Mandatory 6-Gate QC Loop + Brand Packaging (Never Skip!):**
   - **Gate 1:** Text Shot List approved + Google AI Studio **Gemini 3.8 Flash Multi-Speaker TTS** ("isahan", Temp `1.0–1.1`, `<chuckle>`/`<sigh>`/`<gasp>`) transcribed via 16kHz numpy `faster-whisper` (`words.json`).
   - **Gate 2:** `SHORT stills` (`3–6` self-polish rounds, inspect `sheet_stills.jpg` yourself — never show uninspected renders).
   - **Gate 3:** `SHORT sheet` (~25–50-frame contact sheet covering first & last frame of every shot).
   - **Gate 4:** Fresh **Second-Agent Director Critic subagent** (max 2 rounds) reviewing stills/sheet cold.
   - **Gate 5:** `SHORT preview` (half-res `.mp4` with `--voice master_mix.wav` for user approval).
   - **Gate 6:** `SHORT film` (full `1080×1920 30fps` HD master) → apply `brand/kwentukutu/watermark_1080x1920.png` via FFmpeg → render matching Split-Frame `1080×1920` FB Reel Thumbnail per `brand/kwentukutu/BRAND_DESIGN_SYSTEM.md`!

---

## 5. Non-Negotiable Locked Rules & C++ Gotchas
1. **Hard Locks:**
   - **Natural Story-Driven Duration (Zero Filler):** No rigid minimum length — let the story and comedic/emotional timing decide the exact runtime (`1.5–4.0s` fast shot rhythm).
   - **Audio Policy:** Primary C++ master renders **Voiceover + Grounded Non-Generic Foley SFX (zero BGM baked into C++ mix)**; optional ultra-subtle (`-23 to -25 dB`) copyright-cleared comedy instrumental may be layered by user during final publish (always verify `© Your reel is safe to publish!` and CapCut `Ratio: 9:16`!).
   - **Mandatory Audio-Synced Captions:** `1–4 words` per beat at ~70% height (`62–78%` vertical band kept clear of faces/hands), script-corrected Taglish spelling.
   - **Consistent `Kwentukutu` Brand Packaging:** Every episode gets the upper-center `@kwentukutu` watermark (`brand/kwentukutu/watermark_1080x1920.png`) + a matching Split-Frame `1080×1920` Thumbnail (`brand/kwentukutu/BRAND_DESIGN_SYSTEM.md`).
2. **C++ & Windows PowerShell 5.1 Lessons Learned (Don't Repeat!):**
   - **Designated initializers (`{.a = ..., .b = ...}`):** MUST match exact field declaration order in `cartoon-shorts/engine/src/kit/*.h` or `clang++` fails.
   - **Valid Built-In Face & Pose Names:** Check `people_int.h` / `names.md` — there is NO `"warm"` face (use `"happy"`/`"cheerful"`) and NO `"leanIn"` pose (use `"relaxed"` + `.lean = 7`).
   - **Whisper `.wav` Decode Note:** Pass decoded 16kHz float32 `numpy` array directly to `WhisperModel.transcribe(samples, ...)` (avoid `av.open(metadata_errors="ignore")` PyAV mismatch in `.venv`).
   - **Camera clearance:** Keep camera clear of moving car/jeepney roofs and `cityStreet` bench (`x = 12.5, z = 6.5`); check framing at both FIRST and LAST frames of walking/zooming shots so heads & umbrella hands never clip!
   - **Shell:** Windows PowerShell 5.1 — use `;` (never `&&` or `||`), invoke `short.py` via `.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py"`, and always provide clickable `file:///` links to stills/sheets/videos.
   - **Language:** Concise, natural **Taglish**.

---

## 6. Live Performance Tracker & Exact Episode 3 Growth Plan

| Ep | Title | Runtime | Views / Viewers | 3s Hold / Avg % Watched | Replays / Watch Time | Engagement | Key Data Takeaway |
| :- | :--- | :-: | :--- | :---: | :---: | :--- | :--- |
| **Ep 1** | *"Lagi Siyang Nakatitig Sa'kin"* | `73.0s` | `351` / `300` (`11h`, flatlined) | `42.2%` / `21%` (`15s`) | `1.17x` / `1h 18m` | `1` react (`0` Haha), `0` clicks, `0` shares, `1` follow | Flat `0:15→1:10` retention once hooked (`0.00%` hide rate), but **`0:02` cliff** (`58%` drop before `0:03`) + slow `0:28` first twist. |
| **Ep 2** | *"OTW Na Ako, Promise!"* | `40.9s` | **`3,651` / `2,615`** (`6h`, **still climbing!** `99.8%` non-followers) | **`52.7%` / `45%` (`19s`)** (`33.3%` @ 20s; `32%` @ `0:30→0:40`!) | **`1.40x` / `14h 01m`** | **`23` reacts (`9 😂`, `9 👍`, `4 ❤️`)**, `9` clicks, `2` follows, `0` viewer comments, `0` shares | **10.4× BREAKTHROUGH — broke out of 300-view sandbox on Video #2!** `0:00.05` loud hook + 3s yellow banner + `41s` tight pacing + 3D electric fan pull-out twist drove **40% replays** & **10.7× watch time**. **Remaining bottleneck for `3.6K → 50K+`:** `0` Shares & `0` Viewer Comments! |

### Locked Playbook & Exact Episode 3 Growth Plan (`3.6K → 50K+` Target!)
- **Keep What Just 10×'d Our Reach:**
  - `40–48s` tight zero-filler runtime · `0:00.05` loud in-media-res hook + 3s muted-friendly yellow top banner (below `@kwentukutu` at `10.8%` Y) · first laugh by `0:06–0:08` · rewatchable 3D visual twist (`1.40x` replays!) · `2 Core + 3 Fresh Topic` rotated hashtags · click **`Invite`** on every organic reactor (`23+` invites!).
- **4 Targeted Upgrades to Unlock `Shares`, `Viewer Comments`, & `65%+` 3s Hold in Episode 3:**
  1. **Physical Movement in Frame 0 (`0:00–0:01`):** Open on dynamic motion (e.g., bouncing 3D Jeepney on sunny Pinoy street or frantic action) instead of a static sitting talking head to push 3s hold from `52.7% → 65%+`.
  2. **Built-In Comment-Magnet & Share Trigger:** Bake in 1 unmistakable *"Gawain mo rin ba 'to?"* Pinoy embarrassment detail (e.g., pretending to scroll phone **Settings** after missing your jeepney stop!) OR a subtle Pinoy math/sukli debate hook so viewers organically comment & send to Messenger GCs.
  3. **Zero `>1.0s` Silent Voice Gap Before Final Twist:** Keep pre-twist pause `≤0.45s` or bridge with an open-loop line (*"Pero ang hindi nila alam..."*) so viewers never mistake silence for the end of the Reel.
  4. **Test Ultra-Subtle (`-23` to `-25 dB`) Copyright-Safe Comedic BGM:** Layer a clean Meta Sound Collection / CapCut (`Ratio: 9:16`) lighthearted comedy loop at publish to amplify punchlines, Haha reactions, and shares (keep C++ master clean Voice + Foley!).
- **C++ Gotchas Newly Fixed (`assets_ph/pinoy_cast.h`):** Non-car seated poses (`pose = "driveFront"`, `.seated = true`, without `seatDriver()`) automatically hide the car seatbelt (`if (!ring.on) now.f.belt = false;`); always set `.talk = "off"` on non-speaking characters.

### Next Session Resume Point (Fresh Context — 2027-01-01)
1. **Track A — Launch Page #2 (User's Immediate Next Goal!):**
   - User wants to launch a **2nd distinct Facebook Page** under their existing real personal FB profile (completely independent algorithm from `Kwentukutu`; zero cross-sharing/re-uploading between pages; if FB shows `"You have created too many Pages recently"`, stop after 1 try and wait 48h).
   - **First Step in New Session:** Ask user to pick **Page #2 Genre** from `BRAND_BIBLE.md` (**A: Real-Life Pinoy Sad / Drama** — e.g. *"Yung Sirang Relo ni Tatay"*, *"Extra Rice"*, *"Huling Load"* — OR **B: 2nd-Watch Plot Twist / Moral Dilemma** — hidden visual clues + *"Sino ang mali?"* debate comments).
   - **Build Complete Distinct Brand Kit BEFORE Clicking "Create Page":** New brand name & `@handle`, **distinct color palette/mood** (clearly separated from `Kwentukutu`'s bright yellow/red comedy identity!), **distinct new characters/outfits** added cleanly to `assets_ph/pinoy_cast.h`, `1080×1080` Profile Photo, `1640×624` Cover Photo, `1080×1920` `@handle` Watermark PNG, and locked Thumbnail spec saved in `brand/<page2-slug>/BRAND_DESIGN_SYSTEM.md`.
   - Then produce **Page #2 Episode 1** applying ALL proven Episode 2 viral rules right from Day 1 (`0:00.05` hook + Frame-0 motion + 3s muted-friendly banner + tight `40–52s` pacing + built-in comment/share trigger + 6-Gate QC!).
2. **Track B — Continue Scaling `Kwentukutu` (`@kwentukutu`):**
   - Audit **Episode 2's final 24-hour Insights** (`3,651` views at 6h and climbing!) and finish clicking `Invite` on all reactors.
   - Produce **Episode 3** (top recommended: **`"PARA PO! (Pero Mahina ang Boses)"`** `42–46s` showcasing our 3D driving `jeepney` + `pinoyStreet` — Frame-0 motion + *"nag-scroll sa Settings"* comment/share trigger + subtle `-23 dB` copyright-safe comedic BGM test!).
