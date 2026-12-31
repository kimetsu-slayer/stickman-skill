# Master Script & Shot-List Guide (`cartoon-shorts` C++ Edition)

> Ang guide na ito ang gagamitin sa pagsusulat at pag-direct ng bawat episode across all 3 pages gamit ang **C++ `cartoon-shorts` engine** at proven PH viral storytelling data (`273K–971K` views).

---

## 1. Core Retention Structure (Story-Driven Natural Duration — Zero Filler!)

> **Data-Backed Pacing Rule (PH Transcripts + Ricks Clips Workflow):**
> - **No Rigid Minimum Length:** Let the story and timing decide the exact runtime (e.g., tight **`45s – 75s`** for punchy comedy / Dual-POV misunderstandings; **`1:15 – 2:00+`** when deeper drama or multi-layer twist stories genuinely earn it). Never pad a crisp joke with filler!
> - Target **`160–175 WPM`**, tight `0.10s–0.18s` audio gaps, at **bagong shot / camera framing every `1.5 – 4.0 seconds`**!
> - **Visual Hook in Frame 1:** The very first picture (`0:00–0:01`) already shows WHO, WHERE, and movement/action within the first second.

| Story Phase | Story Beat | Goal | Directing Rules |
| :--- | :--- | :--- | :--- |
| **Opening (First 5–8s)** | **Mystery / In-Media-Res Hook** | Stop the scroll immediately | Start *in media res* with a compelling contradiction, ritual, or comedic assumption. Never spoil the exact twist in Sentence 1! Cut every `1.5–3s`. |
| **Setup (~25%)** | **Real Pinoy Grounding** | Make characters believable | Give real names + concrete sensory details (*yellow pad, amoy ulan, jeepney, salamin*) + quick dialogue banter. |
| **Build / Escalation (~30%)** | **Escalation + Planted Clues (or POV 1)** | Deepen stakes / comedic delulu | Fast `1.5–3.5s` shots planting **2 fair subtle clues** (or building POV 1 before the smash-cut to POV 2!). |
| **Turn / Reality Flip (~25%)** | **The Mistake / POV 2 Reality Reveal** | Break expectations / deliver laughs or gut-punch | Snap camera angle, lighting, and expressions to reveal the truth or raise stakes. |
| **Payoff (Final 10–15%)** | **Punchline / Earned Action Close** | Trigger shares, laughs & rewatches | Give **0.4–0.5s of quiet beat** before the final punchline/twist + hold the final reaction face for ~1s (zero preachy lecture!). |

---

## 2. Anti-"AI Tagalog" Writing Checklist

- **Natural Taglish:** Kung paano talaga magsalita ang Pinoy (*"Di ko in-expect"*, *"Bili ka na kasi ng sarili mo"*), hindi formal/translated Tagalog.
- **Short Punchy Sentences:** 6–12 words per line para swak sa `160–175 WPM` voice cadence at `1–4 word` caption bursts.
- **Anchor sa 1 Physical Pinoy Object:** Yellow pad, sirang relo, plinantsang papel, payong, barya/sukli, resibo.
- **Show Through Acting, Not Lectures:** Let `cartoon-shorts` facial acting (eye-leads-head, blink → brow shift, `.pop`, `.sweat`, `.shake`, camera push-in) deliver the emotion or joke — never over-explain the moral lesson.
- **Read-Aloud Test:** Kapag hindi mo kayang sabihin nang natural sa kaibigan mo, i-rewrite!

---

## 3. Mandatory Pre-Code Step: The Text Shot List (`0` Token / Render Waste!)

Before writing a single line of C++, **always draft the complete Text Shot List first** (from `cartoon-shorts/SKILL.md` & reference transcript). Fixing pacing in text costs nothing!

Format — **1 line per shot (`1.5 – 4.0s` each)**:
```text
shot_name  | sec | Visual & 3D Set              | Character Face / Pose / Action           | Camera Framing & Move
-----------|-----|------------------------------|------------------------------------------|-----------------------------------
hookWalk   | 2.5 | Golden Pinoy street / school | Ivy walks holding pad; Jude trails grin  | 3.2m side tracking, gentle creep
tearClose  | 2.0 | Custom desk + yellow pad     | Close hand tearing 1/4 from middle       | 1.4m push-in, subtle roll
lateRush   | 3.0 | Classroom aisle (3D room)    | Jude hurries in (walk=1, 2m/s), stops    | 2.8m low angle -> flight to 2.0m
...
```

