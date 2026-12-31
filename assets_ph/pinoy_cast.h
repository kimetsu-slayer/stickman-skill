// Reusable Custom Pinoy Cast & Modular Outfit Library for Stickman Stories PH.
// Zero edits to cartoon-shorts/: links directly against rk::people internal drawing,
// face, pose, walk-cycle, blink, lip-sync, grip, press, shades, and stunt functions.
#pragma once

#include <algorithm>
#include <cmath>
#include <functional>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <vector>

#include "kit/car.h"
#include "kit/people_int.h"

namespace ph {

using namespace rk;
using namespace rk::people;

// ------------------------------------------------------------------ Skin tones (warm & luminous so #33262a ink faces stay crisp)
enum class SkinTone { Fair, Warm, Moreno, DeepTan };

inline Rgba skinColor(SkinTone tone) {
  switch (tone) {
    case SkinTone::Fair:    return Rgba("#fcf0e1");  // fair / chinita-chinito
    case SkinTone::Warm:    return Rgba("#f4d8ba");  // light warm kayumanggi
    case SkinTone::Moreno:  return Rgba("#e6be94");  // warm honey moreno / morena
    case SkinTone::DeepTan: return Rgba("#d6a578");  // rich sun-kissed kayumanggi
  }
  return Rgba("#f4d8ba");
}

inline Rgba skinShade(SkinTone tone, const Rgba& baseShade) {
  // Keep shadows clean cool blue-violet (house style), slightly deeper on warmer skin
  switch (tone) {
    case SkinTone::Fair:    return baseShade;
    case SkinTone::Warm:    return mixHex(baseShade, "#9da8d8", 0.18);
    case SkinTone::Moreno:  return mixHex(baseShade, "#8c92c8", 0.28);
    case SkinTone::DeepTan: return mixHex(baseShade, "#7c7eb8", 0.36);
  }
  return baseShade;
}

// ------------------------------------------------------------------ Modular Pinoy outfits
enum class Outfit {
  Default,
  SchoolBoy,      // PH white polo uniform + navy trim + school patch + ID lanyard + navy slacks
  SchoolGirl,     // PH white blouse + navy sailor collar & ribbon + ID lanyard + pleated navy skirt
  CasualTee,      // Pinoy crew-neck tee (custom accent color) + chest stripe/pocket + maong jeans
  Hoodie,         // Cozy college/commute hoodie (custom accent color) + drawstrings + kangaroo pocket
  PambahaySando,  // Iconic Pinoy ribbed sando tank top + pambahay basketball shorts
  DasterApron,    // Floral Pinoy nanay daster + tied kitchen apron with pocket
  PoloBarong,     // Cream/soft-toned Pinoy polo barong with pintuck panels + slacks
  DriverTee       // Street/jeepney driver tee + classic white "Good Morning" face towel around neck
};

struct Profile {
  std::string who = "marco";       // "marco", "claire", "kuya", "nanay", "tatay"
  Outfit outfit = Outfit::Default;
  std::string accent = "";         // optional primary shirt/hoodie/daster hex override
  std::optional<SkinTone> skin;    // optional skin tone override
  std::optional<bool> glasses;     // optional round glasses override
};

inline Profile profile(const std::string& who,
                       Outfit outfit = Outfit::Default,
                       const std::string& accent = "",
                       std::optional<SkinTone> skin = std::nullopt,
                       std::optional<bool> glasses = std::nullopt) {
  return Profile{who, outfit, accent, skin, glasses};
}

namespace detail {

inline double frontX(double yaw) { return clamp(yaw, -1.1, 1.1) * 46; }
inline void clothFold(Canvas& c, vec2 a, vec2 b, vec2 e, double w, Rgba col) {
  taper(c, a, b, e, 0.6, w, 0.4, col);
}
inline void pantsBand(Canvas& c, double y, const char* col, bool belt = false) {
  c.fillStyle(Rgba(col));
  c.fillRect(-150, y, 300, 220);
  penStroke(c, {{-92, y - 1}, {0, y + 1.8}, {92, y}}, Rgba(INK), 4.0, 0.7);
  if (belt) {
    c.fillStyle(Rgba("#241e22"));
    c.fillRect(-150, y - 1.5, 300, 12);
    penStroke(c, {{-92, y + 10.5}, {0, y + 12}, {92, y + 10.5}}, Rgba(INK), 2.4, 0.7);
  }
}
inline void idLanyard(Canvas& c, double x, double h, const Rgba& laceCol) {
  const Rgba ink(INK);
  // Lanyard strap from collar down to a hanging school ID card
  penStroke(c, {{x - 24, -10}, {x - 14, h * 0.24}, {x - 2, h * 0.46}}, ink, 6.2, 0.6);
  penStroke(c, {{x + 24, -10}, {x + 14, h * 0.24}, {x + 2, h * 0.46}}, ink, 6.2, 0.6);
  penStroke(c, {{x - 24, -10}, {x - 14, h * 0.24}, {x - 2, h * 0.46}}, laceCol, 3.6, 0.6);
  penStroke(c, {{x + 24, -10}, {x + 14, h * 0.24}, {x + 2, h * 0.46}}, laceCol, 3.6, 0.6);
  // Metal clip + laminated ID card
  ell(c, x, h * 0.47, 3.6, 4.2, 0, bothInk(Rgba("#cfd6df"), ink, 2.2));
  const double cx = x - 11.5, cy = h * 0.50;
  piece(c, [&] { c.beginPath(); c.roundRect(cx, cy, 23, 30, 3.2); }, Rgba("#f8f9fc"), ink, 1.4, 2.0);
  c.fillStyle(laceCol);
  c.fillRect(cx + 1.5, cy + 1.5, 20, 6.5);
  c.fillStyle(Rgba("#d8cfc4"));
  c.fillRect(cx + 4.5, cy + 11, 8, 9);
  line(c, {{cx + 14, cy + 13}, {cx + 19.5, cy + 13}}, Rgba("#808899"), 1.6, false);
  line(c, {{cx + 14, cy + 17}, {cx + 19.5, cy + 17}}, Rgba("#808899"), 1.6, false);
  line(c, {{cx + 4.5, cy + 24}, {cx + 19, cy + 24}}, Rgba("#9aa3b2"), 1.5, false);
}

// ------------------------------------------------------------------ 8 Modular Outfits
inline void outfitSchoolBoy(Canvas& c, const Body& b, double yaw, const std::string& accent) {
  const Rgba ink(INK), navy(accent.empty() ? "#25375f" : accent), seam("#c7c0b4"), hi("#ffffff");
  const double h = b.h, x = frontX(yaw), end = h * 0.85;
  weave(c, b, seam, hi, 11, 0.65);
  // Subtle shirt folds
  clothFold(c, {-b.wm - 1, h * 0.48}, {-b.wm + 15, h * 0.54}, {-b.wm + 30, h * 0.52}, 2.8, rgba(seam, 0.7));
  clothFold(c, {b.wm + 1, h * 0.50}, {b.wm - 14, h * 0.56}, {b.wm - 28, h * 0.54}, 2.8, rgba(seam, 0.7));
  // Center button placket + buttons
  penStroke(c, {{x, 26}, {x + 0.6, h * 0.55}, {x, end}}, seam, 2.2, 0.6);
  for (int i = 0; i < 4; i++) button(c, x + 5.5, 42 + i * 28, 3.0, Rgba("#ece8df"));
  // Breast pocket (picture right) with school patch stripe + clipped ballpen
  const double px = x * 0.86 + 29, py = 54;
  piece(c, [&] { poly(c, {{px - 13, py}, {px + 13, py}, {px + 13, py + 22}, {px, py + 27}, {px - 13, py + 22}}); }, Rgba("#f4f1ea"), seam, 1.0, 1.6);
  line(c, {{px - 12, py + 4}, {px + 12, py + 4}}, navy, 2.6, false);
  line(c, {{px - 6, py - 7}, {px - 5, py + 3}}, Rgba("#2a5599"), 3.2, false);  // ballpen clip
  // Undershirt V peek + pointed white polo collar with navy trim
  piece(c, [&] { poly(c, {{x - 20, -18}, {x + 20, -18}, {x, 28}}); }, Rgba("#ece9e1"), seam, 0.9, 1.1);
  for (int s : {-1, 1}) {
    Pts flap{{x, 22, 1}, {x + s * 30, -18, 1}, {x + s * 42, -8, 1}, {x + s * 28, 34, 1}};
    piece(c, [&] { curve(c, flap); }, Rgba("#faf8f3"), ink, 1.2, 2.4);
    penStroke(c, {{x + s * 35, -3}, {x + s * 26, 26}, {x + s * 6, 20}}, navy, 2.6, 0.3);
  }
  // School ID lanyard + slacks & belt
  idLanyard(c, x, h, navy);
  pantsBand(c, end, "#232a40", true);
  // Belt buckle
  piece(c, [&] { c.beginPath(); c.roundRect(x - 7, end, 14, 9.5, 2); }, Rgba("#c8cfd8"), ink, 1.0, 1.4);
}

inline void outfitSchoolGirl(Canvas& c, const Body& b, double yaw, const std::string& accent) {
  const Rgba ink(INK), navy(accent.empty() ? "#273860" : accent), navyDark(mixHex(navy, "#0c1326", 0.38)),
             navyLight(mixHex(navy, "#7d96cc", 0.35)), seam("#c8c2b8");
  const double h = b.h, x = frontX(yaw), waist = h * 0.56;
  // Crisp white blouse upper half
  weave(c, b, seam, Rgba("#ffffff"), 17, 0.55);
  penStroke(c, {{x, 32}, {x + 0.4, waist}}, rgba(seam, 0.7), 2.0, 0.5);
  for (int i = 0; i < 3; i++) button(c, x + 5, 48 + i * 24, 2.7, Rgba("#efece4"));
  // Pleated PH school skirt (lower half)
  c.fillStyle(navy);
  c.fillRect(-150, waist, 300, h - waist + 30);
  // Waistband
  c.fillStyle(navyDark);
  c.fillRect(-150, waist - 2, 300, 13);
  penStroke(c, {{-95, waist - 2}, {0, waist + 1}, {95, waist - 2}}, ink, 3.4, 0.7);
  penStroke(c, {{-95, waist + 11}, {0, waist + 13}, {95, waist + 11}}, ink, 2.4, 0.7);
  // Crisp vertical skirt pleats fanning out slightly toward hem
  for (int i = -4; i <= 4; i++) {
    double topX = x * 0.65 + i * 16.5;
    double botX = x * 0.75 + i * 21.5;
    penStroke(c, {{topX, waist + 12}, {botX, h + 6}}, navyDark, 3.2, 0.6);
    line(c, {{topX + 3.2, waist + 13}, {botX + 3.8, h + 4}}, rgba(navyLight, 0.45), 1.4, false);
  }
  // Subtle tartan/school stripe near skirt hem
  line(c, {{-110, h - 18}, {0, h - 14}, {110, h - 18}}, rgba(Rgba("#f4ebd4"), 0.55), 3.4, false);
  line(c, {{-110, h - 11}, {0, h - 7}, {110, h - 11}}, rgba(navyLight, 0.55), 1.8, false);
  // Classic PH sailor/peter-pan collar + navy ribbon bow
  for (int s : {-1, 1}) {
    Pts col{{x, 28, 1}, {x + s * 34, -18, 1}, {x + s * 46, 6, 1}, {x + s * 30, 38, 1}};
    piece(c, [&] { curve(c, col); }, navy, ink, 1.2, 2.5);
    penStroke(c, {{x + s * 38, 6}, {x + s * 28, 31}, {x + s * 8, 26}}, Rgba("#f6f2e8"), 2.2, 0.3);
  }
  // Ribbon tails + bow knot
  piece(c, [&] { poly(c, {{x - 2, 32}, {x - 16, 62}, {x - 5, 64}, {x + 1, 36}}); }, navyDark, ink, 1.1, 2.0);
  piece(c, [&] { poly(c, {{x + 2, 32}, {x + 16, 62}, {x + 5, 64}, {x - 1, 36}}); }, navyDark, ink, 1.1, 2.0);
  for (int s : {-1, 1}) {
    piece(c, [&] { curve(c, {{x, 32, 1}, {x + s * 17, 23, 1}, {x + s * 18, 41, 1}}); }, navy, ink, 1.1, 2.0);
  }
  piece(c, [&] { c.beginPath(); c.ellipse(x, 32, 5.2, 5.4, 0, 0, 2 * PI); }, navyLight, ink, 1.0, 1.6);
  // School ID lace tucked neatly under the sailor collar & bow
  const double lx = x, cy = h * 0.47;
  penStroke(c, {{lx - 14, 38}, {lx - 2, cy - 4}}, ink, 4.8, 0.5);
  penStroke(c, {{lx + 14, 38}, {lx + 2, cy - 4}}, ink, 4.8, 0.5);
  penStroke(c, {{lx - 14, 38}, {lx - 2, cy - 4}}, Rgba("#b93b3e"), 2.6, 0.5);
  penStroke(c, {{lx + 14, 38}, {lx + 2, cy - 4}}, Rgba("#b93b3e"), 2.6, 0.5);
  piece(c, [&] { c.beginPath(); c.roundRect(lx - 10, cy, 20, 26, 2.8); }, Rgba("#f8f9fc"), ink, 1.3, 1.8);
  c.fillStyle(Rgba("#b93b3e")); c.fillRect(lx - 8.5, cy + 1.5, 17, 5.5);
  c.fillStyle(Rgba("#d8cfc4")); c.fillRect(lx - 6, cy + 9.5, 7, 8);
  line(c, {{lx + 3, cy + 11.5}, {lx + 7.5, cy + 11.5}}, Rgba("#808899"), 1.4, false);
  line(c, {{lx + 3, cy + 15.5}, {lx + 7.5, cy + 15.5}}, Rgba("#808899"), 1.4, false);
}

inline void outfitCasualTee(Canvas& c, const Body& b, double yaw, const std::string& accent) {
  const Rgba ink(INK), base(accent.empty() ? "#c75d43" : accent);
  const Rgba dark(mixHex(base, "#1a1216", 0.34)), light(mixHex(base, "#fff4e2", 0.32)), stripe("#f6efe1");
  const double h = b.h, x = frontX(yaw), end = h * 0.87;
  weave(c, b, dark, light, 23, 0.9);
  // Double varsity/casual chest stripes
  line(c, {{-110, 56}, {x * 0.4, 62}, {110, 56}}, stripe, 11.0);
  line(c, {{-110, 72}, {x * 0.4, 78}, {110, 72}}, rgba(dark, 0.65), 4.5);
  // Small chest pocket
  const double px = x * 0.85 + 28, py = 46;
  piece(c, [&] { poly(c, {{px - 12, py}, {px + 12, py}, {px + 12, py + 20}, {px, py + 24}, {px - 12, py + 20}}); }, base, dark, 1.0, 1.6);
  // Raglan shoulder stitch + side folds
  penStroke(c, {{x - 28, 2}, {x * 0.45 - 42, 34}, {-b.wm - 2, 70}}, rgba(dark, 0.55), 1.8);
  penStroke(c, {{x + 28, 2}, {x * 0.45 + 42, 34}, {b.wm + 2, 70}}, rgba(dark, 0.55), 1.8);
  clothFold(c, {-b.wm - 2, h * 0.58}, {-b.wm + 18, h * 0.64}, {-b.wm + 34, h * 0.62}, 3.2, rgba(dark, 0.72));
  clothFold(c, {b.wm + 2, h * 0.60}, {b.wm - 16, h * 0.66}, {b.wm - 32, h * 0.64}, 3.2, rgba(dark, 0.72));
  // Ribbed crew neck collar
  piece(c, [&] { curve(c, {{x - 32, -16, 1}, {x + 32, -16, 1}, {x + 26, 12}, {x, 22}, {x - 26, 12}}); }, dark, ink, 1.2, 2.2);
  piece(c, [&] { curve(c, {{x - 25, -18, 1}, {x + 25, -18, 1}, {x + 20, 6}, {x, 14}, {x - 20, 6}}); }, Rgba("#efe2cf"), ink, 1.0, 1.4);
  // Maong denim jeans band
  pantsBand(c, end, "#364f78", false);
  c.setLineDash({3.5, 3.0});
  line(c, {{-90, end + 6}, {0, end + 8}, {90, end + 6}}, Rgba("#d8a458"), 1.6, false);
  c.setLineDash({});
}

inline void outfitHoodie(Canvas& c, const Body& b, double yaw, const std::string& accent) {
  const Rgba ink(INK), base(accent.empty() ? "#355c54" : accent);
  const Rgba dark(mixHex(base, "#101b1c", 0.36)), light(mixHex(base, "#dff5ea", 0.28));
  const double h = b.h, x = frontX(yaw), hem = h * 0.78, end = h * 0.89;
  weave(c, b, dark, light, 31, 0.85);
  // Kangaroo front pocket
  piece(c, [&] {
    poly(c, {{x - 34, hem - 46}, {x + 34, hem - 46}, {x + 44, hem - 6}, {x - 44, hem - 6}});
  }, mixHex(base, "#0e1918", 0.12), dark, 1.2, 2.0);
  penStroke(c, {{x - 34, hem - 44}, {x - 42, hem - 10}}, rgba(light, 0.55), 1.6, 0.3);
  penStroke(c, {{x + 34, hem - 44}, {x + 42, hem - 10}}, rgba(light, 0.55), 1.6, 0.3);
  // Ribbed hem cuff
  c.fillStyle(dark);
  c.fillRect(-150, hem, 300, end - hem);
  for (int i = -14; i < 15; i++) {
    double u = i * 8 + x * 0.6;
    line(c, {{u, hem + 2}, {u * 0.98, end - 2}}, rgba(ink, 0.38), 1.5, false);
  }
  penStroke(c, {{-88, hem}, {0, hem + 2.5}, {88, hem}}, ink, 2.4, 0.7);
  // Hoodie collar cowl + cream drawstrings
  Pts cowl{{-54, -18, 1}, {54, -18, 1}, {48, 18}, {x + 12, 34}, {x - 12, 34}, {-48, 18}};
  piece(c, [&] { curve(c, cowl); }, mixHex(base, "#ffffff", 0.08), ink, 1.3, 2.8);
  penStroke(c, {{x - 28, 6}, {x, 22}, {x + 28, 6}}, dark, 2.4, 0.3);
  for (int s : {-1, 1}) {
    penStroke(c, {{x + s * 11, 20}, {x + s * 13, 46}, {x + s * 10, 68}}, ink, 5.2, 0.6);
    penStroke(c, {{x + s * 11, 20}, {x + s * 13, 46}, {x + s * 10, 68}}, Rgba("#f4ecd9"), 2.8, 0.6);
    ell(c, x + s * 10, 70, 2.6, 4.0, 0, bothInk(Rgba("#d8ccb2"), ink, 1.6));
  }
  pantsBand(c, end, "#272b38", false);
}

inline void outfitPambahaySando(Canvas& c, const Body& b, double yaw, const std::string& accent, Rgba skinCol) {
  const Rgba ink(INK), base(accent.empty() ? "#f2f1eb" : accent);
  const Rgba rib(mixHex(base, "#7e8a9c", 0.28)), trim(mixHex(base, "#324c78", 0.45)), shorts("#2c3f66");
  const double h = b.h, x = frontX(yaw), end = h * 0.80;
  // Soft vertical sando ribbing
  for (int i = -12; i <= 12; i++) {
    double u = i * 9 + x * 0.55;
    line(c, {{u * 0.9, 6}, {u, end - 2}}, rgba(rib, 0.35), 1.4, false);
  }
  // Scoop neck + shoulder skin reveal with crisp ribbed sando trim (classic Pinoy sando look)
  piece(c, [&] {
    curve(c, {{x - 28, -20, 1}, {x + 28, -20, 1}, {x + 25, 16}, {x, 38}, {x - 25, 16}});
  }, skinCol, trim, 1.8, 2.8);
  penStroke(c, {{x - 28, -10}, {x - 24, 16}, {x, 38}, {x + 24, 16}, {x + 28, -10}}, trim, 3.6, 0.6);
  // Crisp armhole cutouts showing white sando straps clearly
  for (int s : {-1, 1}) {
    piece(c, [&] {
      curve(c, {{s * (b.wt + 8), -18, 1}, {s * (b.wt - 13), -18, 1}, {s * (b.wt - 7), 24}, {s * (b.wm + 10), 42, 1}});
    }, skinCol, trim, 1.6, 2.2);
  }
  // Relaxed torso folds
  clothFold(c, {-b.wm + 4, h * 0.54}, {-b.wm + 22, h * 0.60}, {-b.wm + 36, h * 0.58}, 2.8, rgba(rib, 0.65));
  clothFold(c, {b.wm - 4, h * 0.56}, {b.wm - 22, h * 0.62}, {b.wm - 36, h * 0.60}, 2.8, rgba(rib, 0.65));
  // Comfy pambahay / basketball shorts with white athletic side stripe
  pantsBand(c, end, "#2b3e64", false);
  line(c, {{-b.wb + 8, end + 3}, {-b.wb + 6, h + 12}}, Rgba("#f4f0e4"), 5.2, false);
  line(c, {{b.wb - 8, end + 3}, {b.wb - 6, h + 12}}, Rgba("#f4f0e4"), 5.2, false);
  // Drawstring bow at waist
  penStroke(c, {{x - 6, end + 6}, {x - 10, end + 20}}, Rgba("#f4f0e4"), 2.4, 0.5);
  penStroke(c, {{x + 6, end + 6}, {x + 10, end + 20}}, Rgba("#f4f0e4"), 2.4, 0.5);
}

inline void outfitDasterApron(Canvas& c, const Body& b, double yaw, const std::string& accent) {
  const Rgba ink(INK), dress(accent.empty() ? "#c95b6e" : accent);
  const Rgba dressDark(mixHex(dress, "#35121d", 0.34)), petal("#fce8cf"), leaf("#66997a");
  const Rgba apron("#f5ebd4"), apronSeam("#c8b68e");
  const double h = b.h, x = frontX(yaw);
  weave(c, b, dressDark, Rgba("#ffd8de"), 41, 0.65);
  // Delicate Pinoy floral daster pattern
  rng r(42);
  for (int i = 0; i < 24; i++) {
    double fx = (r() - 0.5) * 2.0 * b.wb, fy = 12 + r() * (h - 24);
    ell(c, fx + 5, fy + 2, 3.6, 2.0, 0.5, fillInk(rgba(leaf, 0.72)));
    for (int p = 0; p < 5; p++) {
      double a = p * 2 * PI / 5;
      ell(c, fx + std::cos(a) * 3.8, fy + std::sin(a) * 3.8, 2.5, 2.5, 0, fillInk(rgba(petal, 0.85)));
    }
    ell(c, fx, fy, 2.2, 2.2, 0, fillInk(Rgba("#f2b63d")));
  }
  // Scoop house-dress neckline
  piece(c, [&] { curve(c, {{x - 28, -18, 1}, {x + 28, -18, 1}, {x + 22, 10}, {x, 20}, {x - 22, 10}}); }, Rgba("#ebd0b4"), ink, 1.1, 2.0);
  // Kitchen apron straps & bib + wide skirt panel
  for (int s : {-1, 1}) {
    penStroke(c, {{x + s * 28, -14}, {x + s * 26, 42}}, ink, 7.6, 0.7);
    penStroke(c, {{x + s * 28, -14}, {x + s * 26, 42}}, apron, 4.4, 0.7);
  }
  // Apron waist tie band
  piece(c, [&] { poly(c, {{-b.wb - 8, h * 0.44}, {b.wb + 8, h * 0.44}, {b.wb + 8, h * 0.50}, {-b.wb - 8, h * 0.50}}); }, Rgba("#e6d5ad"), ink, 1.1, 2.0);
  // Apron front bib + lower skirt
  piece(c, [&] {
    poly(c, {{x - 29, 34}, {x + 29, 34}, {x + 33, h * 0.46}, {x + 58, h * 0.47}, {x + 64, h * 0.88}, {x - 64, h * 0.88}, {x - 58, h * 0.47}, {x - 33, h * 0.46}});
  }, apron, ink, 1.3, 2.6);
  // Apron trim stripe + front kitchen pocket
  line(c, {{x - 60, h * 0.82}, {x + 60, h * 0.82}}, dress, 3.2, false);
  piece(c, [&] { c.beginPath(); c.roundRect(x - 24, h * 0.56, 48, 34, 5); }, Rgba("#efe2c3"), apronSeam, 1.1, 1.8);
  penStroke(c, {{x, h * 0.56}, {x, h * 0.56 + 34}}, apronSeam, 1.6, 0.5);
  // Warm hem folds at bottom of daster
  clothFold(c, {x - 32, h * 0.90}, {x - 30, h * 0.96}, {x - 26, h}, 2.4, rgba(dressDark, 0.7));
  clothFold(c, {x + 30, h * 0.90}, {x + 28, h * 0.96}, {x + 24, h}, 2.4, rgba(dressDark, 0.7));
}

inline void outfitPoloBarong(Canvas& c, const Body& b, double yaw, const std::string& accent) {
  const Rgba ink(INK), base(accent.empty() ? "#f3e8d2" : accent);
  const Rgba seam(mixHex(base, "#7e6844", 0.42)), emb(mixHex(base, "#b99d6e", 0.55)), hi("#fffdf7");
  const double h = b.h, x = frontX(yaw), end = h * 0.87;
  weave(c, b, seam, hi, 53, 0.8);
  // Twin vertical Pinoy Polo Barong pintuck / embroidery strips
  for (int s : {-1, 1}) {
    double ex = x + s * 26;
    c.fillStyle(rgba(hi, 0.45));
    c.fillRect(ex - 9, 14, 18, end - 26);
    penStroke(c, {{ex - 9, 14}, {ex - 9, end - 12}}, rgba(seam, 0.65), 1.6, 0.6);
    penStroke(c, {{ex + 9, 14}, {ex + 9, end - 12}}, rgba(seam, 0.65), 1.6, 0.6);
    for (int k = 0; k < 7; k++) {
      double y = 26 + k * 18;
      line(c, {{ex - 5, y}, {ex, y - 5}, {ex + 5, y}, {ex, y + 5}, {ex - 5, y}}, emb, 1.5, false);
    }
  }
  // Center placket + pearl buttons
  penStroke(c, {{x, 22}, {x + 0.5, h * 0.55}, {x, end}}, seam, 2.2, 0.6);
  for (int i = 0; i < 4; i++) button(c, x + 5.5, 40 + i * 28, 3.3, Rgba("#faf3e3"));
  // Pointed polo collar
  for (int s : {-1, 1}) {
    Pts col{{x, 22, 1}, {x + s * 30, -18, 1}, {x + s * 42, -6, 1}, {x + s * 25, 34, 1}};
    piece(c, [&] { curve(c, col); }, base, ink, 1.2, 2.4);
  }
  // Slacks
  pantsBand(c, end, "#3a312c", true);
}

inline void outfitDriverTee(Canvas& c, const Body& b, double yaw, const std::string& accent) {
  const Rgba ink(INK), base(accent.empty() ? "#d98b34" : accent);
  const Rgba dark(mixHex(base, "#3c1f0c", 0.36)), light(mixHex(base, "#ffefc8", 0.35));
  const double h = b.h, x = frontX(yaw), end = h * 0.87;
  weave(c, b, dark, light, 61, 0.9);
  clothFold(c, {-b.wm - 2, h * 0.54}, {-b.wm + 18, h * 0.62}, {-b.wm + 34, h * 0.60}, 3.0, rgba(dark, 0.72));
  clothFold(c, {b.wm + 2, h * 0.56}, {b.wm - 18, h * 0.64}, {b.wm - 34, h * 0.62}, 3.0, rgba(dark, 0.72));
  // Crew collar underneath
  piece(c, [&] { curve(c, {{x - 28, -16, 1}, {x + 28, -16, 1}, {x + 20, 12}, {x, 20}, {x - 20, 12}}); }, dark, ink, 1.1, 2.0);
  // Iconic white Pinoy "Good Morning" face towel draped over neck/shoulders!
  Pts neckWrap{{-48, -18, 1}, {48, -18, 1}, {42, 20}, {x + 22, 30}, {x - 22, 30}, {-42, 20}};
  piece(c, [&] { curve(c, neckWrap); }, Rgba("#f6f2e8"), ink, 1.3, 2.6);
  // Hanging towel ends down both sides of chest
  for (int s : {-1, 1}) {
    double tx = x + s * 22;
    double len = s < 0 ? 114 : 96;
    piece(c, [&] {
      poly(c, {{tx - 13, 16}, {tx + 13, 16}, {tx + 15, len}, {tx - 15, len}});
    }, Rgba("#f7f4ec"), ink, 1.2, 2.4);
    // Classic red/blue "Good Morning" stripe near towel edge + fringe ticks
    line(c, {{tx - 13, len - 18}, {tx + 13, len - 18}}, Rgba("#c83838"), 3.2, false);
    line(c, {{tx - 13, len - 12}, {tx + 13, len - 12}}, Rgba("#2c5490"), 2.0, false);
    for (int f = -2; f <= 2; f++) line(c, {{tx + f * 5.2, len}, {tx + f * 5.2, len + 5}}, Rgba("#b8b0a0"), 1.6, false);
  }
  pantsBand(c, end, "#30476b", false);
}

// ------------------------------------------------------------------ 5 Starter Pinoy Hair Styles
// 1. Marco: modern messy side-swept dark Pinoy hair with smooth soft comma-curtain lock
inline Hair hairMarco() {
  Hair h; h.on = true; h.col = "#2c232b"; h.dark = "#151018"; h.hi = "#5c4c60"; h.volume = 5.5; h.top = 6;
  h.line = {
    {-175, 56}, {-140, 52}, {-112, 44}, {-94, 34}, {-80, 22}, {-72, 6},
    {-64, -22}, {-54, -44}, {-30, -56}, {-6, -55}, {18, -58}, {44, -52},
    {62, -30}, {70, 4}, {78, 22}, {94, 34}, {112, 44}, {140, 52}, {175, 56}
  };
  // Smooth rounded swept front lock leaning gently over the forehead
  Lock sweep; sweep.sway = 1.0;
  sweep.p = {
    {-72, -46, 56, 1, 30}, {-76, -80, 54, 0, -4}, {-48, -112, 48, 0, 14},
    {-4, -124, 42, 0, 32}, {44, -118, 22, 0, 46}, {74, -90, 8, 0, 56},
    {72, -52, 48, 1, 58}, {46, -42, 76, 0, 74}, {18, -56, 86, 0, 86},
    {-6, -40, 90, 0, 82}, {-34, -56, 84, 0, 68}, {-56, -44, 74, 1, 52}
  };
  sweep.shine = {
    {-48, -86, 56, 0, 14}, {-12, -108, 46, 0, 30}, {30, -106, 30, 0, 44},
    {46, -94, 24, 0, 48}, {14, -96, 46, 0, 44}, {-26, -90, 56, 0, 26}
  };
  sweep.strands = {
    {{-42, -96, 54, 0, 24}, {-24, -76, 72, 0, 52}, {-8, -48, 86, 0, 78}},
    {{8, -106, 44, 0, 36}, {24, -84, 66, 0, 62}, {42, -52, 76, 0, 74}},
    {{-18, -104, 50, 0, 30}, {2, -82, 74, 0, 62}, {16, -62, 86, 0, 82}}
  };
  h.locks.push_back(sweep);
  h.strands = {
    {{-78, -28, 0}, {-84, -4, 0}, {-86, 16, 0}},
    {{78, -28, 0}, {84, -4, 0}, {86, 16, 0}},
    {{-108, -48, 0}, {-116, -16, 0}, {-122, 18, 0}},
    {{108, -48, 0}, {116, -16, 0}, {122, 18, 0}}
  };
  return h;
}

// 2. Claire: sleek dark Pinoy layered hair with wispy bangs & open chin clearance so collars/ribbons shine
inline Hair hairClaire() {
  Hair h; h.on = true; h.col = "#28202b"; h.dark = "#140f18"; h.hi = "#5c4d66"; h.volume = 9; h.top = 7;
  h.line = {
    {-175, 94}, {-122, 94}, {-84, 88}, {-62, 78, 1}, {-58, 36}, {-56, -10},
    {-52, -38, 1}, {-26, -42}, {0, -40}, {26, -43}, {52, -38, 1},
    {56, -10}, {58, 36}, {62, 78, 1}, {84, 88}, {122, 94}, {175, 94}
  };
  // Layered shoulder-grazing back hair: tapers neatly under chin (y=102) so sailor collar & bow stay visible!
  Lock back; back.behind = true; back.sway = 0.45;
  back.p = {
    {-102, -16, 0}, {-64, -64, -30}, {64, -64, -30}, {102, -16, 0},
    {114, 48, -10}, {110, 96, -20, 1}, {66, 104, -46}, {0, 102, -56},
    {-66, 104, -46}, {-110, 96, -20, 1}, {-114, 48, -10}
  };
  back.strands = {
    {{-88, 32, -16}, {-92, 66, -20}, {-88, 92, -24}},
    {{88, 32, -16}, {92, 66, -20}, {88, 92, -24}}
  };
  h.locks.push_back(back);
  // Subtle front wispy bang lines
  h.strands = {
    {{-36, -98, 0}, {-34, -70, 0}, {-32, -44, 0}},
    {{-12, -102, 0}, {-10, -70, 0}, {-10, -42, 0}},
    {{14, -102, 0}, {12, -70, 0}, {12, -42, 0}},
    {{38, -98, 0}, {36, -70, 0}, {34, -44, 0}},
    {{-78, -16, 0}, {-82, 34, 0}, {-80, 78, 0}},
    {{78, -16, 0}, {82, 34, 0}, {80, 78, 0}}
  };
  return h;
}

// 3. Kuya: clean short Pinoy textured crop / fade with upbeat top tuft
inline Hair hairKuya() {
  Hair h; h.on = true; h.col = "#241e23"; h.dark = "#120e12"; h.hi = "#524654"; h.volume = 4; h.top = 6;
  h.line = {
    {-175, 42}, {-136, 38}, {-108, 30}, {-92, 18}, {-82, 4}, {-74, -16},
    {-64, -42}, {-40, -56}, {-12, -62}, {16, -62}, {42, -56}, {64, -42},
    {74, -16}, {82, 4}, {92, 18}, {108, 30}, {136, 38}, {175, 42}
  };
  // Short textured spiky tuft on top
  Lock tuft; tuft.sway = 0.55;
  tuft.p = {
    {-62, -58, 56, 1, 32}, {-66, -92, 50, 0, 2}, {-32, -120, 42, 1, 20},
    {-16, -110, 44, 0, 26}, {8, -130, 32, 1, 36}, {28, -114, 24, 0, 42},
    {58, -120, 10, 1, 48}, {72, -88, 12, 0, 56}, {64, -58, 52, 1, 56},
    {28, -66, 76, 0, 76}, {-18, -66, 80, 0, 74}
  };
  tuft.shine = {
    {-38, -98, 48, 0, 18}, {4, -116, 36, 0, 34}, {40, -108, 22, 0, 44},
    {12, -102, 42, 0, 42}, {-26, -90, 54, 0, 24}
  };
  tuft.strands = {
    {{-34, -74, 68, 0, 46}, {-24, -98, 52, 0, 32}, {-26, -112, 44, 0, 24}},
    {{6, -74, 74, 0, 62}, {10, -100, 48, 0, 44}, {10, -120, 36, 0, 38}}
  };
  h.locks.push_back(tuft);
  h.strands = {
    {{-84, -36, 0}, {-90, -14, 0}, {-92, 4, 0}},
    {{84, -36, 0}, {90, -14, 0}, {92, 4, 0}}
  };
  return h;
}

// 4. Nanay: warm espresso-brown hair parted softly with a classic Pinoy hair bun
inline Hair hairNanay() {
  Hair h; h.on = true; h.col = "#362729"; h.dark = "#1c1215"; h.hi = "#694f54"; h.volume = 6; h.top = 5;
  h.line = {
    {-175, 68}, {-136, 66}, {-104, 58}, {-84, 46}, {-74, 24}, {-68, -6},
    {-60, -38}, {-36, -54}, {-8, -64, 1}, {18, -54}, {48, -44}, {64, -22},
    {70, 8}, {78, 34}, {96, 52}, {126, 64}, {175, 68}
  };
  // Cozy round hair bun perched high-back
  Lock bun; bun.behind = true; bun.sway = 0.25;
  bun.p = {
    {-42, -96, -24}, {-48, -132, -32}, {-24, -156, -38}, {0, -162, -40},
    {24, -156, -38}, {48, -132, -32}, {42, -96, -24}, {18, -86, -20}, {-18, -86, -20}
  };
  bun.shine = {
    {-26, -134, -30}, {-6, -150, -36}, {18, -146, -34}, {10, -134, -30}, {-14, -128, -28}
  };
  bun.strands = {
    {{-28, -112, -26}, {0, -126, -34}, {28, -112, -26}},
    {{-22, -136, -32}, {0, -144, -36}, {22, -136, -32}}
  };
  h.locks.push_back(bun);
  h.strands = {
    {{-10, -70, 0}, {-36, -56, 0}, {-64, -34, 0}},
    {{-6, -70, 0}, {24, -56, 0}, {58, -32, 0}},
    {{-82, -22, 0}, {-84, 12, 0}, {-82, 42, 0}},
    {{82, -22, 0}, {84, 12, 0}, {82, 42, 0}}
  };
  return h;
}

// 5. Tatay: neat short graying/salt-and-pepper side-combed hair with soft executive part
inline Hair hairTatay() {
  Hair h; h.on = true; h.col = "#4c4954"; h.dark = "#28252e"; h.hi = "#9995a6"; h.volume = 4.5; h.top = 6;
  h.line = {
    {-175, 48}, {-138, 44}, {-110, 36}, {-94, 24}, {-82, 10}, {-74, -14},
    {-64, -44}, {-42, -62}, {-22, -70, 1}, {8, -64}, {42, -60}, {66, -42},
    {74, -14}, {82, 10}, {94, 24}, {110, 36}, {138, 44}, {175, 48}
  };
  // Gentle side-combed wave crest on top so Tatay's silhouette has sculpted personality
  Lock comb; comb.sway = 0.2;
  comb.p = {
    {-54, -66, 56, 1, 24}, {-46, -98, 48, 0, 10}, {-12, -114, 42, 0, 30},
    {34, -112, 24, 0, 46}, {64, -88, 12, 0, 56}, {62, -60, 48, 1, 56},
    {22, -66, 74, 0, 74}, {-20, -68, 76, 0, 70}
  };
  comb.shine = {
    {-30, -94, 48, 0, 20}, {10, -104, 38, 0, 38}, {40, -98, 24, 0, 48},
    {14, -92, 46, 0, 46}, {-20, -88, 54, 0, 28}
  };
  comb.strands = {
    {{-34, -80, 62, 0, 36}, {4, -94, 52, 0, 48}, {44, -84, 34, 0, 52}},
    {{-24, -74, 68, 0, 46}, {16, -84, 56, 0, 56}, {50, -74, 40, 0, 56}}
  };
  h.locks.push_back(comb);
  h.strands = {
    {{-84, -22, 0}, {-88, 2, 0}, {-88, 20, 0}},
    {{84, -22, 0}, {88, 2, 0}, {88, 20, 0}}
  };
  return h;
}

// 6. Paolo: Pinoy male classmate with dark curly/wavy hair (great with glasses!)
inline Hair hairPaolo() {
  Hair h; h.on = true; h.col = "#2a2024"; h.dark = "#140e12"; h.hi = "#59464e";
  h.volume = 8; h.top = 11; h.bumps = 15; h.bump = 7;
  h.line = {
    {-175, 52}, {-130, 48}, {-102, 28}, {-90, 14, 1}, {-76, 12, 1}, {-66, -18},
    {-54, -44}, {-32, -52}, {-8, -56}, {18, -54}, {44, -48}, {64, -28},
    {74, 6}, {86, 14, 1}, {102, 28}, {130, 48}, {175, 52}
  };
  rng r(19);
  for (int i = 0; i < 24; i++) {
    double lon = -146 + (i % 8) * 40 + (i / 8 % 2) * 18 + r() * 8;
    double y = -88 + (i / 8) * 28 + r() * 8, a0 = r() * 6;
    if (std::fabs(lon) < 70 && y > -56) continue;
    std::vector<P3> s;
    for (int k = 0; k <= 5; k++) { double a = a0 + k * 0.72; s.push_back({lon + std::cos(a) * 5.5, y + std::sin(a) * 5.5, 0}); }
    h.strands.push_back(s);
  }
  return h;
}

// 7. Bea: Pinoy female classmate with sleek dark high ponytail & bangs
inline Hair hairBea() {
  Hair h; h.on = true; h.col = "#2d2128"; h.dark = "#160f14"; h.hi = "#5e4a56"; h.volume = 6; h.top = 5;
  h.line = {
    {-175, 62}, {-134, 58}, {-102, 48}, {-82, 34}, {-72, 8}, {-62, -26},
    {-48, -42, 1}, {-22, -46}, {4, -44}, {30, -48}, {52, -40, 1},
    {64, -18}, {72, 12}, {84, 38}, {104, 50}, {134, 58}, {175, 62}
  };
  // High swinging ponytail behind head + side drape
  Lock pony; pony.behind = true; pony.sway = 1.1;
  pony.p = {
    {26, -86, -34}, {66, -118, -42}, {112, -96, -36}, {136, -42, -28},
    {140, 26, -24, 1}, {116, 72, -28, 1}, {88, 42, -32}, {92, -16, -36}, {64, -62, -38}
  };
  pony.shine = {
    {62, -104, -38}, {96, -86, -34}, {116, -40, -28}, {102, -46, -32}, {74, -84, -36}
  };
  pony.strands = {
    {{66, -98, -38}, {104, -56, -32}, {118, 18, -26}},
    {{54, -84, -36}, {94, -36, -32}, {102, 38, -28}}
  };
  h.locks.push_back(pony);
  h.strands = {
    {{-34, -96, 0}, {-32, -68, 0}, {-30, -46, 0}},
    {{-8, -100, 0}, {-6, -68, 0}, {-6, -46, 0}},
    {{18, -98, 0}, {16, -68, 0}, {14, -46, 0}},
    {{-78, -24, 0}, {-82, 12, 0}, {-80, 42, 0}},
    {{78, -24, 0}, {82, 12, 0}, {80, 42, 0}}
  };
  return h;
}

inline void extraBea(Canvas& c, double yaw, double pitch) {
  // Cute yellow ponytail scrunchie ring + small studs
  vec3 sc = turnHead({52, -88, -26}, yaw, pitch);
  if (sc.z < 40) ell(c, sc.x, sc.y, 13, 9, -0.5, bothInk(Rgba("#f2c23e"), Rgba(INK), 3.0));
  for (int s : {-1, 1}) {
    vec3 p = turnHead({s * 88.0, 56, 34}, yaw, pitch);
    if (p.z > 8) ell(c, p.x, p.y, 4.8, 4.8, 0, bothInk(Rgba("#f5e8cc"), Rgba(INK), 2.8));
  }
}
inline void extraClaire(Canvas& c, double yaw, double pitch) {
  // Gold stud earrings
  for (int s : {-1, 1}) {
    vec3 p = turnHead({s * 88.0, 58, 34}, yaw, pitch);
    if (p.z > 8) ell(c, p.x, p.y, 5.2, 6.2, 0, bothInk(Rgba("#f6c542"), Rgba(INK), 3.0));
  }
  // Cute red/coral side hairclip above picture-right temple
  vec3 clip = onHead(50, -48, yaw, pitch, 104);
  if (clip.z > 15) {
    double k = clamp(clip.z / 104.0, 0.25, 1.0);
    at(c, {.x = clip.x, .y = clip.y, .rot = 16, .sx = k, .sy = 1}, [&] {
      piece(c, [&] { c.beginPath(); c.roundRect(-14, -4.5, 28, 9, 4.5); }, Rgba("#e65858"), Rgba(INK), 1.4, 2.0);
      line(c, {{-8, -1.5}, {8, -1.5}}, Rgba("#ffb8b8"), 1.6, false);
    });
  }
}

inline void extraNanay(Canvas& c, double yaw, double pitch) {
  // Warm pearl stud earrings
  for (int s : {-1, 1}) {
    vec3 p = turnHead({s * 90.0, 56, 32}, yaw, pitch);
    if (p.z > 8) ell(c, p.x, p.y, 6.0, 6.0, 0, bothInk(Rgba("#faf4ea"), Rgba(INK), 3.0));
  }
}

inline void extraTatay(Canvas& c, double yaw, double pitch) {
  // Neat Pinoy salt-and-pepper moustache
  vec3 p = onHead(0, 40, yaw, pitch);
  double k = clamp(p.z / 106.0, 0.2, 1.0);
  at(c, {.x = p.x, .y = p.y, .sx = k, .sy = 1}, [&] {
    for (int s : {-1, 1}) {
      curve(c, {{0, -6, 1}, {s * 14.0, -9}, {s * 30.0, -2}, {s * 38.0, 6, 1}, {s * 22.0, 9}, {s * 7.0, 6}, {0, 2, 1}});
      paint(c, bothInk(Rgba("#4d4852"), Rgba(INK), 4.2));
      line(c, {{s * 8.0, -1}, {s * 20.0, 1}, {s * 30.0, 5}}, Rgba("#96919e"), 1.8);
    }
  });
}

// ------------------------------------------------------------------ Profile -> Cast + SkinTone builder
struct BuiltCast {
  Cast cast;
  SkinTone skin = SkinTone::Warm;
};

inline BuiltCast buildCast(const Profile& prof) {
  BuiltCast out;
  Cast& c = out.cast;
  c.name = prof.who;
  Outfit o = prof.outfit;

  if (prof.who == "marco") {
    out.skin = SkinTone::Warm;
    c.body = {.wt = 56, .wm = 61, .wb = 63, .h = 184, .col = "#f6f4ee"};
    c.hair = hairMarco();
    c.legs = 254;
    c.h = 1.00;
    c.eyeX = 30; c.eyeY = 2; c.eyeS = 1.04; c.browY = -10; c.mouthY = 6;
    c.cut = {{{1.8, -10}, {1.8, 28}, {1.3, 14}, {1.6, -18}, {0.9, 10}}};
    if (o == Outfit::Default) o = Outfit::SchoolBoy;
  } else if (prof.who == "claire") {
    out.skin = SkinTone::Fair;
    c.body = {.wt = 46, .wm = 56, .wb = 66, .h = 186, .col = "#f7f5f0"};
    c.hair = hairClaire();
    c.extra = extraClaire;
    c.legs = 242;
    c.h = 0.94;
    c.eyeX = 28; c.eyeY = 2; c.eyeS = 1.06; c.browTop = -36; c.mouthY = 4;
    c.cut = {{{1.5, 18}, {1.7, -14}, {1.4, 34}, {1.5, 12}, {0.8, -6}}};
    if (o == Outfit::Default) o = Outfit::SchoolGirl;
  } else if (prof.who == "kuya") {
    out.skin = SkinTone::Moreno;
    c.body = {.wt = 61, .wm = 68, .wb = 70, .h = 188, .col = "#c75d43"};
    c.hair = hairKuya();
    c.legs = 252;
    c.h = 1.03;
    c.eyeX = 31; c.eyeY = 3; c.eyeS = 1.02; c.browY = -8; c.mouthY = 7;
    c.cut = {{{2.0, 6}, {1.9, 22}, {1.5, 10}, {1.5, -24}, {0.8, 6}}};
    if (o == Outfit::Default) o = Outfit::CasualTee;
  } else if (prof.who == "nanay") {
    out.skin = SkinTone::Moreno;
    c.body = {.wt = 50, .wm = 72, .wb = 82, .h = 226, .cr = 0.80, .ch = 0.08, .col = "#c95b6e"};
    c.hair = hairNanay();
    c.extra = extraNanay;
    c.legs = 208;
    c.h = 0.92;
    c.eyeX = 28; c.eyeY = 3; c.eyeS = 1.02; c.browY = -6; c.mouthY = 6;
    c.cut = {{{1.7, 22}, {2.0, -10}, {1.4, 32}, {1.6, 16}, {0.8, -12}}};
    if (o == Outfit::Default) o = Outfit::DasterApron;
  } else if (prof.who == "tatay") {
    out.skin = SkinTone::DeepTan;
    c.body = {.wt = 60, .wm = 78, .wb = 82, .h = 190, .cr = 0.64, .ch = 0.16, .col = "#f3e8d2"};
    c.hair = hairTatay();
    c.extra = extraTatay;
    c.legs = 232;
    c.h = 0.98;
    c.eyeX = 30; c.eyeY = 4; c.eyeS = 1.00; c.browY = -4; c.mouthY = 10;
    c.cut = {{{1.9, -24}, {2.4, -12}, {1.3, -20}, {1.7, 24}, {0.9, -18}}};
    if (o == Outfit::Default) o = Outfit::PoloBarong;
  } else if (prof.who == "paolo") {
    out.skin = SkinTone::Moreno;
    c.body = {.wt = 55, .wm = 60, .wb = 63, .h = 184, .col = "#f6f4ee"};
    c.hair = hairPaolo();
    c.glasses.on = true;
    c.legs = 248;
    c.h = 0.98;
    c.eyeX = 32; c.eyeY = 3; c.eyeS = 1.06; c.browY = -12; c.mouthY = 7;
    c.cut = {{{1.7, 14}, {1.8, -16}, {1.4, 22}, {1.5, -14}, {0.8, 12}}};
    if (o == Outfit::Default) o = Outfit::SchoolBoy;
  } else if (prof.who == "bea") {
    out.skin = SkinTone::Warm;
    c.body = {.wt = 46, .wm = 55, .wb = 66, .h = 186, .col = "#f7f5f0"};
    c.hair = hairBea();
    c.extra = extraBea;
    c.legs = 240;
    c.h = 0.93;
    c.eyeX = 28; c.eyeY = 2; c.eyeS = 1.05; c.browTop = -36; c.mouthY = 4;
    c.cut = {{{1.6, 12}, {1.7, -18}, {1.3, 28}, {1.5, 10}, {0.8, -8}}};
    if (o == Outfit::Default) o = Outfit::SchoolGirl;
  } else {
    throw std::runtime_error("Unknown Pinoy character '" + prof.who + "'. Have: marco, claire, kuya, nanay, tatay, paolo, bea");
  }

  if (prof.skin) out.skin = *prof.skin;
  if (prof.glasses) c.glasses.on = *prof.glasses;

  const std::string acc = prof.accent;
  const Rgba sc = skinColor(out.skin);

  // Keep total character height consistent when swapping between long skirt/dress (h=228) and pants (h=186)
  const double baseTotal = c.body.h + c.legs;
  auto setTorsoHeight = [&](double newH) {
    c.body.h = newH;
    c.legs = std::max(190.0, baseTotal - newH);
  };

  // Adjust body hem silhouette for skirt/dress vs trousers/shorts + attach outfit drawer
  switch (o) {
    case Outfit::SchoolBoy:
      setTorsoHeight(std::min(c.body.h, 188.0));
      c.body.col = "#f6f4ee";
      c.outfit = [acc](Canvas& k, const Body& b, double y) { outfitSchoolBoy(k, b, y, acc); };
      break;
    case Outfit::SchoolGirl:
      setTorsoHeight(228.0); c.body.wb = std::max(c.body.wb, 76.0); c.body.cr = 0.82; c.body.ch = 0.08;
      c.body.col = "#f7f5f0";
      c.outfit = [acc](Canvas& k, const Body& b, double y) { outfitSchoolGirl(k, b, y, acc); };
      break;
    case Outfit::CasualTee:
      setTorsoHeight(std::min(c.body.h, 188.0)); c.body.cr = 0.62; c.body.ch = 0.16;
      c.body.col = acc.empty() ? "#c75d43" : acc;
      c.outfit = [acc](Canvas& k, const Body& b, double y) { outfitCasualTee(k, b, y, acc); };
      break;
    case Outfit::Hoodie:
      setTorsoHeight(std::min(c.body.h, 192.0)); c.body.cr = 0.64; c.body.ch = 0.16;
      c.body.col = acc.empty() ? "#355c54" : acc;
      c.outfit = [acc](Canvas& k, const Body& b, double y) { outfitHoodie(k, b, y, acc); };
      break;
    case Outfit::PambahaySando:
      setTorsoHeight(std::min(c.body.h, 188.0)); c.body.cr = 0.62; c.body.ch = 0.16;
      c.body.col = acc.empty() ? "#f2f1eb" : acc;
      c.outfit = [acc, sc](Canvas& k, const Body& b, double y) { outfitPambahaySando(k, b, y, acc, sc); };
      break;
    case Outfit::DasterApron:
      setTorsoHeight(228.0); c.body.wb = std::max(c.body.wb, 80.0); c.body.cr = 0.82; c.body.ch = 0.08;
      c.body.col = acc.empty() ? "#c95b6e" : acc;
      c.outfit = [acc](Canvas& k, const Body& b, double y) { outfitDasterApron(k, b, y, acc); };
      break;
    case Outfit::PoloBarong:
      setTorsoHeight(std::min(c.body.h, 190.0)); c.body.cr = 0.64; c.body.ch = 0.16;
      c.body.col = acc.empty() ? "#f3e8d2" : acc;
      c.outfit = [acc](Canvas& k, const Body& b, double y) { outfitPoloBarong(k, b, y, acc); };
      break;
    case Outfit::DriverTee:
      setTorsoHeight(std::min(c.body.h, 190.0)); c.body.cr = 0.62; c.body.ch = 0.16;
      c.body.col = acc.empty() ? "#d98b34" : acc;
      c.outfit = [acc](Canvas& k, const Body& b, double y) { outfitDriverTee(k, b, y, acc); };
      break;
    case Outfit::Default:
      break;
  }

  return out;
}

// ------------------------------------------------------------------ Acting engine (exact mirror of rk::people Acting)
inline double reach(const Key& k, double t, double speed, double bounce) {
  double d = k.dur * speed, late = t - k.t - d;
  if (d <= 0) return t < k.t ? 0 : 1;
  if (late < 0) return ease(clamp((t - k.t) / d), k.ease);
  return late < 0.6 ? 1 + k.settle * bounce * std::exp(-8 * late) * std::sin(20 * late) : 1;
}
struct Hold {
  double v = 0, on = 0;
  void to(double target, double w) { v = on > 0 ? lerp(v, target, w) : target; on = on >= 1 ? 1 : lerp(on, 1, clamp(w)); }
  double over(double base) const { return lerp(base, v, on); }
};
struct HandHold { vec2 v; double on = 0; };
constexpr double LEAD = 2 / 30.0;
inline double popAt(double u) { return u <= 0 ? 0 : u < 0.067 ? ease(u / 0.067, "out") : 1 + 1.25 * std::exp(-11 * (u - 0.067)) * std::sin(18 * (u - 0.067)); }
inline double dartAt(double u) { return u <= 0 ? 0 : smoothstep(0, 0.05, u) * (1 - smoothstep(0.21, 0.28, u)); }
inline double blinkAt(double u) { return u < -1e-6 || u > 0.0999 ? 0 : u < 0.0666 ? 1 : 0.5; }

struct Acting {
  const Cast* who = nullptr;
  std::vector<Key> keys;
  std::vector<double> blinks;
  vec3 home;
  std::optional<vec3> wheel[2];
  double seed = 0;
  std::string rest = "stand";
  struct Grip { vec3 p; double on = 0; };
  struct Walk { bool on = false; vec3 a, b; double s = 0, k = 1; bool open = false; double strut = 0; Spine rest; };
  struct Frame { Fig f; vec3 at; Grip grip[2]; Walk walk; Grip press[2]; double push = 1, seat = 0, spin = 0, squash = 0; bool hang = false; };
  static vec2 handOf(const Spine& s, bool left) { auto* a = left ? s.armL : s.armR; return {a[LIMB - 1][0], a[LIMB - 1][1]}; }

