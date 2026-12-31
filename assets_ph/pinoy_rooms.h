// Reusable Pinoy Home Interior 3D Sets for Stickman Stories PH:
//   1. pinoySala(w)    — Classic Pinoy living/dining room (tiled floor, table + checkered cloth, monobloc chairs, wall clock, spinning stand fan)
//   2. pinoyBedroom(w) — Cozy Pinoy student bedroom (bed, study desk by window, study lamp, yellow pad, spinning fan)
#pragma once

#include <cmath>
#include <string>
#include <vector>

#include "kit.h"
#include "pinoy_props.h"

namespace ph {

using namespace rk;

// ------------------------------------------------------------------ 1. Pinoy Sala / Dining Room
// Back wall at z = -2.4 (with window); dining table at z = 0.25; floor y = 0.
inline N pinoySala(World& w) {
  N set = group();

  Mat floorTile = surf("#e3d8c4", {.pattern = Pat::Block, .w = 0.48, .h = 0.48, .rough = 0.62, .ink = 0.55});
  Mat wallPeach = surf("#f2dfc8", {.pattern = Pat::Paint, .rough = 0.88});
  Mat wallDado  = surf("#d6b48e", {.pattern = Pat::Planks, .w = 1.4, .h = 0.16, .rough = 0.72});
  Mat woodDark  = surf("#6b442a", {.pattern = Pat::Planks, .w = 1.2, .h = 0.18, .rough = 0.62});
  Mat woodWarm  = surf("#8c5834", {.pattern = Pat::Planks, .w = 1.2, .h = 0.18, .rough = 0.65});
  Mat whiteTrim = surf("#f5efe2", {.pattern = Pat::Paint, .rough = 0.8});
  Mat curtain   = surf("#c96b62", {.pattern = Pat::Paint, .rough = 0.85});

  // Floor & ceiling
  set->add(box({9.0, 0.2, 9.0}, {0, -0.1, 0.5}, floorTile));
  set->add(box({9.0, 0.2, 9.0}, {0, 3.3, 0.5}, whiteTrim));
  // Back wall with a real window cutout on the right (x = 0.65 .. 2.15, y = 1.05 .. 2.45)
  set->add(wall(-4.5, 4.5, 0, 3.25, -2.4, {{0.65, 1.05, 2.15, 2.45}}, 0.2, wallPeach));
  // Left wall
  set->add(box({0.2, 3.25, 9.0}, {-3.2, 1.625, 0.5}, wallPeach));
  // Lower wood skirting / wainscoting trim along back wall
  set->add(box({9.0, 0.85, 0.05}, {0, 0.425, -2.37}, wallDado));
  set->add(box({9.0, 0.07, 0.08}, {0, 0.86, -2.36}, woodDark));

  // Window mullions + side curtains + curtain rod
  for (double x : {0.65, 1.40, 2.15}) set->add(box({0.07, 1.48, 0.09}, {x, 1.75, -2.38}, whiteTrim));
  for (double y : {1.05, 1.75, 2.45}) set->add(box({1.58, 0.07, 0.09}, {1.40, y, -2.38}, whiteTrim));
  set->add(bar({0.42, 2.58, -2.28}, {2.38, 2.58, -2.28}, 0.024, woodDark, true));
  set->add(box({0.28, 1.68, 0.08}, {0.60, 1.72, -2.29}, curtain, {.r = 0.02}));
  set->add(box({0.28, 1.68, 0.08}, {2.20, 1.72, -2.29}, curtain, {.r = 0.02}));

  // Iconic Pinoy Wall Decor: "GOD BLESS OUR HOME" framed plaque + round wall clock!
  Tex plaque = tex(320, 180, [](Canvas& c) {
    c.fillStyle("#faf2df"); c.fillRect(0, 0, 320, 180);
    c.strokeStyle("#8f5e36"); c.lineWidth(8); c.strokeRect(10, 10, 300, 160);
    c.fillStyle("#5a3720"); c.font("Anton-Regular", 32); c.textAlign("center");
    c.fillText("GOD BLESS", 160, 78);
    c.fillText("OUR HOME", 160, 126);
  });
  set->add(box({0.98, 0.58, 0.04}, {-1.05, 2.02, -2.37}, woodDark, {.r = 0.01}));
  set->add(decal(plaque, 0.88, 0.48, {-1.05, 2.02, -2.34}));

  Tex clockTex = tex(192, 192, [](Canvas& c) {
    c.fillStyle("#f9f4e8"); c.beginPath(); c.arc(96, 96, 88, 0, 2 * PI); c.fill();
    for (int i = 0; i < 12; i++) {
      double a = i * PI / 6;
      line(c, {{96 + std::cos(a) * 68, 96 + std::sin(a) * 68}, {96 + std::cos(a) * 80, 96 + std::sin(a) * 80}}, Rgba("#33262a"), 4, false);
    }
    line(c, {{96, 96}, {96, 48}}, Rgba("#33262a"), 5, false);
    line(c, {{96, 96}, {138, 106}}, Rgba("#b8342f"), 3.5, false);
    ell(c, 96, 96, 6, 6, 0, fillInk(Rgba("#33262a")));
  });
  set->add(mesh(cylinderGeo(0.22, 0.22, 0.05, 24), woodDark, {-0.05, 2.28, -2.36}, euler(PI / 2, 0, 0)));
  set->add(decal(clockTex, 0.38, 0.38, {-0.05, 2.28, -2.33}));

  // Pinoy wooden dining table with checkered oilcloth top + mugs + plate!
  set->add(box({1.85, 0.07, 0.92}, {0, 0.76, 0.25}, woodWarm, {.r = 0.02}));
  for (double dx : {-0.82, 0.82}) for (double dz : {-0.36, 0.36}) {
    set->add(box({0.07, 0.74, 0.07}, {dx, 0.37, 0.25 + dz}, woodDark));
  }
  Tex clothTex = tex(256, 128, [](Canvas& c) {
    c.fillStyle("#f8f3e6"); c.fillRect(0, 0, 256, 128);
    c.fillStyle("rgba(204,76,66,0.45)");
    for (int x = 0; x < 256; x += 32) c.fillRect(x, 0, 16, 128);
    for (int y = 0; y < 128; y += 32) c.fillRect(0, y, 256, 16);
  });
  set->add(decal(clothTex, 1.72, 0.82, {0, 0.798, 0.25}, {.rot = {-PI / 2, 0, 0}}));
  set->add(coffeeMug({0.35, 0.80, 0.34}, "#d6523e"));
  set->add(coffeeMug({-0.42, 0.80, 0.16}, "#3b6fa0"));

  // Classic Pinoy Monobloc Chairs around the table!
  set->add(monoblocChair({-1.15, 0, 0.25}, PI / 2, "#efeae0"));
  set->add(monoblocChair({1.15, 0, 0.25}, -PI / 2, "#efeae0"));
  set->add(monoblocChair({0.35, 0, -0.58}, 0.12, "#d8e5ee"));

  // Warm overhead pendant lamp + side fill
  set->add(bar({0, 3.25, 0.25}, {0, 2.38, 0.25}, 0.014, woodDark, true));
  set->add(mesh(coneGeo(0.24, 0.18, 24, true), surf("#ffd98e", {.emit = 0.75, .side = Side::Double}), {0, 2.35, 0.25}));
  w.lamps = {
    {{0, 2.15, 0.35}, hex("#ffc274"), 1.35, 6.5},
    {{1.3, 1.75, -1.5}, hex("#9ec2ff"), 0.45, 5.5}
  };

  N root = group({bake(set)});
  // Iconic live spinning Pinoy Stand Electric Fan cleanly framed in the sala corner!
  root->add(electricFan(w, {-1.42, 0, -1.55}, 0.48, false, "#4b95cf"));
  return root;
}

// ------------------------------------------------------------------ 2. Pinoy Student Bedroom (Study Desk + Bed)
inline N pinoyBedroom(World& w) {
  N set = group();

  Mat floorWood = surf("#8f6240", {.pattern = Pat::Planks, .w = 1.6, .h = 0.16, .rough = 0.72});
  Mat wallBlue  = surf("#a9bdd4", {.pattern = Pat::Paint, .rough = 0.9});
  Mat woodWarm  = surf("#98683e", {.pattern = Pat::Planks, .w = 1.1, .h = 0.16, .rough = 0.65});
  Mat woodDark  = surf("#523624", {.pattern = Pat::Planks, .rough = 0.7});
  Mat whiteTrim = surf("#f4eee2", {.pattern = Pat::Paint, .rough = 0.85});
  Mat blanket   = surf("#426996", {.pattern = Pat::Paint, .rough = 0.88});
  Mat pillow    = surf("#f7f2e8", {.pattern = Pat::Paint, .rough = 0.86});

  // Floor, ceiling, back wall with night window
  set->add(box({7.6, 0.2, 7.6}, {0, -0.1, 0}, floorWood));
  set->add(box({7.6, 0.2, 7.6}, {0, 3.1, 0}, whiteTrim));
  set->add(wall(-3.8, 3.8, 0, 3.1, -2.1, {{0.4, 1.05, 1.85, 2.35}}, 0.2, wallBlue));
  set->add(box({0.2, 3.1, 7.6}, {-2.8, 1.55, 0}, wallBlue));
  set->add(box({7.6, 0.12, 0.05}, {0, 0.06, -2.07}, whiteTrim));
  for (double x : {0.4, 1.125, 1.85}) set->add(box({0.06, 1.38, 0.08}, {x, 1.70, -2.08}, whiteTrim));
  for (double y : {1.05, 1.70, 2.35}) set->add(box({1.52, 0.06, 0.08}, {1.125, y, -2.08}, whiteTrim));

  // Cozy single student bed on left (x = -1.65)
  set->add(box({1.12, 0.34, 2.02}, {-1.65, 0.24, -0.85}, woodDark, {.r = 0.02}));
  set->add(box({1.12, 0.92, 0.08}, {-1.65, 0.46, -1.86}, woodDark, {.r = 0.02}));  // headboard
  set->add(box({1.06, 0.22, 1.94}, {-1.65, 0.46, -0.85}, whiteTrim, {.r = 0.04}));
  set->add(box({1.08, 0.20, 1.36}, {-1.65, 0.49, -0.54}, blanket, {.r = 0.04}));
  set->add(box({0.64, 0.14, 0.38}, {-1.65, 0.62, -1.56}, pillow, {.r = 0.06}));

  // Study desk on right under window (x = 0.95, z = -1.55)
  set->add(box({1.42, 0.06, 0.68}, {0.95, 0.75, -1.55}, woodWarm, {.r = 0.015}));
  for (double dx : {-0.64, 0.64}) for (double dz : {-0.28, 0.28}) {
    set->add(box({0.06, 0.73, 0.06}, {0.95 + dx, 0.365, -1.55 + dz}, woodDark));
  }
  // Yellow pad, phone, mug, and warm desk lamp on the study desk!
  set->add(yellowPad({0.95, 0.78, -1.48}, 0.12, "Dear Claire,"));
  set->add(smartphone({1.36, 0.80, -1.42}, -0.35, -1.35, true));
  set->add(coffeeMug({0.58, 0.78, -1.38}, "#d96b43"));
  set->add(mesh(cylinderGeo(0.08, 0.09, 0.03, 18), woodDark, {0.42, 0.795, -1.72}));
  set->add(bar({0.42, 0.80, -1.72}, {0.48, 1.15, -1.66}, 0.02, woodDark, true));
  set->add(mesh(coneGeo(0.14, 0.17, 20, true), surf("#ffd785", {.emit = 0.85, .side = Side::Double}), {0.50, 1.19, -1.64}));
  // Wall calendar / study corkboard left of the bedroom window
  Tex calTex = tex(220, 280, [](Canvas& c) {
    c.fillStyle("#faf5ea"); c.fillRect(0, 0, 220, 280);
    c.fillStyle("#c94238"); c.fillRect(0, 0, 220, 64);
    c.fillStyle("#fffaf0"); c.font("Anton-Regular", 32); c.textAlign("center");
    c.fillText("OCTOBER", 110, 44);
    c.fillStyle("#33262a");
    for (int r = 0; r < 5; r++) for (int col = 0; col < 7; col++) {
      c.fillRect(18 + col * 27, 86 + r * 34, 16, 12);
    }
    ell(c, 18 + 3 * 27 + 8, 86 + 2 * 34 + 6, 14, 12, 0, strokeInk(Rgba("#d83830"), 4));
  });
  set->add(box({0.46, 0.58, 0.03}, {-0.58, 1.88, -2.07}, woodDark));
  set->add(decal(calTex, 0.42, 0.54, {-0.58, 1.88, -2.05}));

  set->add(monoblocChair({0.95, 0, -0.82}, PI - 0.18, "#efeae0"));
  set->add(backpack({-1.08, 0, -1.52}, 0.35, "#34507a"));

  // Warm study lamp pool (gentle glow so yellow pad stays legible without clipping)
  w.lamps = {{{0.55, 1.32, -1.35}, hex("#ffb964"), 0.72, 5.2}};

  N root = group({bake(set)});
  root->add(electricFan(w, {-0.48, 0, -1.58}, 0.28, false, "#529ed9"));
  return root;
}

// ------------------------------------------------------------------ 3. Parameterized Daytime Pinoy Bedroom Variant
// Lets different characters have clearly distinct bedrooms (wall color, bedsheet color, bright daytime window sky, optional fan).
inline N pinoyBedroomStyled(World& w, const std::string& wallHex = "#bfd2be", const std::string& blanketHex = "#3d6b5e",
                            bool daytime = true, bool addDefaultFan = true, const std::string& posterLabel = "DEC") {
  N set = group();

  Mat floorWood = surf("#9c724d", {.pattern = Pat::Planks, .w = 1.6, .h = 0.16, .rough = 0.72});
  Mat wallMat   = surf(wallHex, {.pattern = Pat::Paint, .rough = 0.88});
  Mat woodWarm  = surf("#9c6d42", {.pattern = Pat::Planks, .w = 1.1, .h = 0.16, .rough = 0.65});
  Mat woodDark  = surf("#583b27", {.pattern = Pat::Planks, .rough = 0.7});
  Mat whiteTrim = surf("#f6f0e4", {.pattern = Pat::Paint, .rough = 0.84});
  Mat blanket   = surf(blanketHex, {.pattern = Pat::Paint, .rough = 0.88});
  Mat pillow    = surf("#faf6ee", {.pattern = Pat::Paint, .rough = 0.85});

  // Floor, ceiling, back wall with real window cutout (x = 0.35..1.95, y = 1.00..2.40) + left & right walls
  set->add(box({8.0, 0.2, 8.0}, {0, -0.1, 0}, floorWood));
  set->add(box({8.0, 0.2, 8.0}, {0, 3.15, 0}, whiteTrim));
  set->add(wall(-4.0, 4.0, 0, 3.15, -2.15, {{0.35, 1.00, 1.95, 2.40}}, 0.2, wallMat));
  set->add(box({0.2, 3.15, 8.0}, {-2.95, 1.575, 0}, wallMat));
  set->add(box({0.2, 3.15, 8.0}, {2.95, 1.575, 0}, wallMat));
  set->add(box({8.0, 0.12, 0.05}, {0, 0.06, -2.12}, whiteTrim));

  // Window frame mullions
  for (double x : {0.35, 1.15, 1.95}) set->add(box({0.06, 1.48, 0.09}, {x, 1.70, -2.13}, whiteTrim));
  for (double y : {1.00, 1.70, 2.40}) set->add(box({1.68, 0.06, 0.09}, {1.15, y, -2.13}, whiteTrim));

  // Bright PH afternoon sky + clouds plane behind the window!
  if (daytime) {
    Tex skyTex = tex(320, 240, [](Canvas& c) {
      c.fillStyle("#88c8f5"); c.fillRect(0, 0, 320, 240);
      c.fillStyle("#b7e0fb"); c.fillRect(0, 140, 320, 100);
      c.fillStyle("rgba(255,253,248,0.88)");
      c.beginPath(); c.arc(92, 92, 36, 0, 2 * PI); c.arc(132, 86, 42, 0, 2 * PI); c.arc(172, 96, 30, 0, 2 * PI); c.fill();
      c.beginPath(); c.arc(246, 128, 28, 0, 2 * PI); c.arc(278, 124, 32, 0, 2 * PI); c.fill();
    });
    set->add(decal(skyTex, 3.8, 2.8, {1.15, 1.75, -2.55}, {.emit = 0.92}));
  }

  // Single Pinoy bed on left (x = -1.35, z = -0.85) with unmade rumpled blanket!
  set->add(box({1.18, 0.34, 2.04}, {-1.35, 0.24, -0.85}, woodDark, {.r = 0.02}));
  set->add(box({1.18, 0.94, 0.08}, {-1.35, 0.47, -1.87}, woodDark, {.r = 0.02}));
  set->add(box({1.12, 0.22, 1.96}, {-1.35, 0.46, -0.85}, whiteTrim, {.r = 0.04}));
  set->add(box({1.14, 0.20, 1.32}, {-1.32, 0.50, -0.52}, blanket, {.r = 0.05, .rot = {0, 0.06, 0}}));
  set->add(box({0.68, 0.15, 0.40}, {-1.35, 0.63, -1.56}, pillow, {.r = 0.06, .rot = {0, -0.08, 0}}));

  // Bedside table (x = -0.45, z = -1.58)
  set->add(box({0.52, 0.54, 0.46}, {-0.45, 0.27, -1.58}, woodWarm, {.r = 0.015}));
  set->add(box({0.46, 0.18, 0.03}, {-0.45, 0.38, -1.34}, woodDark, {.r = 0.01}));

  // Study desk under right window (x = 1.15, z = -1.58)
  set->add(box({1.46, 0.06, 0.66}, {1.15, 0.75, -1.58}, woodWarm, {.r = 0.015}));
  for (double dx : {-0.66, 0.66}) for (double dz : {-0.26, 0.26}) {
    set->add(box({0.06, 0.73, 0.06}, {1.15 + dx, 0.365, -1.58 + dz}, woodDark));
  }
  set->add(coffeeMug({0.78, 0.78, -1.42}, "#d96b43"));
  set->add(monoblocChair({1.18, 0, -0.82}, PI - 0.16, "#efeae0"));

  // Wall calendar/poster above bedside table
  Tex calTex = tex(220, 280, [posterLabel](Canvas& c) {
    c.fillStyle("#faf5ea"); c.fillRect(0, 0, 220, 280);
    c.fillStyle("#c94238"); c.fillRect(0, 0, 220, 66);
    c.fillStyle("#fffaf0"); c.font("Anton-Regular", 34); c.textAlign("center");
    c.fillText(posterLabel, 110, 46);
    c.fillStyle("#33262a");
    for (int r = 0; r < 5; r++) for (int col = 0; col < 7; col++) {
      c.fillRect(18 + col * 27, 88 + r * 34, 16, 12);
    }
    ell(c, 18 + 4 * 27 + 8, 88 + 2 * 34 + 6, 14, 12, 0, strokeInk(Rgba("#d83830"), 4));
  });
  set->add(box({0.46, 0.58, 0.03}, {-0.52, 1.88, -2.12}, woodDark));
  set->add(decal(calTex, 0.42, 0.54, {-0.52, 1.88, -2.10}));

  w.lamps = daytime
    ? std::vector<Lamp>{{{1.1, 2.05, -1.1}, hex("#fff3d4"), 1.15, 7.5}, {{-0.6, 2.2, 0.8}, hex("#ffe2b8"), 0.85, 7.0}}
    : std::vector<Lamp>{{{0.55, 1.32, -1.35}, hex("#ffb964"), 0.72, 5.2}};

  N root = group({bake(set)});
  if (addDefaultFan) {
    root->add(electricFan(w, {0.25, 0, -1.45}, -0.35, false, "#529ed9"));
  }
  return root;
}

// ------------------------------------------------------------------ 4. Iconic Tiled Pinoy CR / Bathroom (Faucet, Mirror, Soap Shelf, Frosted Window)
inline N pinoyCR(World& w) {
  N set = group();

  Mat tileWall  = surf("#d6ebf4", {.pattern = Pat::Block, .w = 0.34, .h = 0.34, .rough = 0.36, .ink = 0.45});
  Mat tileDado  = surf("#9fc9de", {.pattern = Pat::Block, .w = 0.34, .h = 0.34, .rough = 0.34, .ink = 0.48});
  Mat tileFloor = surf("#b8d1dc", {.pattern = Pat::Block, .w = 0.32, .h = 0.32, .rough = 0.42, .ink = 0.52});
  Mat whiteTrim = surf("#f5f7f9", {.pattern = Pat::Paint, .rough = 0.45});
  Mat chrome    = surf("#cfd7df", {.pattern = Pat::Metal, .rough = 0.20, .metal = 0.85});
  Mat woodDoor  = surf("#9c724d", {.pattern = Pat::Planks, .w = 0.8, .h = 0.16, .rough = 0.65});
  Mat soapCol   = surf("#f7d45c", {.pattern = Pat::Paint, .rough = 0.5});

  // Tiled floor, ceiling, back wall + left/right walls (compact authentic PH CR!)
  set->add(box({5.6, 0.2, 5.6}, {0, -0.1, 0}, tileFloor));
  set->add(box({5.6, 0.2, 5.6}, {0, 3.05, 0}, whiteTrim));
  set->add(box({5.6, 3.05, 0.2}, {0, 1.525, -1.75}, tileWall));
  set->add(box({0.2, 3.05, 5.6}, {-1.85, 1.525, 0}, tileWall));
  set->add(box({0.2, 3.05, 5.6}, {1.85, 1.525, 0}, tileWall));

  // Classic two-tone lower Pinoy CR tile band + accent border strip
  set->add(box({5.6, 1.08, 0.04}, {0, 0.54, -1.64}, tileDado));
  set->add(box({0.04, 1.08, 5.6}, {-1.74, 0.54, 0}, tileDado));
  set->add(box({5.6, 0.055, 0.05}, {0, 1.09, -1.63}, surf("#4687b5", {.rough = 0.35})));
  set->add(box({0.05, 0.055, 5.6}, {-1.73, 1.09, 0}, surf("#4687b5", {.rough = 0.35})));

  // Floor drain grate
  set->add(box({0.16, 0.008, 0.16}, {-0.62, 0.004, -0.55}, chrome));

  // Frosted high jalousie bathroom window on upper right back wall
  Tex frost = tex(240, 160, [](Canvas& c) {
    c.fillStyle("#e4f4fc"); c.fillRect(0, 0, 240, 160);
    c.fillStyle("rgba(255,255,255,0.65)");
    for (int y = 16; y < 160; y += 26) c.fillRect(0, y, 240, 8);
    c.strokeStyle("#93b4c7"); c.lineWidth(3);
    for (int y = 26; y < 160; y += 26) { c.beginPath(); c.moveTo(0, y); c.lineTo(240, y); c.stroke(); }
  });
  set->add(box({0.92, 0.62, 0.06}, {0.68, 2.24, -1.64}, whiteTrim));
  set->add(decal(frost, 0.82, 0.52, {0.68, 2.24, -1.60}, {.emit = 0.72}));

  // Iconic Chrome Pinoy CR Faucet + Vertical Shower Pipe on left-back wall (right above timba!)
  set->add(bar({-0.68, 0.72, -1.60}, {-0.68, 2.25, -1.60}, 0.022, chrome, true));
  set->add(bar({-0.68, 2.25, -1.60}, {-0.68, 2.18, -1.28}, 0.020, chrome, true));
  set->add(mesh(coneGeo(0.065, 0.075, 16), chrome, {-0.68, 2.14, -1.25}, euler(0.35, 0, 0)));  // shower head
  // Lower gripo (faucet spout + cross handle!) right above timba position
  set->add(bar({-0.68, 0.78, -1.62}, {-0.68, 0.78, -1.36}, 0.024, chrome, true));
  set->add(bar({-0.68, 0.78, -1.36}, {-0.68, 0.72, -1.36}, 0.020, chrome, true));
  set->add(bar({-0.74, 0.84, -1.46}, {-0.62, 0.84, -1.46}, 0.014, chrome, true));

  // Wall soap dish + yellow Pinoy bar soap + shampoo bottle!
  set->add(box({0.42, 0.035, 0.14}, {-0.05, 1.18, -1.56}, whiteTrim, {.r = 0.01}));
  set->add(box({0.095, 0.035, 0.065}, {-0.14, 1.215, -1.55}, soapCol, {.r = 0.014}));
  set->add(mesh(cylinderGeo(0.032, 0.036, 0.17, 14), surf("#3a88cc", {.rough = 0.35}), {0.06, 1.28, -1.56}));
  set->add(mesh(cylinderGeo(0.018, 0.018, 0.03, 12), whiteTrim, {0.06, 1.38, -1.56}));

  // Hanging Pinoy Bath Towel on chrome rail (right wall!)
  set->add(bar({0.55, 1.48, -1.56}, {1.22, 1.48, -1.56}, 0.018, chrome, true));
  set->add(box({0.38, 0.62, 0.055}, {0.88, 1.18, -1.55}, surf("#f7f2e6", {.rough = 0.86}), {.r = 0.02}));
  set->add(box({0.385, 0.06, 0.058}, {0.88, 0.98, -1.55}, surf("#d94b3e", {.rough = 0.85}), {.r = 0.01}));
  set->add(box({0.385, 0.06, 0.058}, {0.88, 1.34, -1.55}, surf("#d94b3e", {.rough = 0.85}), {.r = 0.01}));

  // Bright crisp overhead bathroom bulb light
  w.lamps = {
    {{0.0, 2.55, -0.35}, hex("#f4f9ff"), 1.35, 7.0},
    {{0.5, 1.95, 0.85},  hex("#fff5e6"), 0.78, 6.5}
  };

  N root = group({bake(set)});
  // Classic red Pinoy timba sitting cleanly under the chrome gripo!
  root->add(timba({-0.68, 0, -1.22}, "#d94b3e"));
  return root;
}

}  // namespace ph