### Directing Checklist for Every Shot List
- [ ] Every shot is **`1.5 – 4.0 seconds`** (never a 10–20s static hold!).
- [ ] Consecutive shots clearly change **size** (wide → close-up) OR **angle (>30°)**.
- [ ] Every reaction uses **eye-leads-head** (`+0.07s` head lag) + **2-frame blink** right before the new expression!
- [ ] **Caption Band (`62% – 78%` height)** stays clear of faces, eyes, and critical props!
- [ ] **Zero BGM / instruments** — only voice + optional grounded non-generic foley.

---

## 4. Live FB Reels Data Learnings (Auto-Applied to Ep 3+)

> Verified data from `@kwentukutu` **Ep 1** (`73s`, `351` views / `11h`, `42.2%` 3s hold, `21%` avg watched, `1` react) → **Ep 2** (`40.9s`, **`3,651` views in `6h`**, **`52.7%` 3s hold**, **`45%` avg watched**, **`1.40x` replays**, **`14h 01m` watch time**, **`23` reacts** — **10.4× breakthrough!**):

1. **Kill the `0:01–0:02` Cold-Feed Cliff (+ Frame-0 Motion!):** Start at `0:00.05` with loud in-media-res dialogue (zero polite filler) **+** a bold **3-second Muted-Friendly Top Hook Banner** (below `@kwentukutu` at `10.8%` Y) **+** physical movement/action in Frame 0 (e.g., moving vehicle or frantic action) to push 3s hold from `52.7% → 65%+`.
2. **Deliver the First Laugh by `0:06–0:08`:** Use rapid Ping-Pong cuts (`4–6s` setup → instant visual payoff) instead of waiting `25s` for the first twist.
3. **Bake In a Built-In Comment-Magnet & Share Trigger (`3.6K → 50K+` Lever!):** Ep 2 hit `3.6K` views with `0` viewer comments & `0` shares. Every Ep 3+ script MUST include an unmistakable *"Gawain mo rin ba 'to?"* hyper-specific Pinoy behavior (e.g., scrolling phone Settings when missing your jeepney stop) or subtle Pinoy math/debate detail that compels viewers to comment and share to Messenger GCs.
4. **Never Leave a `>1.0s` Silent Voice Gap Right Before the Final Twist:** Keep pre-twist pauses tight (`≤0.45s`) or bridge with an open-loop line (*"Pero ang hindi nila alam..."*) so viewers never mistake silence for the end of the Reel.
5. **Target `40s–48s` Zero-Filler Pacing + Rewatchable Visual Twist:** Proved `45%` avg watched and `1.40x` replay rate on Ep 2! Optionally layer ultra-subtle (`-23` to `-25 dB`) copyright-safe comedic BGM at publish to amplify comedy rhythm and share rate.
6. **Voice-Locked Acting & Instant Character Differentiation:** Only enable `.talk` on the character speaking on the audio track (`talk = "off"` during voiceover), and never reuse identical room templates or identical outfits across two characters in the same episode.

---

## 5. `cartoon-shorts` Caption & Retiming Convention

- **Captions in C++ (`films/<name>.cpp`):**
  ```cpp
  Film f = joinShots({{"hookWalk", 2.5, hookWalkShot}, ...});
  f.captions = {
      {"Isang buong", 0.00, 0.42},
      {"taon akong",  0.42, 0.85},
      {"nanghihiram", 0.85, 1.32},
      {"ng 1/4 sheet",1.32, 1.85},
      {"kay Maya.",   1.85, 2.35},
  };
  return f;
  ```
  - **Max 1–4 words per caption**, ~3 updates/sec, zero gaps, **100% script-corrected Taglish spelling**.
- **Zero-Recompile Retiming (`films/<name>_timing.txt`):**
  ```text
  hookWalk   2.5  1
  tearClose  2.0  1
  lateRush   2.8  1
  shockBeat  1.8  0.6   # slow motion for comedic/emotional impact
  ```
  Edit `_timing.txt` to tweak shot lengths, reorder cuts, or slow-mo a beat without touching C++!