  Frame play(double t) const {
    Pose P = poseOf(rest); Fig f; f.s = spineOf(*who, P); f.face = faceOf("deadpan"); flags(f, P); f.time = t;
    Hold yaw, pitch, tilt, lean, sweat, shake, squeeze, wind, pop;
    vec2 dart; bool darting = false; Walk walk; HandHold hand[2]; Grip grip[2], press[2];
    double push = 1, slam = 0, shades = 0, inHand = 0; std::string talk; double sweatFrom = -1; vec3 at = home;
    for (int i = 0; i < 2; i++) if (wheel[i]) grip[i] = {*wheel[i], P.seat ? 1.0 : 0.0};
    for (const Key& k : keys) {
      if (t < k.t) break;
      double body = reach(k, t, 1, 1), head = reach(k, t - (k.gaze && k.yaw && k.dur > 0 ? LEAD : 0), 0.85, 1),
             eyes = reach(k, t, 0.55, 0.3), look = reach(k, t, 0.5, 1.6), brow = reach(k, t, 0.75, 2.6), lips = reach(k, t, 0.6, 0.6);
      if (!k.pose.empty()) {
        P = poseOf(k.pose); f.s = mixNumbers(f.s, spineOf(*who, P), body); if (body > 0.5) flags(f, P);
        for (int i = 0; i < 2; i++) {
          if (!(i ? k.handR : k.handL)) hand[i].on = lerp(hand[i].on, 0, clamp(body));
          if (!(i ? k.gripR : k.gripL) && !(wheel[i] && P.seat)) grip[i].on = lerp(grip[i].on, 0, clamp(body));
          else if (wheel[i] && P.seat && !(i ? k.handR : k.handL)) { grip[i].p = *wheel[i]; grip[i].on = lerp(grip[i].on, 1, clamp(body)); }
        }
      }
      if (!k.face.empty()) {
        const Face& a = faceOf(k.face);
        f.face.eyeL = mixEye(f.face.eyeL, a.eyeL, eyes); f.face.eyeR = mixEye(f.face.eyeR, a.eyeR, eyes);
        f.face.browL = mixNumbers(f.face.browL, a.browL, brow); f.face.browR = mixNumbers(f.face.browR, a.browR, brow);
        f.face.mouth = mixMouth(f.face.mouth, a.mouth, lips);
        if (a.sweat) { if (sweatFrom < 0) sweatFrom = k.t; } else if (sweat.on <= 0 || sweat.v < 0.05) sweatFrom = -1;
        f.face.sweat = a.sweat; f.face.skin = mixNumbers(f.face.skin, a.skin, lips);
      }
      for (auto* n : {&k.eyes, &k.eyeL}) if (!n->empty()) f.face.eyeL = mixEye(f.face.eyeL, eyeOf(*n), eyes);
      for (auto* n : {&k.eyes, &k.eyeR}) if (!n->empty()) f.face.eyeR = mixEye(f.face.eyeR, eyeOf(*n), eyes);
      if (!k.brows.empty()) { auto b = browsOf(k.brows); f.face.browL = mixNumbers(f.face.browL, b[0], brow); f.face.browR = mixNumbers(f.face.browR, b[1], brow); }
      if (!k.mouth.empty()) f.face.mouth = mixMouth(f.face.mouth, mouthOf(k.mouth), lips);
      if (k.gaze) f.gaze = f.gaze + (*k.gaze - f.gaze) * look;
      if (k.browL) f.browL = lerp(f.browL, *k.browL, brow);
      if (k.browR) f.browR = lerp(f.browR, *k.browR, brow);
      if (k.glasses) f.glasses = lerp(f.glasses, *k.glasses, body);
      auto set = [&](Hold& h, const std::optional<double>& v, double base, double w) { if (!v) return; if (h.on <= 0) h.v = base; h.on = 1; h.v = lerp(h.v, *v, w); };
      set(yaw, k.yaw, f.s.yaw, head); set(pitch, k.pitch, f.s.pitch, head); set(tilt, k.tilt, f.s.tilt, head);
      set(lean, k.lean, f.s.lean, body); set(sweat, k.sweat, 0, clamp(body));
      if (k.sweat) { if (*k.sweat > 0 && sweatFrom < 0) sweatFrom = k.t; }
      set(shake, k.shake, 0, clamp(body));
      for (int i = 0; i < 2; i++) if (auto& h = i ? k.handR : k.handL) {
        vec2 from = hand[i].on > 0 ? hand[i].v : handOf(f.s, !i) - neckOf(*who, f.s);
        hand[i].v = from + (*h - from) * body; hand[i].on = 1; grip[i].on = lerp(grip[i].on, 0, clamp(body));
      }
      for (int i = 0; i < 2; i++) if (auto& g = i ? k.gripR : k.gripL) {
        grip[i].p = grip[i].on > 0 ? mix(grip[i].p, *g, body) : *g; grip[i].on = lerp(grip[i].on, 1, clamp(body));
      }
      set(squeeze, k.squeeze, 0, clamp(body)); set(wind, k.wind, 0, clamp(body));
      if (k.pop) { if (pop.on <= 0) pop.v = 0; pop.on = 1; pop.v = lerp(pop.v, *k.pop, k.dur > 0 ? popAt(t - k.t) : 1); }
      if (k.dart) { double u = dartAt(t - k.t); dart = dart + (*k.dart - dart) * u; darting = darting || u > 0; }
      if (k.blink) f.blink = std::max(f.blink, blinkAt(t - k.t));
      if (k.shades) shades = lerp(shades, *k.shades, k.dur > 0 ? clamp(body, 0, 1.15) : 1);
      if (k.shadesInHand) inHand = k.dur > 0 ? lerp(inHand, *k.shadesInHand, clamp((t - k.t) / k.dur)) : *k.shadesInHand;
      if (k.glint > 0 && t < k.t + k.glint) f.glint = clamp((t - k.t) / k.glint, 0.001, 0.999);
      if (k.slam) slam = lerp(slam, *k.slam, body);
      if (k.push) push = lerp(push, *k.push, clamp(body));
      for (int i = 0; i < 2; i++) {
        const bool other = i ? (k.gripR || k.handR) : (k.gripL || k.handL);
        if (auto& g = i ? k.pressR : k.pressL) { press[i].p = press[i].on > 0.01 ? mix(press[i].p, *g, clamp(body, 0, 1.03)) : *g; press[i].on = lerp(press[i].on, 1, clamp(body)); }
        else if (other || !k.pose.empty()) press[i].on = lerp(press[i].on, 0, clamp(body));
      }
      if (!k.talk.empty()) talk = k.talk == "off" ? "" : k.talk;
      if (k.at) {
        double u = k.dur > 0 ? (k.walk ? clamp((t - k.t) / k.dur) : clamp(body)) : 1;
        vec3 from = at; at = at + (*k.at - at) * u;
        if (k.walk && k.dur > 0) {
          double after = t - k.t - k.dur;
          walk = {after < 0.3, from, *k.at, length(*k.at - from) * u, 1 - smoothstep(0, 0.3, after), k.t < 0.05};
          if (!walk.open) walk.k *= smoothstep(0, 0.25, t - k.t);
        }
      }
    }
    f.hairUp = 9 * smoothstep(26, 37, -std::min(f.face.browL.y - f.browL, f.face.browR.y - f.browR))
             + 11 * smoothstep(37, 46, -std::min(f.face.browL.y - f.browL, f.face.browR.y - f.browR));
    f.squeeze = clamp(squeeze.v); f.wind = wind.v; finish(f, t, yaw, pitch, tilt, lean, shake, hand); f.s.hy -= pop.v * 6.2;
    f.gaze = f.gaze + (darting ? dart - f.gaze : vec2{}) * dartWeight(t) + restless(t);
    f.sweatSize = sweat.on > 0 ? sweat.v : 1;
    if (sweatFrom >= 0) { double a = std::fmod(t - sweatFrom, 3.2); f.sweat = 0.3 * clamp(a / 0.26) + std::max(0.0, a - 0.26) * 0.66; }
    if (!talk.empty()) { double b = std::floor(t * 8.5) / 8.5; f.face.mouth = mixMouth(mouthOf(talkMouth(talk, b - 0.01)), mouthOf(talkMouth(talk, b + 0.01)), clamp((t - b) / 0.05)); }
    for (double b : blinks) f.blink = std::max(f.blink, blinkAt(t - b));
    double b = std::fmod(t + seed, 3.1);
    if (!placedBlinks() && talk.empty() && f.face.eyeL.b.ring < 2 && f.face.eyeR.b.ring < 2 && b < 0.134)
      f.blink = b < 0.034 ? 0.55 : b < 0.1 ? 1 : 0.5;
    f.shades = shades; f.inHand = clamp(inHand);
    if (const double fear = smoothstep(8, 16, f.face.skin.jaw); fear > 0) {
      auto jump = [&](double rate, double k) { double q = std::floor(t * rate); return std::sin(q * k + 1.7) * std::sin(q * 5.3 + k); };
      f.gaze = f.gaze + vec2{0.42 * jump(11, 12.9), 0.30 * jump(11, 7.7)} * fear;
      const double open = 1 + fear * (0.055 * std::sin(t * 40) + 0.05 * std::sin(t * 13)), wide = 1 + fear * 0.045 * std::sin(t * 27 + 1);
      for (int i = 0; i < LIP; i++) { f.face.mouth.l.bot[i][1] *= open; f.face.mouth.l.top[i][0] *= wide; f.face.mouth.l.bot[i][0] *= wide; }
      f.face.skin.jaw *= 1 + 1.6 * (open - 1);
      for (int i = 0; i < 2; i++) {
        Eye& e = i ? f.face.eyeR : f.face.eyeL; e.b.ring *= 1 + fear * 0.035 * std::sin(t * 33 + i * 2); e.b.rx *= 1 + fear * 0.12 * std::sin(t * 46 + i); e.b.ry *= 1 + fear * 0.12 * std::sin(t * 46 + i);
        Brow& br = i ? f.face.browR : f.face.browL; br.y += fear * 1.8 * std::sin(t * 37 + i * 1.6); br.rot += fear * 3 * std::sin(t * 29 + i);
      }
    }
    f.slam = std::max(0.0, slam); f.strut = P.strut; walk.strut = P.strut;
    Frame r{f, at, {grip[0], grip[1]}, walk};
    for (int i = 0; i < 2; i++) r.press[i] = press[i];
    r.push = push; r.seat = seatedness(t);
    return r;
  }
  double seatedness(double t) const { double q = poseOf(rest).seat; for (const Key& k : keys) if (!k.pose.empty() && t >= k.t) q = lerp(q, poseOf(k.pose).seat, k.dur > 0 ? clamp((t - k.t) / k.dur) : 1); return q; }
  bool placedBlinks() const { return !blinks.empty() || std::any_of(keys.begin(), keys.end(), [](const Key& k) { return k.blink; }); }
  double dartWeight(double t) const { double w = 0; for (const Key& k : keys) if (k.dart) w = std::max(w, dartAt(t - k.t)); return w; }
  vec2 restless(double t) const { double q = (t + seed) / 0.8, n = std::floor(q), k = smoothstep(0, 0.06, q - n); auto spot = [&](double i) { return vec2{std::sin(i * 12.9 + seed) * 0.09, std::sin(i * 7.7 + 2) * 0.05}; }; return spot(n - 1) + (spot(n) - spot(n - 1)) * k; }
  static void flags(Fig& f, const Pose& p) {
    auto has = [](const std::string& s, char c) { return s.find(c) != std::string::npos; };
    f.nearL = has(p.near, 'L'); f.nearR = has(p.near, 'R'); f.farL = has(p.far, 'L'); f.farR = has(p.far, 'R');
    f.farLegL = has(p.farLeg, 'L'); f.farLegR = has(p.farLeg, 'R'); f.belt = p.seat;
    f.beltDir = p.lean > 2 ? -1 : p.lean < -2 ? 1 : f.beltDir;
  }
  void finish(Fig& f, double t, const Hold& yaw, const Hold& pitch, const Hold& tilt, const Hold& lean, const Hold& shake, const HandHold hand[2]) const {
    vec2 n0 = neckOf(*who, f.s); double y = yaw.over(f.s.yaw);
    f.s.bodyYaw = clamp(f.s.bodyYaw + (y - f.s.yaw) * 0.55, -1.2, 1.2);
    f.s.yaw = y; f.s.pitch = pitch.over(f.s.pitch); f.s.tilt = tilt.over(f.s.tilt); f.s.lean = lean.over(f.s.lean);
    double p = seed;
    f.s.tilt += std::sin(t * 2.3 + p) * 1.1 + std::sin(t * 5.9 + p * 2) * 0.35;
    f.s.hy += std::sin(t * 3.4 + p) * 1.8;
    f.s.lean += std::sin(t * 1.7 + p) * 0.4;
    if (shake.v > 0) { double s = shake.v; f.s.hx += std::sin(t * 57) * s; f.s.hy += std::sin(t * 71 + 1) * s * 0.6; f.s.tilt += std::sin(t * 63) * s * 0.4; f.tremor = shake.v; }
    if (f.squeeze > 0) { f.s.hipY -= 7.2 * f.squeeze; f.s.hy += 5.5 * f.squeeze; }
    vec2 d = neckOf(*who, f.s) - n0;
    for (auto* a : {f.s.armL, f.s.armR}) for (int i = 0; i < LIMB; i++) { double k = 1 - smoothstep(0, 1, i / double(LIMB - 1)); a[i][0] += d.x * k; a[i][1] += d.y * k; }
    if (!f.belt) { moveHand(f.s, true, {std::sin(t * 2.9 + p) * 2.4, std::sin(t * 2.9 + p) * 1.4}); moveHand(f.s, false, {std::sin(t * 2.6 + p + 1) * 2.4, std::sin(t * 2.6 + p + 1) * 1.4}); }
    for (int i = 0; i < 2; i++) if (hand[i].on > 0) moveHand(f.s, !i, (neckOf(*who, f.s) + hand[i].v - handOf(f.s, !i)) * hand[i].on);
  }
  Frame at(double t) const {
    Frame now = play(t);
    if (who->hair.locks.empty()) return now;
    Spine s = play(t - 0.07).f.s;
    now.f.hairLag = clamp((s.yaw - now.f.s.yaw) * 70 + (s.tilt - now.f.s.tilt) * -1.4, -30, 30);
    return now;
  }
};

inline double boldFor(double px) { return 1 + 0.26 * smoothstep(1.35, 0.6, px); }
inline double closeFor(double px) { return smoothstep(0.55, 1.0, px); }
inline Light lightFrom(const FaceLight& F, double ang, SkinTone tone) {
  Light L;
  L.ang = ang; L.amt = F.amt; L.body = F.body;
  // Blend world key tint gently into the character's skin tone so mixed tones stay natural in any lighting
  L.skin = mixHex(skinColor(tone), Rgba(F.key), 0.16);
  L.shade = skinShade(tone, Rgba(F.shade));
  L.bodyCol = Rgba(F.bodyCol);
  return L;
}

struct Box {
  double x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9;
  void add(double x, double y, double r) { x0 = std::min(x0, x - r); x1 = std::max(x1, x + r); y0 = std::min(y0, y - r); y1 = std::max(y1, y + r); }
  double w() const { return x1 - x0; }
  double h() const { return y1 - y0; }
};
inline void cover(Box& b, const Cast& who, const Fig& f) {
  vec2 n = neckOf(who, f.s);
  b.add(n.x, n.y - 100, 144); b.add(n.x, n.y - 145, 128);  // generous headroom for buns/swept locks
  b.add(n.x, n.y + who.body.h / 2, who.body.wb + 28); b.add(n.x * 0.4, n.y + who.body.h, 64);
  for (auto* l : {f.s.armL, f.s.armR, f.s.legL, f.s.legR}) for (int i = 0; i < LIMB; i++) b.add(l[i][0], l[i][1], 26);
}
inline Tex softBlob() {
  static Tex t = tex(64, 64, [](Canvas& c) {
    c.fillStyle("#fff"); c.fillRect(0, 0, 64, 64);
    auto g = c.createRadialGradient(32, 32, 2, 32, 32, 32);
    g.addColorStop(0, "rgba(30,22,20,.9)").addColorStop(0.55, "rgba(30,22,20,.6)").addColorStop(1, "rgba(30,22,20,0)");
    c.fillStyle(Paint(g)); c.fillRect(0, 0, 64, 64);
  });
  return t;
}

}  // namespace detail

// ------------------------------------------------------------------ ph::Actor (full 3D animated Pinoy character)
struct Actor {
  N node;
  detail::BuiltCast built;
  ActorOpt o;
  detail::Acting act;
  double s = UNIT, ceiling = -1e9, roof = 1e9;
  struct Lift { double x0, x1, k, whole = 0; };
  std::vector<Lift> lifts;
  struct Ring { bool on = false; vec3 c; quat q; double r = 0; } ring;
  N wheelNode;
  double held[2] = {60, 135};
  static constexpr int STRIPS = 18;
  detail::Box box;
  double res = 0;
  long last = -1;
  Tex map, nearMap;
  N pivot, card, nearCard, shadow, blob;
  mat4 flat;
  std::vector<N> strips;
  Mat mat, nearMat;
  bool ready = false;
  struct { bool on = false; double stand, seat, t0, t1; } fit;
  Stunt stunt;
  double thighs = 0;
  N lap[2];
  bool hatOn = false;
  double pull = 0, inSeat = 0;

