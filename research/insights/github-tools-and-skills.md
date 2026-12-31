# Open-Source GitHub Tools, Templates & Agent Skills (Phase 3 Reference)

> Nahanap sa Phase 1 R&D — ito ang eksaktong open-source ecosystem na ginagamit ng mga viral "Claude-style" programmatic Stickman video pipelines.

## 1. Stickman & Faceless Shorts Repositories (Remotion + ElevenLabs)
- **`deenukhan/stick-figure-shorts`**
  - Specialized agent skill + Remotion framework para sa 20–60s stick-figure story shorts.
  - Programmatic frame-by-frame stickman animation sa code + ElevenLabs voice generation + synced subtitles (zero AI image hallucination).
- **`hassancs91/claude-faceless-shorts-creator`**
  - Pure TSX Remotion faceless shorts factory na may ElevenLabs word-exact synced captions, SFX libraries, at reusable layouts.
- **`remotion-dev/template-prompt-to-video`**
  - Official Remotion starter template na may CLI para i-connect ang script → ElevenLabs TTS → timeline → synced captions → `npx remotion render`.

## 2. Official Remotion Packages to Use in `engine/`
- **`@remotion/elevenlabs`** — Native package para direktang i-convert ang ElevenLabs alignment/timestamp outputs into word-by-word animated captions (karaoke / kinetic pop-up captions) nang walang manual timing!

## 3. How We'll Customize It for Stickman Stories PH
Imbes na i-copy nang raw ang default stickman look nila, gagawin nating **custom PH-branded engine** sa Phase 3:
1. **3 Visual Themes:** Midnight Chalkboard (`page1-sad`), Yellow Pad Ballpen Doodle (`page2-comedy`), High-Contrast Sketch Noir (`page3-twist`).
2. **Boiling-Line Hand-Drawn Filter** (SVG displacement/turbulence) para mukhang totoong hand-drawn animation.
3. **Color-Coded Character Accents + Pinoy Props Library** (electric fan, monobloc chair, jeepney, cellphone glow, tabo, ulan).
4. **Custom Antigravity Project Skills** sa workspace (e.g., script-to-scene JSON, render-episode) para isang command lang ang production workflow.
