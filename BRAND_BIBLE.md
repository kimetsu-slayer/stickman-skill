# Stickman Stories PH — Brand Bible (v6: FINALIZED — C++ `cartoon-shorts` Engine + PH Storytelling)

> **Official Locked Architecture:** **Inked Cut-Out 2D Cartoon Characters inside Real 3D OpenGL Sets** powered by our **C++20 / OpenGL 4.1 + FFmpeg `cartoon-shorts` engine** (`cartoon-shorts/` — read-only skill) — zero Blender, zero Remotion, zero Three.js, zero external AI-video paywalls.
> All directing, styling, review, and rendering workflows strictly follow `cartoon-shorts/SKILL.md`, `cartoon-shorts/reference/directing.md`, and `how-to-make-viral-ricks-clips-shorts-with-claude-opus-5-6-transcript.txt`.

---

## 1. Visual & Directing Architecture (FINALIZED — `cartoon-shorts` C++)

### A. The Look (Ricks Clips / `cartoon-shorts` Visual Standard)
1. **One Pen, Flat 2D Figures in Real 3D Space:**
   - Thick outer contour, thin inner detail lines (never uniform flat lines).
   - **Closed, consistent color palette & 2–3 flat toon-shaded tones** (warm sunlit key, cool blue shadows, bright readable faces — never grey/muddy in the shade; lift `w->look.face.cast` when a character walks under shade/awnings).
   - **No blur of any kind.** Crisp, mobile-readable cartoon silhouettes.
   - **Grounded Contact Shadows:** Every standing/walking character MUST stand firmly on the ground (`WALK_Y` or floor `y = 0`) with `w->nearShadow` centered around the action so shadows join their feet — zero floating characters!
2. **Real 3D Sets, Vehicles, Weather & Custom Pinoy Props:**
   - Built natively in C++ OpenGL (`cityStreet()`, `car()`, `trafficCar()`, `parked()`, `tree()`, `pigeons()`, `Shockwave`, `Debris`, `Star`, plus reusable custom Pinoy interiors/classrooms/waiting sheds/jeepneys/props built from `box`, `bar`, `wall`, `mesh`, `decal`, and `bake()` inside **`assets_ph/`** header modules or `films/<film>_props.cpp` — **never modify files inside `cartoon-shorts/engine/`**!).
   - One cohesive light mood per film (`cityDay`, `taxiDay`, `dawn`, `street`, `golden`, `office`, `roomNight`, etc.) + `breathe(*w, ...)` for matching sky/haze/rain/fog/snow/room motes.
   - **Never a flat wall behind characters:** Always give real 3D depth (a receding corridor/street, furniture, window light, 10–28 discrete props in a street frame).
3. **Full-Body Framing & Mobile Readability:**
   - **Camera Height:** Chest height (`1.3m – 1.5m`), lens `fov 66 – 75`, slightly off-axis (`0.4m – 0.8m` to the side) so depth reads cleanly.
   - **Head Size:** `15% – 40%` of frame width (whole figure with room at `3.5m`, full-body walk/talk at `2.6m`, reaction close-up at `1.9m`, punchline face beat at `1.4m`).
   - **Camera Never Sits Still:** Gentle `creep` (`0.08 – 0.20 m/s`) while someone acts, smooth `cameraPath` flights (`0.8 – 1.2s`, `.ease = "soft"`), and clear framing changes (>30° angle or clear size jump) between consecutive cuts.

### B. Bringing Characters to Life (Custom Pinoy Cast + 30fps C++ Acting Rules)
1. **Reusable Custom Pinoy Cast & Modular Outfits (`assets_ph/pinoy_cast.h`):**
   - Our primary cast lives in **`assets_ph/pinoy_cast.h`** (documented in `assets_ph/README.md`, verified via `films/pinoy_cast_sheet.cpp`) with **zero modifications to `cartoon-shorts/`**, while inheriting **100% of built-in engine animation** (`faceOf`, `poseOf`, planted-foot 3D `walk = 1`, `blink`, `gaze`, `dart`, `sweat`, `shake`, `pop`, `wind`, `talk` lip-sync, `gripL`/`gripR`, `pressL`/`pressR`, `shades`, and ground shadows).
   - **Starter Cast (`5`):** `marco`, `claire`, `kuya`, `nanay`, `tatay` — with **4 mix Pinoy skin tones** (`Fair`, `Warm`, `Moreno`, `DeepTan`) that keep faces bright and legible against `#33262a` ink lines.
   - **Modular Swappable Outfits (`8`):** `SchoolBoy`, `SchoolGirl`, `CasualTee`, `Hoodie`, `PambahaySando`, `DasterApron`, `PoloBarong`, `DriverTee` (expandable anytime based on story needs; built-in `max`, `ivy`, `gus`, `leo` also remain available for background crowds).
   - **Exaggerate expressions for mobile screens** — inspect `cartoon-shorts/reference/faces.jpg`, `poses.jpg`, and `names.md` when choosing expressions.