  static Geo strip(double u0, double u1) {
    auto g = geometry();
    u0 = std::max(0.0, u0 - 0.002); u1 = std::min(1.0, u1 + 0.002);
    for (int i = 0; i < 4; i++) { double u = i == 1 || i == 2 ? u1 : u0, v = i > 1; g->vert({u - 0.5, v - 0.5, 0}, {0, 0, 1}, {u, v}); }
    g->tri(0, 1, 2); g->tri(0, 2, 3);
    return g;
  }
  static Mat cardMat() {
    auto m = uniqueMat("#ffffff", {.pattern = Pat::None, .side = Side::Double, .blend = Blend::Card});
    m->special = 1;
    return m;
  }

  Actor(const Profile& prof, ActorOpt opt = {}) : node(group()), built(detail::buildCast(prof)), o(opt) {
    act.who = &built.cast;
    act.home = o.at;
    act.seed = std::fmod(prof.who.size() * 1.7 + std::fabs(o.at.x) * 3.1 + 1.2, 2.6);
    act.rest = o.seated ? "driveFront" : "stand";
    s = UNIT * o.h * built.cast.h;
    node->name = prof.who;
    node->dynamic = true;
    node->pos = o.at;
    pivot = group();
    mat = cardMat();
    card = mesh(planeGeo(1, 1), mat);
    card->order = 4; card->cast = o.cast; card->dynamic = true;
    pivot->add(card);
    if (o.armsFront > 0) {
      nearMat = cardMat(); nearCard = group(); pivot->add(nearCard);
      for (int i = 0; i < STRIPS; i++) {
        auto n = mesh(strip(i / double(STRIPS), (i + 1) / double(STRIPS)), nearMat);
        n->order = 5; n->cast = false; strips.push_back(n); nearCard->add(n);
      }
    }
    node->add(pivot);
  }

