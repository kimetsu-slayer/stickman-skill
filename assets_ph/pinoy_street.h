// Reusable Pinoy Barangay / Side-Street & Sari-Sari Store 3D Set for Stickman Stories PH.
// Features: Aling Nena's Sari-Sari Store (grill window, hanging snack sachets, cooler box, wooden bench,
// monobloc chair), painted yellow/black PH curb, concrete utility poles with sagging overhead black wires,
// pastel Pinoy concrete houses, and tropical trees! Road center z = 0; sidewalk z > 3.8 at y = WALK_Y (0.15).
#pragma once

#include <cmath>
#include <string>
#include <vector>

#include "kit.h"
#include "pinoy_props.h"

namespace ph {

using namespace rk;

inline N pinoyStreet(World& w, bool night = false) {
  N set = group();
  const double Y = WALK_Y;

  Mat road      = surf("#3a3e47", {.pattern = Pat::Asphalt, .rough = 0.88});
  Mat sidewalk  = surf("#d6cfc3", {.pattern = Pat::Paving, .w = 0.8, .h = 0.8, .rough = 0.78});
  Mat curbYel   = surf("#eab838", {.pattern = Pat::Paint, .rough = 0.82});
  Mat curbBlk   = surf("#2c2f36", {.pattern = Pat::Paint, .rough = 0.85});
  Mat concrete  = surf("#b6b2aa", {.pattern = Pat::Speckle, .rough = 0.9});
  Mat wireMat   = surf("#1e2026", {.pattern = Pat::Paint, .rough = 0.75});
  Mat roofRust  = surf("#9e4434", {.pattern = Pat::Siding, .w = 0.8, .h = 0.25, .rough = 0.65});
  Mat roofBlue  = surf("#2e5f80", {.pattern = Pat::Siding, .w = 0.8, .h = 0.25, .rough = 0.6});
  Mat woodBench = surf("#8f5e36", {.pattern = Pat::Planks, .w = 1.2, .h = 0.16, .rough = 0.68});
  Mat grillMat  = surf("#2e3840", {.pattern = Pat::Metal, .rough = 0.45, .metal = 0.45});
  Mat storeWall = surf("#f2d598", {.pattern = Pat::Paint, .rough = 0.85});  // warm sari-sari yellow!
  Mat storeBase = surf("#346e5a", {.pattern = Pat::Block, .w = 0.6, .h = 0.3, .rough = 0.84});
  Mat darkShop  = surf("#2a2220", {.pattern = Pat::Paint, .rough = 0.95});

  // 1. Road, yellow center dashed line, sidewalks & yellow/black PH curbs
  set->add(box({72, 0.2, 8.0}, {0, -0.1, 0}, road));
  set->add(roadLine({-34, 0}, {34, 0}, 0.14, "#f0c84b", 2.4, 2.2));
  set->add(box({72, Y, 6.5}, {0, Y * 0.5, 7.25}, sidewalk));
  set->add(box({72, Y, 6.5}, {0, Y * 0.5, -7.25}, sidewalk));
  for (int i = -24; i < 24; i++) {
    set->add(box({0.85, Y + 0.01, 0.20}, {i * 0.85 + 0.425, Y * 0.5, 4.02}, (i % 2 == 0) ? curbYel : curbBlk));
    set->add(box({0.85, Y + 0.01, 0.20}, {i * 0.85 + 0.425, Y * 0.5, -4.02}, (i % 2 == 0) ? curbYel : curbBlk));
  }

  // 2. Hero Landmark: ALING NENA'S SARI-SARI STORE (x = -2.4 .. +2.4, front face at z = 7.4)
  // Back interior dark box + front wall with wide serving counter window cutout
  set->add(box({4.6, 3.0, 2.8}, {0, Y + 1.5, 8.9}, darkShop));
  set->add(box({4.8, 1.05, 0.22}, {0, Y + 0.525, 7.45}, storeBase));
  set->add(box({1.15, 2.0, 0.22}, {-1.825, Y + 2.05, 7.45}, storeWall));
  set->add(box({1.15, 2.0, 0.22}, {1.825, Y + 2.05, 7.45}, storeWall));
  set->add(box({4.8, 0.65, 0.22}, {0, Y + 2.75, 7.45}, storeWall));
  // Interior wooden shelf + colorful jars/bottles inside the sari-sari window so it feels stocked & warm!
  set->add(box({2.4, 0.05, 0.35}, {0, Y + 1.55, 8.15}, woodBench));
  set->add(box({2.4, 0.05, 0.35}, {0, Y + 1.98, 8.15}, woodBench));
  const char* jarCols[4] = {"#e8c454", "#d95b48", "#6cb07a", "#f2ede0"};
  for (int i = 0; i < 8; i++) {
    double jx = -0.95 + i * 0.27;
    set->add(mesh(cylinderGeo(0.065, 0.065, 0.22, 12), surf(jarCols[i % 4], {.rough = 0.4}), {jx, Y + 1.69, 8.12}));
    set->add(mesh(cylinderGeo(0.055, 0.055, 0.18, 12), surf(jarCols[(i + 2) % 4], {.rough = 0.4}), {jx, Y + 2.10, 8.12}));
  }
  // Serving counter ledge + light-steel security grill bars + colorful hanging snack/shampoo sachets!
  set->add(box({2.75, 0.09, 0.42}, {0, Y + 1.06, 7.36}, woodBench, {.r = 0.015}));
  Mat barCol = surf("#c6cdd4", {.pattern = Pat::Metal, .rough = 0.4, .metal = 0.3});
  for (int i = -4; i <= 4; i++) {
    set->add(bar({i * 0.28, Y + 1.10, 7.42}, {i * 0.28, Y + 2.40, 7.42}, 0.020, barCol, true));
  }
  for (double hy : {1.45, 1.92}) {
    set->add(bar({-1.22, Y + hy, 7.42}, {1.22, Y + hy, 7.42}, 0.020, barCol, true));
  }
  // Hanging colorful Pinoy snack/shampoo sachets across the top of the store window!
  const char* sachetCols[5] = {"#e63936", "#f2c138", "#3578c4", "#44a058", "#e87834"};
  for (int col = 0; col < 5; col++) {
    double sx = -0.96 + col * 0.48;
    Mat sm = surf(sachetCols[col], {.pattern = Pat::Paint, .rough = 0.45});
    for (int row = 0; row < 3; row++) {
      set->add(box({0.13, 0.16, 0.035}, {sx, Y + 2.24 - row * 0.19, 7.34}, sm, {.r = 0.008}));
    }
  }
  // Corrugated awning canopy + clean unobstructed "ALING NENA'S SARI-SARI STORE" signboard in front!
  set->add(box({5.2, 0.12, 1.45}, {0, Y + 3.22, 6.95}, roofBlue, {.rot = {-0.14, 0, 0}}));
  set->add(box({4.5, 0.56, 0.12}, {0, Y + 2.98, 6.14}, surf("#c93832", {.rough = 0.72}), {.r = 0.015}));
  Tex storeSign = tex(512, 96, [](Canvas& c) {
    c.fillStyle("#c93832"); c.fillRect(0, 0, 512, 96);
    c.fillStyle("#f6cf46"); c.fillRect(0, 0, 512, 10); c.fillRect(0, 86, 512, 10);
    c.fillStyle("#fffaf0"); c.font("Anton-Regular", 32); c.textAlign("center");
    c.fillText("ALING NENA'S SARI-SARI STORE", 256, 58);
  });
  set->add(decal(storeSign, 4.3, 0.46, {0, Y + 2.98, 6.06}, {.rot = {0, PI, 0}, .emit = night ? 0.4 : 0.08}));

  // Red soda cooler box + wooden tambay bench + monobloc chair outside the store!
  set->add(box({0.72, 0.68, 0.52}, {-1.82, Y + 0.34, 6.85}, surf("#cf322e", {.rough = 0.42}), {.r = 0.025}));
  set->add(box({0.74, 0.06, 0.54}, {-1.82, Y + 0.70, 6.85}, surf("#f5f1e8", {.rough = 0.4}), {.r = 0.015}));
  set->add(box({1.65, 0.06, 0.42}, {0.85, Y + 0.44, 6.72}, woodBench, {.r = 0.015}));
  set->add(box({0.09, 0.42, 0.36}, {0.22, Y + 0.21, 6.72}, woodBench));
  set->add(box({0.09, 0.42, 0.36}, {1.48, Y + 0.21, 6.72}, woodBench));
  set->add(monoblocChair({2.15, Y, 6.55}, PI - 0.35, "#f0ede4"));

  // Warm hanging bulb under sari-sari awning
  set->add(mesh(sphereGeo(0.065, 12, 10), surf("#ffe599", {.emit = night ? 1.2 : 0.45}), {0, Y + 2.66, 6.85}));
  if (night) {
    w.lamps.push_back({{0, Y + 2.55, 6.75}, hex("#ffc168"), 3.2, 10.0});
  }

  // 3. Neighboring Pastel Pinoy Concrete Houses down the street (both sides for depth!)
  struct HouseSpec { double x, w, h, d; const char* col; bool rustRoof; };
  const HouseSpec houses[] = {
    {-6.8, 5.2, 5.4, 5.0, "#e6d8be", true},
    {-13.2, 6.0, 4.6, 5.0, "#cfe0d4", false},
    {6.8, 5.4, 5.8, 5.0, "#dce4ef", false},
    {13.4, 6.0, 4.8, 5.0, "#ebd4c8", true}
  };
  for (const auto& hs : houses) {
    Mat hm = surf(hs.col, {.pattern = Pat::Paint, .rough = 0.88});
    set->add(box({hs.w, hs.h, hs.d}, {hs.x, Y + hs.h * 0.5, 7.6 + hs.d * 0.5}, hm, {.r = 0.03}));
    set->add(box({hs.w + 0.4, 0.35, hs.d + 0.5}, {hs.x, Y + hs.h + 0.12, 7.5 + hs.d * 0.5}, hs.rustRoof ? roofRust : roofBlue, {.rot = {-0.08, 0, 0}}));
    // Upper concrete balcony + dark windows
    set->add(box({hs.w * 0.72, 0.14, 0.85}, {hs.x, Y + 3.05, 7.22}, concrete));
    for (double wx : {-hs.w * 0.24, hs.w * 0.24}) {
      set->add(box({1.05, 1.15, 0.08}, {hs.x + wx, Y + 4.1, 7.56}, surf("#384a5e", {.rough = 0.25, .env = 0.4})));
      set->add(box({1.14, 1.24, 0.05}, {hs.x + wx, Y + 4.1, 7.58}, surf("#f4efe4", {.rough = 0.8})));
    }
  }
  // Opposite-side concrete fences & houses (z < -7.5) so reverse-angle cameras never see empty void!
  for (int i = -2; i <= 2; i++) {
    set->add(box({7.2, 4.5, 4.5}, {i * 8.2, Y + 2.25, -10.0}, surf((i % 2 == 0) ? "#e8decb" : "#d7e2d9", {.rough = 0.88})));
    set->add(box({7.6, 0.35, 4.9}, {i * 8.2, Y + 4.65, -10.0}, (i % 2 == 0) ? roofRust : roofBlue));
  }

  // 4. Iconic Philippine Concrete Utility Poles + Sagging Overhead Black Wires!
  std::vector<double> poleXs = {-14.5, -4.6, 5.4, 15.4};
  for (double px : poleXs) {
    set->add(mesh(cylinderGeo(0.11, 0.16, 7.4, 12), concrete, {px, Y + 3.7, 4.35}));
    set->add(box({1.4, 0.12, 0.12}, {px, Y + 6.8, 4.35}, concrete));
    set->add(box({1.1, 0.10, 0.10}, {px, Y + 6.2, 4.35}, concrete));
  }
  for (size_t i = 0; i + 1 < poleXs.size(); i++) {
    double x0 = poleXs[i], x1 = poleXs[i + 1], xm = (x0 + x1) * 0.5;
    for (int wIdx = 0; wIdx < 3; wIdx++) {
      double hy = Y + 6.75 - wIdx * 0.28;
      double sag = 0.42 + wIdx * 0.14;
      double dz = (wIdx - 1) * 0.18;
      std::vector<vec3> pts = {{x0, hy, 4.35 + dz}, {xm, hy - sag, 4.35 + dz}, {x1, hy, 4.35 + dz}};
      set->add(mesh(tubeGeo(pts, 0.014, 6, 12, false, false), wireMat));
    }
  }

  N root = group({bake(set)});
  // Tropical street trees along the barangay road
  root->add(tree({-9.8, Y, 6.2}, {.h = 5.8, .seed = 7}));
  root->add(tree({10.2, Y, 6.4}, {.h = 6.2, .seed = 13}));
  root->add(tree({-5.0, Y, -6.2}, {.h = 5.5, .seed = 31}));
  return root;
}

}  // namespace ph