2. **Signature Micro-Acting Sequence (Never Robotic!):**
   - **Natural Blinks:** Every `3–4 seconds` AND always place a 2-frame blink (`a->blink({...})`) **0.03s right before a major expression change** so the new face/eyebrows come out of the blink organically!
   - **Eye-Leads-Head Acting:** Pupils (`.gaze`) snap first (`dur = 0.08s`) → head follows 2–3 frames later (`+0.07s`, `.ease = "back"`, slight overshoot) → arms/body follow (`+0.10s–0.50s`).
   - **Weight & Ease-In / Ease-Out:** Use `back`, `soft`, `smoother`, `inOut`, `out` curves — never linear starts/stops (except steady `.walk = 1` translation). Startled characters pop up and settle (`.pop = 1`); braking cars dive.
   - **Listening Characters Stay Alive:** Whoever is not speaking still blinks, glances, shifts brows, or breathes — nothing freezes dead.

### C. End-to-End Episode Production Flow & Mandatory Quality-Control Gates
**NEVER jump straight to rendering a full video!** Every new episode follows this exact reusable flow:
0. **Story Script & Asset Audit (`content/<page>/<slug>.md` + `assets_ph/`):**
   - Lock the original Taglish script at its **natural story-driven duration** (zero filler — no rigid minimum!) and **Text Shot List** (`1.5–4.0s` per shot, visual hook in first 1s, `62–78%` caption safe band).
   - Check `assets_ph/`: reuse existing Pinoy characters, outfits, sets, and props; if the story needs any new character, **background crowd / extra tao** (classmates, commuters, passersby), outfit, set, or prop, build it cleanly inside `assets_ph/` (making it reusable for future episodes) and verify it with `SHORT stills --full` BEFORE animating the full episode.