  Actor(const std::string& who, ActorOpt opt = {}) : Actor(profile(who), opt) {}

  Actor& key(Key k) {
    auto& l = act.keys;
    l.insert(std::upper_bound(l.begin(), l.end(), k, [](const Key& a, const Key& b) { return a.t < b.t; }), std::move(k));
    return *this;
  }
  Actor& blink(std::vector<double> at) { act.blinks.insert(act.blinks.end(), at.begin(), at.end()); return *this; }
  Actor& putOnShades(double t, double dur = 0.75) {
    key({.t = t, .dur = dur * 0.45, .shadesInHand = 1});
    key({.t = t + dur * 0.35, .dur = dur * 0.65, .shades = 1, .glint = 0.42});
    key({.t = t + dur + 0.04, .dur = 0.35, .shadesInHand = 0});
    return *this;
  }
  Actor& sitDown(double t, vec3 seat, double dur = 0.7) {
    key({.t = t, .dur = dur, .pose = "drive", .at = seat});
    return *this;
  }
  Actor& press(double t, vec3 point, double hold = 0.14, double travel = 0.28, bool left = false) {
    Key arrive{.t = t - travel, .dur = travel};
    if (left) arrive.pressL = point; else arrive.pressR = point;
    arrive.push = 0;
    key(arrive);
    key({.t = t, .dur = 0.05, .push = 1});
    key({.t = t + hold, .dur = 0.08, .push = 0});
    return *this;
  }
  void live(World& w) { w.lateTick([this](double t, World& q) { update(t, q); }); }
  vec3 placeAt(double t) const { return act.play(t).at; }
  double headAbove() const { return -headOf(neutral()) * s; }

