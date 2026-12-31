// Reusable Pinoy School 3D Sets for Stickman Stories PH:
//   1. schoolHallway(w)   — Outdoor-side PH school corridor with pillars, jalousies, bulletin board, courtyard trees
//   2. schoolClassroom(w) — PH classroom with green chalkboard, armchairs, teacher desk, jalousies, spinning wall fan
//   3. waitingShed(w)     — PH roadside/school-gate Waiting Shed with rain shelter, bench, signage & wet/dry road
#pragma once

#include <cmath>
#include <string>
#include <vector>

#include "kit.h"
#include "pinoy_props.h"

namespace ph {

using namespace rk;

// ------------------------------------------------------------------ 1. PH School Corridor / Hallway
// Corridor runs along Z from z = +4 to z = -20.
// Classroom wall on x = +1.85; open courtyard railing & concrete pillars on x = -1.85; floor y = 0.
inline N schoolHallway(World& w) {
  N set = group();

  Mat floorTile = surf("#ddd8cc", {.pattern = Pat::Block, .w = 0.55, .h = 0.55, .rough = 0.68, .ink = 0.55});
  Mat wallCream = surf("#f2ebdc", {.pattern = Pat::Paint, .rough = 0.9});
  Mat wallSage  = surf("#8ab096", {.pattern = Pat::Paint, .rough = 0.85});  // iconic PH school lower wainscoting!
  Mat trimWood  = surf("#6e4b32", {.pattern = Pat::Planks, .w = 1.2, .h = 0.16, .rough = 0.7});
  Mat doorWood  = surf("#8f5e39", {.pattern = Pat::Planks, .w = 0.9, .h = 0.18, .rough = 0.65});
  Mat glass     = surf("#9dc2d6", {.pattern = Pat::None, .rough = 0.18, .env = 0.45, .opacity = 0.65, .blend = Blend::Alpha});
  Mat ceiling   = surf("#ece8df", {.pattern = Pat::Paint, .rough = 0.92});
  Mat grass     = surf("#5d8a3f", {.pattern = Pat::Grass});
  Mat pillarCol = surf("#e8e1d2", {.pattern = Pat::Paint, .rough = 0.88});
  Mat railSteel = surf("#355245", {.pattern = Pat::Metal, .rough = 0.45, .metal = 0.4});

  // Ground courtyard & tiled corridor slab
  set->add(box({60, 0.3, 60}, {-28, -0.25, -8}, grass));
  set->add(box({4.2, 0.2, 28}, {0, -0.1, -8}, floorTile));
  // Overhead corridor roof slab + structural cross-beams & fluorescent light fixtures (breaks up flat ceiling!)
  set->add(box({4.5, 0.22, 28}, {0, 3.35, -8}, ceiling));
  set->add(box({0.25, 0.42, 28}, {-2.05, 3.12, -8}, wallSage));
  for (int i = 0; i < 7; i++) {
    double bz = 2.4 - i * 3.4;
    set->add(box({3.8, 0.16, 0.22}, {0, 3.18, bz}, pillarCol));
    set->add(box({0.14, 0.05, 1.15}, {0, 3.22, bz - 1.7}, surf("#f6f2e8", {.emit = 0.25})));
  }
  // Projecting classroom room-number sign ("RM 10-A") on right corridor wall
  Tex rmSign = tex(192, 72, [](Canvas& c) {
    c.fillStyle("#294d3e"); c.fillRect(0, 0, 192, 72);
    c.strokeStyle("#f5efe0"); c.lineWidth(5); c.strokeRect(4, 4, 184, 64);
    c.fillStyle("#f8f4e8"); c.font("Anton-Regular", 34); c.textAlign("center");
    c.fillText("RM 10-A", 96, 48);
  });
  set->add(box({0.46, 0.18, 0.04}, {1.62, 2.38, -0.35}, surf("#294d3e", {.rough = 0.7})));
  set->add(decal(rmSign, 0.42, 0.15, {1.62, 2.38, -0.325}));

  // Right-side classroom wall (x = +1.85) with cream upper + sage green lower dado
  set->add(box({0.22, 1.25, 28}, {1.95, 0.625, -8}, wallSage));
  set->add(box({0.22, 2.05, 28}, {1.95, 2.275, -8}, wallCream));
  set->add(box({0.26, 0.07, 28}, {1.93, 1.26, -8}, trimWood));  // dado rail

  // Classroom doors + jalousie windows repeating into the distance
  for (int i = 0; i < 4; i++) {
    double z0 = 0.2 - i * 5.8;
    // Classroom wooden door + frame + room plate
    set->add(box({0.08, 2.15, 1.02}, {1.82, 1.075, z0}, trimWood));
    set->add(box({0.05, 2.06, 0.90}, {1.81, 1.03, z0}, doorWood));
    set->add(mesh(sphereGeo(0.032, 10, 8), surf("#d4b054", {.pattern = Pat::Chrome, .metal = 0.7}), {1.76, 1.0, z0 + 0.34}));
    // Jalousie window bay next to each door
    double wz = z0 - 2.6;
    set->add(box({0.08, 1.26, 2.25}, {1.83, 1.92, wz}, trimWood));
    set->add(box({0.04, 1.16, 2.12}, {1.82, 1.92, wz}, glass));
    for (int s = 0; s < 8; s++) {
      set->add(box({0.06, 0.025, 2.12}, {1.80, 1.40 + s * 0.145, wz}, surf("#cfd8dc", {.rough = 0.3})));
    }
  }

  // Cork Bulletin Board between first door & window
  Tex boardTex = tex(384, 256, [](Canvas& c) {
    c.fillStyle("#b58452"); c.fillRect(0, 0, 384, 256);
    c.fillStyle("#294d3e"); c.fillRect(0, 0, 384, 44);
    c.fillStyle("#f8f3e3"); c.font("Anton-Regular", 26); c.textAlign("center");
    c.fillText("ANNOUNCEMENTS", 192, 31);
    // Pinned colorful school memos
    c.fillStyle("#f8f5ec"); c.fillRect(26, 66, 98, 124);
    c.fillStyle("#f7e38c"); c.fillRect(142, 74, 104, 110);
    c.fillStyle("#e4f0fb"); c.fillRect(264, 62, 92, 130);
    for (double px : {75.0, 194.0, 310.0}) ell(c, px, 72, 6, 6, 0, fillInk(Rgba("#d84336")));
  });
  set->add(box({0.05, 0.96, 1.42}, {1.82, 1.78, 2.15}, trimWood));
  set->add(decal(boardTex, 1.32, 0.86, {1.79, 1.78, 2.15}, {.rot = {0, -PI / 2, 0}}));

  // Left-side open courtyard columns + low parapet & green steel railing
  set->add(box({0.22, 0.86, 28}, {-1.95, 0.43, -8}, wallSage));
  set->add(box({0.28, 0.08, 28}, {-1.95, 0.88, -8}, pillarCol));
  for (int i = 0; i < 8; i++) {
    double pz = 3.2 - i * 3.4;
    set->add(box({0.32, 3.25, 0.32}, {-1.95, 1.625, pz}, pillarCol, {.r = 0.02}));
    set->add(box({0.38, 0.16, 0.38}, {-1.95, 0.08, pz}, wallSage));
    if (i < 7) {
      set->add(bar({-1.95, 1.06, pz}, {-1.95, 1.06, pz - 3.4}, 0.035, railSteel, true));
    }
  }

  // Far school building across the sunny courtyard for real 3D depth!
  set->add(box({4.0, 7.2, 26}, {-14.5, 3.6, -12}, wallCream));
  set->add(box({4.2, 1.1, 26.2}, {-14.5, 7.4, -12}, surf("#a84232", {.pattern = Pat::Siding, .w = 0.8, .h = 0.3})));  // PH red roof!
  for (int f = 0; f < 2; f++) {
    set->add(box({0.2, 0.9, 24}, {-12.4, 0.5 + f * 3.4, -12}, wallSage));
    for (int j = 0; j < 6; j++) {
      set->add(box({0.1, 1.2, 2.2}, {-12.45, 2.0 + f * 3.4, -2 - j * 3.8}, glass));
    }
  }

  // Warm hallway wooden bench near the corridor
  set->add(box({0.42, 0.06, 1.65}, {1.42, 0.44, -1.2}, doorWood, {.r = 0.015}));
  set->add(box({0.36, 0.42, 0.08}, {1.42, 0.21, -0.55}, trimWood));
  set->add(box({0.36, 0.42, 0.08}, {1.42, 0.21, -1.85}, trimWood));

  N baked = bake(set);
  // Courtyard tropical trees outside the railing
  N root = group({baked});
  root->add(tree({-5.8, -0.1, -3.5}, {.h = 5.6, .seed = 11}));
  root->add(tree({-7.2, -0.1, -11.5}, {.h = 6.2, .seed = 23}));
  root->add(tree({-5.4, -0.1, -18.5}, {.h = 5.2, .seed = 37}));
  return root;
}

// ------------------------------------------------------------------ 2. PH Classroom
// Front chalkboard wall at z = -3.6; window wall on x = -3.2; student armchairs facing -z.
inline N schoolClassroom(World& w) {
  N set = group();

  Mat floorTile = surf("#ddd6c7", {.pattern = Pat::Block, .w = 0.5, .h = 0.5, .rough = 0.7, .ink = 0.5});
  Mat wallCream = surf("#f4eedf", {.pattern = Pat::Paint, .rough = 0.9});
  Mat wallMint  = surf("#98b9a1", {.pattern = Pat::Paint, .rough = 0.86});
  Mat woodDark  = surf("#6e4b30", {.pattern = Pat::Planks, .w = 1.2, .h = 0.16, .rough = 0.65});
  Mat woodWarm  = surf("#9d6a3e", {.pattern = Pat::Planks, .w = 1.1, .h = 0.18, .rough = 0.65});
  Mat ceiling   = surf("#f0ece4", {.pattern = Pat::Paint, .rough = 0.92});

  // Floor, ceiling, back & side walls
  set->add(box({8.4, 0.2, 9.6}, {0, -0.1, 0.4}, floorTile));
  set->add(box({8.4, 0.2, 9.6}, {0, 3.45, 0.4}, ceiling));
  // Front wall (chalkboard wall) at z = -3.6
  set->add(box({8.4, 1.15, 0.2}, {0, 0.575, -3.7}, wallMint));
  set->add(box({8.4, 2.25, 0.2}, {0, 2.275, -3.7}, wallCream));
  set->add(box({8.4, 0.06, 0.24}, {0, 1.16, -3.68}, woodDark));
  // Back classroom wall at z = +4.8 (so reverse-angle shots looking toward students stay 100% enclosed!)
  set->add(box({8.4, 1.15, 0.2}, {0, 0.575, 4.9}, wallMint));
  set->add(box({8.4, 2.25, 0.2}, {0, 2.275, 4.9}, wallCream));
  set->add(box({8.4, 0.06, 0.24}, {0, 1.16, 4.88}, woodDark));
  // Cork bulletin board on back classroom wall
  Tex backBoard = tex(320, 200, [](Canvas& c) {
    c.fillStyle("#b58452"); c.fillRect(0, 0, 320, 200);
    c.fillStyle("#294d3e"); c.fillRect(0, 0, 320, 38);
    c.fillStyle("#f8f3e3"); c.font("Anton-Regular", 22); c.textAlign("center");
    c.fillText("CLEANERS OF THE DAY", 160, 27);
    c.fillStyle("#f8f5ec"); c.fillRect(24, 54, 120, 118);
    c.fillStyle("#f7e38c"); c.fillRect(168, 58, 126, 112);
  });
  set->add(box({1.62, 1.02, 0.05}, {0.35, 1.85, 4.78}, woodDark));
  set->add(decal(backBoard, 1.50, 0.90, {0.35, 1.85, 4.75}, {.rot = {0, PI, 0}}));
  // Right wall at x = +3.6
  set->add(box({0.2, 1.15, 9.6}, {3.7, 0.575, 0.4}, wallMint));
  set->add(box({0.2, 2.25, 9.6}, {3.7, 2.275, 0.4}, wallCream));
  // Left wall with two sunlit window cutouts at x = -3.2
  N winWall = wall(-4.4, 4.6, 0, 3.4, 0, {{-2.4, 1.0, -0.4, 2.5}, {0.6, 1.0, 2.6, 2.5}}, 0.2, wallCream);
  winWall->pos = {-3.2, 0, 0.2};
  winWall->rot = euler(0, PI / 2, 0);
  set->add(winWall);

  // Iconic Green PH Chalkboard + wooden frame + chalk ledge + chalk handwriting decal!
  set->add(box({3.55, 1.38, 0.07}, {0.1, 1.82, -3.57}, woodDark, {.r = 0.015}));
  set->add(box({3.55, 0.06, 0.14}, {0.1, 1.12, -3.52}, woodDark));  // chalk tray
  set->add(box({0.14, 0.04, 0.06}, {-0.6, 1.16, -3.50}, surf("#c78c4e", {.rough = 0.8})));  // eraser
  Tex board = tex(512, 220, [](Canvas& c) {
    c.fillStyle("#23503c"); c.fillRect(0, 0, 512, 220);
    // Faint dusty chalk smudge
    c.fillStyle("rgba(230,242,232,0.08)"); c.fillRect(28, 30, 450, 150);
    c.fillStyle("#f2f4ec"); c.font("Anton-Regular", 26); c.textAlign("left");
    c.fillText("FILIPINO 10  -  TALUMPATI", 32, 52);
    line(c, {{32, 62}, {300, 62}}, Rgba("rgba(242,244,236,0.75)"), 2.0, false);
    c.font("Anton-Regular", 18);
    c.fillText("1. Paksa at Layunin", 42, 102);
    c.fillText("2. Pagsulat ng Burador", 42, 136);
    c.fillText("3. Takdang Aralin: Yellow Pad", 42, 170);
    c.textAlign("right"); c.fillText("OCT 14", 478, 48);
  });
  set->add(decal(board, 3.36, 1.22, {0.1, 1.82, -3.53}));

  // Teacher's wooden table near front-right
  set->add(box({1.25, 0.06, 0.65}, {1.85, 0.76, -2.55}, woodWarm, {.r = 0.015}));
  for (double dx : {-0.54, 0.54}) for (double dz : {-0.26, 0.26}) {
    set->add(box({0.06, 0.74, 0.06}, {1.85 + dx, 0.37, -2.55 + dz}, woodDark));
  }
  set->add(yellowPad({1.65, 0.79, -2.50}, 0.15, "Quiz #3"));

  // Rows of classic Pinoy wooden/steel armchairs!
  for (int row = 0; row < 3; row++) {
    double rz = -0.95 + row * 1.35;
    for (double rx : {-1.45, -0.15, 1.25}) {
      set->add(schoolArmchair({rx, 0, rz}, PI));  // facing chalkboard (-z)
    }
  }
  // Yellow pad + backpack on front-middle desk for storytelling!
  set->add(yellowPad({-0.41, 0.705, -1.08}, PI + 0.08, "Para sa'yo..."));
  set->add(backpack({0.22, 0, -0.95}, 0.3, "#365480"));

  // Small framed Philippine Flag banner centered above the chalkboard (classic PH classroom!)
  Tex phFlag = tex(256, 128, [](Canvas& c) {
    c.fillStyle("#1d458a"); c.fillRect(0, 0, 256, 64);
    c.fillStyle("#c8322c"); c.fillRect(0, 64, 256, 64);
    poly(c, {{0, 0}, {104, 64}, {0, 128}}); paint(c, fillInk(Rgba("#faf8f2")));
    ell(c, 36, 64, 16, 16, 0, fillInk(Rgba("#f2c138")));
    for (auto pt : std::vector<vec2>{{14, 20}, {14, 108}, {82, 64}}) ell(c, pt.x, pt.y, 5, 5, 0, fillInk(Rgba("#f2c138")));
  });
  set->add(box({0.78, 0.42, 0.04}, {0.1, 2.84, -3.57}, woodDark));
  set->add(decal(phFlag, 0.70, 0.35, {0.1, 2.84, -3.54}));

  // Warm classroom lamps
  w.lamps = {
    {{-0.2, 2.95, -1.2}, hex("#fff0d4"), 0.85, 7.5},
    {{0.8, 2.95, 1.4}, hex("#ffebd0"), 0.65, 7.0}
  };

  N root = group({bake(set)});
  // Spinning wall electric fan mounted clearly visible above chalkboard left!
  root->add(electricFan(w, {-1.22, 2.82, -3.48}, 0.25, true, "#4d98d4"));
  return root;
}

// ------------------------------------------------------------------ 3. PH Roadside / School-Gate Waiting Shed
// Waiting shed sits on the sidewalk (z = +0.5 .. +3.2, floor WALK_Y = 0.15). Road in front (z < 0).
inline N waitingShed(World& w, bool rainy = false) {
  N set = group();

  Mat road    = surf("#393d46", {.pattern = Pat::Asphalt, .rough = 0.88});
  Mat curbYel = surf("#e8b838", {.pattern = Pat::Paint, .rough = 0.82});
  Mat curbBlk = surf("#2c2f36", {.pattern = Pat::Paint, .rough = 0.85});
  Mat tile    = surf("#d5cfc3", {.pattern = Pat::Paving, .w = 0.75, .h = 0.75, .rough = 0.76});
  Mat pillar  = surf("#ece6da", {.pattern = Pat::Paint, .rough = 0.85});
  Mat roofCol = surf("#266078", {.pattern = Pat::Siding, .w = 0.9, .h = 0.22, .rough = 0.55});
  Mat fenceC  = surf("#e2dacb", {.pattern = Pat::Block, .w = 0.8, .h = 0.4, .rough = 0.88});
  Mat grill   = surf("#2c4a3e", {.pattern = Pat::Metal, .rough = 0.45, .metal = 0.4});
  Mat benchW  = surf("#8c5c36", {.pattern = Pat::Planks, .w = 1.4, .h = 0.18, .rough = 0.65});

  // Wet/dry asphalt road + yellow/black PH curb + sidewalk
  set->add(box({42, 0.2, 12}, {0, -0.1, -6.0}, road));
  set->add(roadLine({-20, -3.6}, {20, -3.6}, 0.14, "#f0c84b", 2.4, 2.2));
  set->add(box({42, 0.15, 5.5}, {0, 0.075, 2.75}, tile));
  for (int i = -14; i < 14; i++) {
    set->add(box({0.75, 0.16, 0.22}, {i * 0.75 + 0.375, 0.08, 0.02}, (i % 2 == 0) ? curbYel : curbBlk));
  }

  // Waiting shed structure: 4 pillars, back half-wall, slanted roof, fascia board
  const double Y = WALK_Y;
  for (double px : {-2.15, 2.15}) {
    for (double pz : {0.85, 2.85}) {
      set->add(box({0.24, 2.65, 0.24}, {px, Y + 1.325, pz}, pillar, {.r = 0.015}));
      set->add(box({0.30, 0.34, 0.30}, {px, Y + 0.17, pz}, surf("#2c6b82", {.rough = 0.8})));
    }
  }
  // Slanted corrugated roof perched cleanly above the fascia signboard
  set->add(box({5.2, 0.14, 2.75}, {0, Y + 2.96, 1.88}, roofCol, {.rot = {-0.10, 0, 0}}));
  // Front painted fascia beam + iconic illuminated "WAITING SHED" decal
  set->add(box({4.8, 0.46, 0.14}, {0, Y + 2.60, 0.74}, surf("#235870", {.rough = 0.78})));
  Tex signTex = tex(512, 96, [](Canvas& c) {
    c.fillStyle("#235870"); c.fillRect(0, 0, 512, 96);
    c.fillStyle("#f2c13e"); c.fillRect(0, 82, 512, 14);
    c.fillStyle("#faf6ea"); c.font("Anton-Regular", 48); c.textAlign("center");
    c.fillText("WAITING SHED", 256, 62);
  });
  set->add(decal(signTex, 4.4, 0.38, {0, Y + 2.60, 0.66}, {.rot = {0, PI, 0}, .emit = rainy ? 0.52 : 0.12}));

  // Built-in waiting shed bench + backrest along back edge
  set->add(box({3.8, 0.08, 0.52}, {0, Y + 0.44, 2.45}, benchW, {.r = 0.015}));
  set->add(box({3.8, 0.34, 0.06}, {0, Y + 0.84, 2.72}, benchW, {.r = 0.01}));
  for (double bx : {-1.5, 0.0, 1.5}) {
    set->add(box({0.14, 0.42, 0.44}, {bx, Y + 0.21, 2.45}, pillar));
  }

  // School perimeter concrete wall + green iron grill fence behind the shed (z = 4.6)
  set->add(box({42, 1.15, 0.26}, {0, Y + 0.575, 4.6}, fenceC));
  for (int i = -18; i <= 18; i++) {
    set->add(bar({i * 0.45, Y + 1.15, 4.6}, {i * 0.45, Y + 2.35, 4.6}, 0.025, grill, true));
  }
  set->add(bar({-18, Y + 2.35, 4.6}, {18, Y + 2.35, 4.6}, 0.035, grill, false));

  // Warm overhead shed light (looks amazing at dusk/rainy night!)
  set->add(mesh(cylinderGeo(0.14, 0.14, 0.06, 16), surf("#fff1c4", {.emit = rainy ? 0.9 : 0.35}), {0, Y + 2.58, 1.85}));
  if (rainy) {
    w.lamps.push_back({{0, Y + 2.45, 1.85}, hex("#ffc878"), 2.6, 8.5});
    w.shelter = {{0, Y + 1.35, 1.85}, {2.45, 1.45, 1.25}};  // keeps rain out under the shed roof!
  }

  N root = group({bake(set)});
  // Tropical campus trees & roadside lamp behind/beside the shed
  root->add(tree({-4.6, Y, 6.4}, {.h = 6.2, .seed = 19}));
  root->add(tree({5.2, Y, 6.8}, {.h = 5.8, .seed = 29}));
  root->add(streetLamp({-4.2, Y, 0.7}, PI, 6.2));
  return root;
}

}  // namespace ph