1. **Text Shot List Approval (`0` render cost):** One line per shot (`name`, `seconds`, what we see, character face/action, camera position) — approve & fix story pacing in text before writing the episode `.cpp`.
2. **Single Stills & Self-Inspection (`SHORT stills`):** Render key frames (`shot:sec`), inspect `sheet_stills.jpg` yourself, name the worst flaw (clipped head, grey face, obstructed sightline, floating foot, caption collision), fix, and repeat (expect **3–6 polish rounds**).
3. **Contact Sheet (`SHORT sheet`):** Inspect ~25 frames across the full film (first + last frame of every shot) to catch jumps, dead stretches, or repetitive framing.
4. **Second-Agent Director Critique (Max 2 Rounds):** Spawn a fresh critic/reviewer subagent (acting as a strict animation director who hasn't seen the film) to inspect the stills/contact sheet and call out anything blind-spotted on mobile scale.
5. **Half-Size Preview (`SHORT preview`):** Fast half-res `.mp4` for user approval before committing to full HD.
6. **Full 1080×1920 Multi-Core Optimized Render (`SHORT film`):** Compiles with `-O2` across all CPU cores, renders **one cached `.mp4` per shot** in `films/out/<film>/shots/` (so fixing 1 shot never re-renders the whole video!), and joins into `films/out/<film>/<film>.mp4`.

---

## 2. Duration, Pacing, Audio & Subtitle Lock Rules (HARD LOCK — NON-NEGOTIABLE)

1. **LOCK RULE #1 — Story-Driven Natural Duration & Fast `1.5–4s` Shot Rhythm:**
   - **Natural Zero-Filler Length:** No forced minimum duration — the story and comedic/emotional timing decide the exact runtime (e.g., tight `45s–75s` for crisp comedy/dual-POV Shorts; `1:15–2:00+` when deeper drama/twist arcs genuinely earn it). Never pad a tight joke with filler, and never rush an emotional payoff!
   - **Shot Cut Rhythm:** Every shot lasts **`1.5 – 4.0 seconds`** (`cartoon-shorts` & Ricks Clips viral retention rule — something visually changes every 2–3 seconds!). First visual hook happens within the **first 1 second**.
   - **Fast Conversational Cadence:** Target **`160–175 WPM`** (`ElevenLabs Speed 1.02x–1.05x`, tight `0.10s–0.18s` pauses; one `0.45s–0.5s` beat of silence right before the punchline/twist!).
2. **LOCK RULE #2 — ZERO Background Music / Instruments; Grounded Non-Generic SFX Only:**
   - **NO Background Music / Instruments (Zero BGM):** Do NOT add piano, guitar, synth, or musical instrument BGM tracks.
   - **Grounded Foley SFX Only (Optional, Non-Generic):** Only subtle, realistic scene-specific foley/ambient sounds when appropriate (e.g., paper tear, soft rain, footsteps, car engine) — **strictly NO generic/cheesy stock SFX** (no cartoon boings, generic whooshes, artificial pops).
3. **LOCK RULE #3 — Mandatory Audio-Synced Captions (62–78% Safe Band):**
   - Rendered cleanly via `cartoon-shorts` built-in captions (`f.captions = {{"word", t0, t1}, ...}`) or synchronized word timing.
   - **1–4 words max per caption beat** (about 3 updates per second, zero gaps), **100% script-corrected Taglish spelling** (never raw Whisper typos!).
   - **Caption Band Rule:** Captions sit around **`70%` of frame height** (safely above Shorts/Reels/TikTok bottom buttons). **Keep faces, eyes, hands, and critical props clear of the `62% – 78%` vertical band!**
4. **Visual-First Prototype Rule:**
   - New episode concepts/rigs can be previewed **without ElevenLabs audio first** (`SHORT preview` + timed captions) to verify full-body acting, camera angles, and pacing before recording voiceovers.

---

## 3. The 3-Page PH Storytelling Portfolio Matrix

| Page | Core Content Niche | `cartoon-shorts` Look / World Mood | Voice Style | Comment Trigger |
| :--- | :--- | :--- | :--- | :--- |
| **Page 1 (`page1-sad`)** | **Real-Life Sad / School Romance / Family Stories** *(OFW, Tatay, School Love, Breadwinner)* | `golden`, `dawn`, `street` (rainy night), `roomNight`, custom Pinoy school/home 3D sets | Warm, sincere conversational Taglish storyteller | Object symbolism + emotional close-up + pinned empathy question |
| **Page 2 (`page2-comedy`)** | **Masaya / Relatable Pinoy Comedy** *(Jeepney/Driving chaos, Barkada, Tindahan, Awkward Pinoy moments)* | `cityDay`, `taxiDay`, bright 3D street + cars/trucks + exaggerated reactions (`shock`, `armsUp`, `sweat`, `pop`) | Energetic, witty, fast-paced barkada storyteller | Hyper-specific Pinoy habits + callback twist + friend tags |
| **Page 3 (`page3-twist`)** | **2nd-Watch Twist Stories** *(Double-meaning stories, Hidden 3D background clues, Moral dilemmas)* | `dawn` (foggy morning), `street` (night + `w->lamps`), `roomNight` + **Hidden 3D visual clue!** | Crisp, grounded, intriguing narrator | Subtle 3D clue spotted only on rewatch → **200%+ rewatch & comment decoding** |

---

## 4. Portrait 9:16 Safe Zones & Licensing
- **Master Export:** `1080 × 1920` (9:16), `30fps`, `H.264 (libx264)` clean `.mp4` — zero watermarks.
- **Safe Framing:** Keep key action out of Top `180px`, Bottom `380px–420px`, Right `160px`, and keep faces/hands clear of the **`62%–78%` caption band**.
- **Skill Licence Reminder (`cartoon-shorts/LICENSE.txt`):** Videos rendered with `cartoon-shorts` are 100% yours to publish, monetize, and sell. **Never share, upload, or resell the `cartoon-shorts/` skill folder itself.**
- **Growth Flywheel:** Once pages gain traction (`1k–5k+` followers), launch a Google Form in bio + pinned comments for anonymous, consent-cleared listener story submissions.