  Fig neutral() const {
    Fig f; std::string name = act.rest;
    for (auto& k : act.keys) if (!k.pose.empty()) { name = k.pose; break; }
    if (fit.on) name = "drive";
    f.s = spineOf(*act.who, poseOf(name));
    return f;
  }
  double headOf(const Fig& f) const { return neckOf(*act.who, f.s).y + (-95 + f.s.hy) * std::cos(rad(f.s.lean * 0.6)); }

  void prepare() {
    ready = true;
    { Fig f = neutral(); ceiling = headOf(f) - 149; }
    detail::cover(box, *act.who, act.play(-1e3).f);
    for (auto& k : act.keys) {
      for (double d : {0.0, k.dur, k.dur + 0.08}) detail::cover(box, *act.who, act.play(k.t + d).f);
      if (k.gripL || k.gripR || act.wheel[0]) { box.add(-190, -160, 60); box.add(190, -160, 60); }
    }
    if (std::any_of(act.keys.begin(), act.keys.end(), [](const Key& k) { return k.walk != 0; })) {
      box.add(-110, -20, 40); box.add(110, 10, 40); box.add(0, -act.who->legs - act.who->body.h - 190, 50);
    }
    placeCard();
    if (!o.seated && o.groundShadow) groundShadow();
  }
  void placeCard() { flat = mat4::translate({(box.x0 + box.x1) / 2 * s, -(box.y0 + box.y1) / 2 * s, 0}) * mat4::scale({box.w() * s, box.h() * s, 1}); card->local = flat; }
  void reachFor(vec2 p, double r) {
    p = {clamp(p.x, -520, 520), clamp(p.y, box.y0 - 300, box.y1 + 200)};
    if (p.x - r >= box.x0 && p.x + r <= box.x1 && p.y - r >= box.y0 && p.y + r <= box.y1) return;
    box.add(p.x, p.y, r + 30); res = 0; placeCard(); if (shadow) shadowShape();
  }
  void groundShadow() {
    auto m = uniqueMat("#000000", {.pattern = Pat::None, .side = Side::Double, .opacity = 0.8, .blend = Blend::Multiply, .depthWrite = false, .offset = -2});
    m->col = {0.03, 0.02, 0.018}; m->special = 2;
    auto g = planeGeo(1, 1); g->translate(0, 0.5, 0);
    shadow = mesh(g, m); shadowShape(); shadow->order = 2; shadow->cast = false; node->add(shadow);
    auto b = uniqueMat("#ffffff", {.pattern = Pat::None, .side = Side::Double, .map = detail::softBlob(), .blend = Blend::Multiply, .depthWrite = false, .unlit = true, .fog = false, .offset = -3});
    blob = mesh(planeGeo(0.42 * o.h, 0.17 * o.h), b); blob->order = 3; blob->cast = false; node->add(blob);
  }
  void shadowShape() {
    double top = act.who->legs + act.who->body.h + 200;
    double k[4] = {-box.x0 / box.w(), box.w() / 360, (top + box.y1) / 360, box.y1 / (top + box.y1)};
    std::copy(k, k + 4, shadow->mat->glowAt);
  }
  void layShadow(World& w, double heading, double parentYaw, double up = 0, double spin = 0) {
    vec3 sun = w.sunDir; double el = std::max(0.2, sun.y), len = clamp(std::hypot(sun.x, sun.z) / el, 0.5, 2.6), az = std::atan2(-sun.x, -sun.z);
    double top = act.who->legs + act.who->body.h + 200, H = (top + box.y1) * s;
    quat back = quat::axis({0, 1, 0}, -parentYaw);
    vec3 X = back * vec3{std::cos(heading), 0, -std::sin(heading)} * (box.w() * s);
    vec3 Y = back * vec3{std::sin(az), 0, std::cos(az)} * (H * len);
    vec3 O = Y * (-box.y1 / (top + box.y1)) + vec3{0, 0.008 - up, 0};
    if (up != 0 || spin != 0) { const double k = 0.5 + 0.5 * std::fabs(std::cos(rad(spin))); O = O + Y * (std::max(0.0, up) / H + (1 - k) * 0.15); Y = Y * k; }
    mat4 m; double v[16] = {X.x, X.y, X.z, 0, Y.x, Y.y, Y.z, 0, 0, 1, 0, 0, O.x, O.y, O.z, 1}; std::copy(v, v + 16, m.m);
    shadow->local = m;
    blob->pos = {0, 0.012 - up, 0};
    blob->scl = vec3{1, 1, 1} * (up > 0.02 ? lerp(1.5, 0.7, clamp(up / 1.2)) : 1);
    blob->rot = quat::axis({0, 1, 0}, heading - parentYaw) * quat::axis({1, 0, 0}, -PI / 2);
    shadow->visible = w.look.sun.k > 0.4 && inSeat < 0.5;
    blob->visible = shadow->visible;
  }
  void liftArms(const mat4& world, vec3 eye) {
    double base = clamp(1 - o.armsFront / std::max(0.05, length(world.position() - eye)), 0.1, 1);
    double rest = lifts.empty() ? base : clamp(1 - (0.03 + pull) / std::max(0.05, length(world.position() - eye)), 0.1, 1);
    for (int i = 0; i < STRIPS; i++) {
      double x = lerp(box.x0, box.x1, (i + 0.5) / STRIPS), k = rest;
      for (auto& l : lifts) {
        double u = std::fabs(l.x1 - l.x0) < 1 ? 1 : (x - l.x0) / (l.x1 - l.x0);
        if (u > 0) k = std::min(k, lerp(rest, l.k, clamp(u / 0.55)));
        if (l.whole > 0 && std::fabs(x - l.x1) < l.whole + box.w() / STRIPS) k = std::min(k, l.k);
      }
      strips[i]->local = inverse(world) * mat4::translate(eye) * mat4::scale({k, k, k}) * mat4::translate(-eye) * world * flat;
    }
    nearCard->visible = card->visible;
  }
  void canvasFor(double pxPerUnit) {
    double want = clamp(pxPerUnit * 1.12, 0.25, o.density);
    if (res >= want * 0.93 && res <= want * 2.2) return;
    res = want * 1.06;
    auto fresh = [&] { return std::make_shared<Texture>((int)std::ceil(box.w() * res), (int)std::ceil(box.h() * res)); };
    map = fresh(); mat->s.map = map;
    if (nearCard) { nearMap = fresh(); nearMat->s.map = nearMap; }
    last = -1;
  }
  void draw(Tex& t, const Fig& f, const Light& L, Layer layer) {
    Canvas& c = t->c;
    c.setTransform(1, 0, 0, 1, 0, 0); c.clear(); c.save();
    c.setTransform(res, 0, 0, res, -box.x0 * res, -box.y0 * res);
    drawFigure(c, *act.who, f, L, layer, o.shoulders);
    c.restore(); t->dirty = true;
  }
  double inFront(const mat4& parent, vec3 eye, vec3 p, vec3 X, vec3 Z, vec2 hand, double ball, double far, double len) const {
    double k = (1 - 0.06 / len) / far; if (!ring.on) return k; const double D = dot(p - eye, Z);
    for (int i = 0; i < 72; i++) {
      double a = i * PI / 36; vec3 g = parent.point(ring.c + ring.q * vec3{std::cos(a) * ring.r, std::sin(a) * ring.r, 0}), ray = g - eye;
      double f = D / dot(ray, Z); if (!(f > 0)) continue;
      vec3 h = eye + ray * f - p; vec2 q{dot(h, X) / s, -h.y / s};
      if (length(q - hand) < ball + 0.05 / s) k = std::min(k, (1 - 0.05 / length(ray)) / f);
    }
    return k;
  }
  Round roundBall(const Camera& cam, vec3 p, vec3 X, vec2 at0, double on) const {
    const vec3 F = cam.forward(), R = cam.rot * vec3{1, 0, 0}, U = cam.rot * vec3{0, 1, 0};
    auto seen = [&](vec2 q) { vec3 v = p + X * (q.x * s) - vec3{0, q.y * s, 0} - cam.pos; double z = dot(v, F); return vec2{dot(v, R) / z, -dot(v, U) / z}; };
    const vec2 o0 = seen(at0), x = seen(at0 + vec2{1, 0}) - o0, y = seen(at0 + vec2{0, 1}) - o0;
    const double det = x.x * y.y - y.x * x.y; if (det < 1e-9) return {};
    const double k = std::sqrt(det) / det;
    return {lerp(1, y.y * k, on), lerp(0, -x.y * k, on), lerp(0, -y.x * k, on), lerp(1, x.x * k, on)};
  }
  void step(detail::Acting::Frame& now, const mat4& parent, vec3 eye, vec3 p, vec3 X, vec3 Z) {
    const auto& q = now.walk; const double L = length(q.b - q.a); if (L < 0.05) return;
    const vec3 F = normalize(q.b - q.a), Fw = normalize(parent.dir(F)), side = normalize(cross(vec3{0, 1, 0}, F));
    const double leg = act.who->legs * s, reach = leg * 1.72, down = 0.56;
    Stride w; w.ahead = {dot(Fw, X), dot(Fw, Z)};
    { double n = length(w.ahead); if (n > 1e-6) w.ahead = w.ahead * (1 / n); }
    w.phase = q.s / reach; w.power = q.k; w.strut = q.strut;
    const double apart = 0.045 + 0.035 * q.strut; double nearest = 1;
    for (int i = 0; i < 2; i++) {
      double u = w.phase + i * 0.5, n = std::floor(u), f = u - n;
      auto spot = [&](double m) { double d = (m - i * 0.5 + down / 2) * reach; return clamp(d, q.open ? -reach : 0.0, L); };
      double a = spot(n), b = spot(n + 1), fly = clamp((f - down) / (1 - down)), go = (b - a) / reach, d = lerp(a, b, ease(fly, "inOut"));
      Foot& fo = w.foot[i];
      fo.air = std::sin(PI * std::pow(fly, 0.85)) * clamp(go * 2);
      fo.heel = 15 * smoothstep(down * 0.72, down, f) * (1 - smoothstep(0, 0.6, fly)) * clamp(go * 2);
      fo.toe = fo.heel / 15 * 0.9 - 0.8 * smoothstep(0.55, 1, fly) * clamp(go * 2);
      if (f < 0.08 && n > 0) fo.toe -= 0.8 * (1 - f / 0.08);
      vec3 g = parent.point(q.a + F * d + side * ((i ? 1 : -1) * apart * o.h) + vec3{0, fo.air * 0.085 * leg / 0.63, 0}), ray = g - eye;
      double far = dot(p - eye, Z) / dot(ray, Z); vec3 h = eye + ray * far - p;
      fo.at = {dot(h, X) / s, -h.y / s}; nearest = std::max(nearest, far); reachFor(fo.at, 34);
    }
    Spine still = now.f.s; walkPose(*act.who, now.f.s, w);
    if (q.k < 1) now.f.s = mixNumbers(still, now.f.s, q.k);
    if (std::fabs(w.ahead.x) > 0.4 && q.k > 0.5) { (w.ahead.x > 0 ? now.f.farR : now.f.farL) = true; (w.ahead.x > 0 ? now.f.farLegR : now.f.farLegL) = true; }
    const mat4 world = mat4::compose(p, quat::axis({0, 1, 0}, std::atan2(Z.x, Z.z)), {1, 1, 1});
    double k = 1 / nearest - 0.01 / std::max(0.5, length(p - eye));
    card->local = inverse(world) * mat4::translate(eye) * mat4::scale({k, k, k}) * mat4::translate(-eye) * world * flat;
  }
  void addLap() {
    if (lap[0]) return;
    const double k = 1 / UNIT, h = thighs;
    const Pts side{{-0.02 * k, 0.03 * k}, {0.20 * k, (0.032 - h) * k}, {0.40 * k, (0.036 - h * 1.1) * k}, {0.52 * k, (0.085 - h) * k}, {0.62 * k, (0.19 - h * 0.5) * k}, {0.71 * k, 0.335 * k, 1}, {0.80 * k, 0.285 * k}};
    for (int i = 0; i < 2; i++) {
      const double x0 = -40, x1 = 320, y0 = -20 - std::ceil(thighs * 1.2 / UNIT), y1 = 150, d = 3;
      auto t = tex((int)((x1 - x0) * d), (int)((y1 - y0) * d), [&](Canvas& c) { c.scale(d, d); c.translate(-x0, -y0); drawLap(c, side, i == 0); });
      Mat m = cardMat(); m->s.map = t;
      lap[i] = mesh(planeGeo((x1 - x0) * UNIT, (y1 - y0) * UNIT), m, {(x0 + x1) / 2 * UNIT, -(y0 + y1) / 2 * UNIT, i ? -0.10 : 0.09});
      lap[i]->order = 3; lap[i]->cast = false; node->add(lap[i]);
    }
  }
  static void stiffen(double a[LIMB][2], double k) {
    const double x0 = a[0][0] + (a[0][0] < a[LIMB - 1][0] ? 3 : -3), y0 = a[0][1] + 26, x1 = a[LIMB - 1][0], y1 = a[LIMB - 1][1];
    for (int i = 0; i < LIMB; i++) { double u = i / double(LIMB - 1), bow = std::sin(PI * u) * 5; a[i][0] = lerp(a[i][0], lerp(x0, x1, u), k); a[i][1] = lerp(a[i][1], lerp(y0, y1, u) + bow, k); }
  }
  void pressPoint(detail::Acting::Frame& now, int i, const mat4& parent, vec3 eye, vec3 p, vec3 X, vec3 Z) {
    const auto& q = now.press[i]; if (q.on <= 0) return;
    auto* arm = i ? now.f.s.armR : now.f.s.armL;
    const vec3 g0 = parent.point(q.p), shoulder = p + X * (arm[0][0] * s) - vec3{0, arm[0][1] * s, 0}, back = normalize(shoulder - g0), g = g0 + back * (0.05 * (1 - now.push)), ray = g - eye;
    const double z = dot(ray, Z); if (std::fabs(z) < 1e-4) return;
    const double far = dot(p - eye, Z) / z; if (far <= 0) return;
    const vec3 h = eye + ray * far - p;
    const vec2 tip{dot(h, X) / s, -h.y / s}, S{arm[0][0], arm[0][1]}, d0 = S + vec2{0, 40} - tip, d = d0 * (1 / std::max(1.0, length(d0)));
    double& grow = i ? now.f.s.growR : now.f.s.growL; grow = lerp(grow, clamp(1.35 * far, 1.0, 2.6), q.on);
    const double ball = 12.4 * grow;
    const vec2 hand = tip + d * (ball * 1.95), was = detail::Acting::handOf(now.f.s, !i), to = was + (hand - was) * q.on;
    reachArm(arm, to, i ? 1 : -1, q.on);
    (i ? now.f.fingerR : now.f.fingerL) = (tip - hand) * smoothstep(0.3, 0.8, q.on);
    (i ? now.f.holdR : now.f.holdL) = true;
    lifts.push_back({arm[0][0], tip.x, clamp((1 - 0.05 / std::max(0.2, length(ray))) / far, 0.2, 1.0)});
    reachFor(to, ball + 8); reachFor(tip, 20);
  }

