# Kwentukutu (`@kwentukutu`) — Visual Brand, Thumbnail & Facebook Launch Spec

> **Official Page (Page 2 — Pinoy Comedy & Relatable Animated Shorts):**
> - **Page Name:** `Kwentukutu` *(wordplay on "Kwento ko 'to!")*
> - **Handle / Watermark:** `@kwentukutu` (`facebook.com/kwentukutu`)
> - **Category:** `Digital creator`
> - **Bio:** `Kwento ko 'to! Original Pinoy comedy & relatable animated shorts. 🇵🇭😂`
> - **Status:** **LIVE!** Episode 1 (`"Lagi Siyang Nakatitig Sa'kin"`) published as a 9:16 HD Facebook Reel (`2026-12-31`).

---

## 1. Saved Brand Assets (`brand/kwentukutu/`)
- `profile_photo_1080x1080.png` — Circle-safe anthology cast trio (Marco winking, Claire shocked, Kuya laughing) + golden `KWENTUKUTU` pill badge (rendered from `films/kwentukutu_brand.cpp`).
- `cover_photo_1640x624.png` — Desktop + mobile safe ensemble banner (Tatay, Nanay, Claire, Marco, Kuya outside Aling Nena's Sari-Sari Store + `"CUBAO - QUIAPO"` Jeepney) with `KWENTUKUTU` header & center-bottom clearance for FB's profile circle.
- `watermark_1080x1920.png` — Reusable transparent anti-theft `@kwentukutu` overlay for EVERY episode.
- `ep001_thumbnail_1080x1920.png` — Episode 1 Split Dual-POV Facebook Reel Cover (reference template for all future thumbnails!).

---

## 2. Locked Thumbnail Design System (`1080×1920` 9:16 Reel Cover)

Every future `Kwentukutu` episode thumbnail MUST follow this consistent visual language so viewers instantly recognize our brand in the Facebook/TikTok/Shorts feed:

1. **100% Native 3D C++ Source Art (Zero Mismatched AI Art):**
   - Always render clean, **caption-free `--full` (`1080×1920`) stills** directly from the episode's C++ scene or `films/kwentukutu_brand.cpp` so character faces, outfits, and 3D sets match the video 100%.
2. **Signature Split-Frame Layout (Dual-POV / Setup vs. Punchline):**
   - **Top Half (`1080×960`):** Warm/bright setup reaction (e.g., smug/confident character or hook moment).
   - **Center Comic Divider (`y = 944..976`):** Dark ink border `#261b20` + bright yellow core `#ffd847` + central `#e03a32` red circular badge (`VS`, `PERO...`, or `PLOT TWIST`, `144px` diameter, `10px` `#261b20` outline).
   - **Bottom Half (`1080×960`):** Awkward reality / chaotic punchline reaction (clear expressive face + gag prop!).
3. **Locked Fonts (Bundled Open-License in `cartoon-shorts/engine/assets/fonts/`):**
   - **Main Headlines:** `Anton-Regular.ttf` (`118px`, `#fff6d6` top / `#ffdc4a` bottom, `14px` `#261b20` stroke + `(0, 8)` soft drop shadow). Keep to **2–4 punchy words max**!
   - **Top/Bottom Label Pills:** `ArchivoBlack-Regular.ttf` (`44px`, rounded `18px` rect, `7px` `#261b20` outline):
     - Top Pill: `#ffcf3b` warm yellow fill + `#261b20` text (e.g., `POV NIYA:` / `AKALA NIYA:`)
     - Bottom Pill: `#e03a32` bold red fill + `#fffaf0` text (e.g., `TOTOONG NANGYARI:` / `REALITY:`)
   - **Brand Stamp:** `BarlowCondensed-ExtraBold.ttf` (`38px`, `@kwentukutu` centered at `y = 1810px` with `5px` dark outline).
4. **Safe Framing Check:** Always keep both character faces + headlines clear of the very top `180px` and very bottom `100px`, and inspect every generated thumbnail with `read_file` before upload.

---

## 3. Reusable Anti-Theft Watermark Command (Run on Every Finished HD Master!)

Apply `brand/kwentukutu/watermark_1080x1920.png` (`@kwentukutu` at `(540, 208)` upper-center safe zone, ~46% opacity, crisp dark stroke) to every full `1080×1920` master via FFmpeg (zero audio re-encode, high-bitrate H.264):

```powershell
ffmpeg -y -i "films\out\<ep>\<ep>.mp4" -i "brand\kwentukutu\watermark_1080x1920.png" `
  -filter_complex "[0:v][1:v]overlay=0:0:format=auto" `
  -c:v libx264 -crf 17 -preset medium -pix_fmt yuv420p -c:a copy -movflags +faststart `
  "films\out\<ep>\<ep>_kwentukutu.mp4"
```

---

## 4. Proven Facebook Reels Upload & Algorithm Checklist
- **Aspect Ratio Guard:** Native C++ master is `1080×1920` (`9:16`). If adding subtle comedy BGM in CapCut Desktop (`-23` to `-25 dB`, copyright-safe/Meta Sound Collection), ALWAYS set **`Ratio → 9:16`**, trim audio cleanly to video end, and export **`1080P`, `Bit rate: Higher`, `H.264`, `30fps`**.
- **Caption:** 1 short curiosity line (zero spoiler, zero engagement-bait like "Like & Share!").
- **Hashtags:** Exactly **5 targeted tags** (e.g., `#pinoycomedyreels #AnimatedStory #pinoystory #relatemuch #reelsph`) — never 15+ spam tags (`#fyp #viral`).
- **Toggles:** `Public`, `Add AI label: OFF` (stylized non-realistic C++ cartoon), `Boost post: OFF`, `Remixing and original audio use: ON`, Custom Cover uploaded, verify `© Your reel is safe to publish!`.
- **Within 1 Min of Publish:** Post 1 debate/relatable question comment as `Kwentukutu` and **Pin** it.
- **No Group Spam:** Never spam-share to random FB groups or drop page links in other people's comments (1× organic personal story/friend share max; let Reels algorithm drive organic reach!).