  void update(double t, World& w) {
    if (wheelNode) for (int i = 0; i < 2; i++) act.wheel[i] = ring.c + wheelNode->rot * vec3{std::cos(rad(held[i])) * ring.r, std::sin(rad(held[i])) * ring.r, 0};
    if (!ready) prepare();
    if (fit.on) { s = lerp(fit.stand, fit.seat, smoothstep(fit.t0, fit.t1, t)); placeCard(); }
    auto now = act.at(t);
    inSeat = o.seated ? 1 : now.seat;
    if (o.seated || inSeat > 0.6) now.f.ceiling = std::max(ceiling, -roof / s);
    const bool lapOn = lap[0] && (o.seated || inSeat > 0.985);
    now.f.lap = lapOn;
    if (!o.seated && lap[0]) { lap[0]->visible = lap[1]->visible = lapOn; now.f.belt = false; }
    if (!ring.on) now.f.belt = false;  // only draw car seatbelt when seated inside a vehicle via seatDriver()
    if (o.seated && now.f.slam > 0) now.at.x -= 0.05 * now.f.slam;
    card->local = flat;
    vec3 was = node->pos; node->pos = now.at;
    const Camera& cam = w.cam; mat4 world = node->world;
    vec3 shift = world.dir(now.at - was);
    { vec3 p = world.position() + shift; world.m[12] = p.x; world.m[13] = p.y; world.m[14] = p.z; }
    vec3 p = world.position(), to = cam.pos - p, ax = world.dir({1, 0, 0});
    double parentYaw = std::atan2(-ax.z, ax.x), rest = o.base + parentYaw, d = std::remainder(std::atan2(to.x, to.z) - rest, 2 * PI), off = clamp(d * (1 - o.turn), -0.2, 0.2), heading = rest + d - off;
    pivot->rot = quat::axis({0, 1, 0}, heading - parentYaw);
    double midY = o.seated ? -box.y0 * s * 0.6 : lerp(1.35 * o.h, 0.45, inSeat), up = std::atan2(cam.pos.y - (p.y + midY), std::hypot(to.x, to.z));
    now.f.wall = {clamp(std::tan(off) * 30, -9, 9), clamp(std::tan(up) * 14, -8, 8)};
    double dist = dot(p + vec3{0, midY, 0} - cam.pos, cam.forward());
    card->visible = dist > 0.15; if (nearCard) nearCard->visible = card->visible; if (!card->visible) return;
    mat4 parent = world * inverse(node->matrix());
    vec3 X{std::cos(heading), 0, -std::sin(heading)}, Z{std::sin(heading), 0, std::cos(heading)};
    if (now.walk.on) step(now, parent, cam.pos, p, X, Z);
    if (ring.on && (now.f.shades > 0 || now.f.slam > 0) && std::fabs(dot(normalize(cam.pos - p), normalize(parent.dir(ring.q * vec3{1, 0, 0})))) < 0.45) {
      now.f.nearL = now.f.nearR = true; now.f.farL = now.f.farR = false; now.f.buckleBack = true;
    }
    lifts.clear();
    for (int i = 0; i < 2; i++) if (now.grip[i].on > 0) {
      vec3 g = parent.point(now.grip[i].p), ray = g - cam.pos; double q = dot(ray, Z); if (std::fabs(q) < 1e-4) continue;
      double far = dot(p - cam.pos, Z) / q; vec3 h = cam.pos + ray * far - p;
      const bool isFar = i ? now.f.farR : now.f.farL; (i ? now.f.holdR : now.f.holdL) = true;
      const auto* arm = i ? now.f.s.armR : now.f.s.armL;
      const double across = ring.on ? 1 - smoothstep(0.35, 0.65, std::fabs(dot(normalize(ray), normalize(parent.dir(ring.q * vec3{0, 0, 1}))))) : 0;
      if (far > 0) (i ? now.f.s.growR : now.f.s.growL) = clamp(lerp(i ? now.f.s.growR : now.f.s.growL, lerp(1.5, isFar ? 1.62 : 2.65, across) * far, now.grip[i].on), 1.0, 3.35);
      const double ball = 13 * (i ? now.f.s.growR : now.f.s.growL);
      vec2 want{dot(h, X) / s, -h.y / s};
      { vec2 in = vec2{arm[0][0], arm[0][1]} - want; want = want + in * (across * ball / std::max(1.0, length(in))); }
      if (far > 0) lifts.push_back({arm[isFar ? LIMB * 6 / 10 : 0][0], want.x, clamp(inFront(parent, cam.pos, p, X, Z, want, ball, far, length(ray)), 0.2, 1.0), now.f.shades > 0 || now.f.slam > 0 || now.f.inHand > 0 ? ball : 0});
      (i ? now.f.ballR : now.f.ballL) = roundBall(cam, p, X, want, now.grip[i].on);
      if (now.f.tremor > 0) want = want + vec2{std::sin(t * 61 + i * 2), std::sin(t * 77 + i)} * (now.f.tremor * 2.1);
      want.y += now.f.squeeze * 1.5; reachFor(want, 1.25 * ball + 4);
      moveHand(now.f.s, !i, (want - detail::Acting::handOf(now.f.s, !i)) * now.grip[i].on);
    }
    for (int i = 0; i < 2; i++) {
      pressPoint(now, i, parent, cam.pos, p, X, Z);
      if (now.f.slam > 0 && now.press[i].on < 0.5) stiffen(i ? now.f.s.armR : now.f.s.armL, 0.85 * clamp(now.f.slam));
    }
    pull = o.seated && !now.f.buckleBack ? std::max(thighs > 0 ? 0.15 : 0.0, 0.24 * clamp(now.f.slam)) : 0;
    if (pull > 0) {
      const mat4 at0 = world * pivot->matrix();
      const double k = clamp(1 - pull / std::max(0.6, length(p - cam.pos)), 0.5, 1.0);
      card->local = inverse(at0) * mat4::translate(cam.pos) * mat4::scale({k, k, k}) * mat4::translate(-cam.pos) * at0 * flat;
    }
    { double px = s * 960 / std::tan(rad(cam.fov) / 2) / std::max(0.3, dist); now.f.bold = detail::boldFor(px); now.f.close = detail::closeFor(px); }
    carryShades(*act.who, now.f);
    if (now.f.inHand > 0) {
      reachFor(shadesAt(*act.who, now.f).p, 150);
      reachFor(detail::Acting::handOf(now.f.s, false), 40);
      lifts.push_back({now.f.s.armR[0][0], detail::Acting::handOf(now.f.s, false).x, lerp(1, clamp(1 - 0.42 / std::max(0.6, dist), 0.3, 1.0), smoothstep(0, 0.12, now.f.inHand)), 60.0});
    }
    canvasFor(s * 960 / std::tan(rad(cam.fov) / 2) / std::max(0.3, dist));
    long stepIdx = (long)std::floor(t * o.fps + 1e-6);
    if (o.fps >= 30 || now.walk.on || stepIdx != last) {
      last = stepIdx;
      double ang = std::atan2(w.sunDir.y * 0.8, -(w.sunDir.x * std::cos(heading) - w.sunDir.z * std::sin(heading))) * 180 / PI;
      Light L = detail::lightFrom(w.look.face, ang, built.skin);
      draw(map, now.f, L, nearCard ? Layer::Body : Layer::All);
      if (nearCard) draw(nearMap, now.f, L, Layer::Near);
    }
    color cast = w.look.interior || !o.receive ? color{1, 1, 1} : mix(hex(w.look.face.cast), color{1, 1, 1}, 0.4);
    mat->castCol = cast;
    for (auto& l : lap) if (l) l->mat->castCol = cast;
    if (nearCard) { nearMat->castCol = cast; liftArms(world * pivot->matrix(), cam.pos); }
    if (shadow) layShadow(w, heading, parentYaw);
  }
};

// ------------------------------------------------------------------ Ergonomic helpers
inline std::shared_ptr<Actor> actor(World& w, const Profile& prof, ActorOpt o = {}) {
  auto a = w.keep(std::make_shared<Actor>(prof, o));
  w.add(a->node);
  return a;
}

inline std::shared_ptr<Actor> walker(World& w, const Profile& prof, vec3 a, vec3 b, double speed = 1.2, WalkOpt o = {}) {
  auto p = w.keep(std::make_shared<Actor>(prof, ActorOpt{.at = a, .turn = 1, .h = o.h}));
  w.add(p->node);
  const double T = length(b - a) / std::max(0.05, speed);
  p->key({.t = -1, .dur = 0, .face = o.face, .pose = o.pose})
   .key({.t = o.start > 0 || !o.underway ? std::max(o.start, 0.06) : o.start, .dur = T, .at = b, .walk = 1})
   .live(w);
  return p;
}

inline void seatDriver(Actor& a, const Car& c) {
  double k = (c.driverHead.y - c.hip.y) / a.headAbove();
  if (k > 0.3 && k < 3) { a.s *= k; a.o.h *= k; }
  a.act.home = a.node->pos = c.hip;
  a.roof = c.height - 0.085 - c.hip.y;
  auto rim = [&](double deg) { return c.steeringAt + c.steeringRest * vec3{std::cos(rad(deg)) * c.steeringR, std::sin(rad(deg)) * c.steeringR, 0}; };
  a.ring = {true, c.steeringAt, c.steeringRest, c.steeringR};
  a.thighs = c.height > 1.6 ? 0.075 : 0;
  a.addLap();
  a.act.wheel[0] = rim(a.held[0]);
  a.act.wheel[1] = rim(a.held[1]);
  a.wheelNode = c.steering;
}

}  // namespace ph
