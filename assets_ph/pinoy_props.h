// Reusable Pinoy 3D Props Library for Stickman Stories PH.
// Zero edits to cartoon-shorts/: pure rk::scene primitives, decals, and live ticks.
#pragma once

#include <cmath>
#include <memory>
#include <string>
#include <vector>

#include "kit.h"

namespace ph {

using namespace rk;

// ------------------------------------------------------------------ Iconic PH Yellow Pad + Ballpen
inline N yellowPad(vec3 at, double yaw = 0, const std::string& heading = "Dear Claire,") {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat padMat = surf("#f6e078", {.pattern = Pat::Paint, .rough = 0.88, .local = true});
  Mat topBand = surf("#d94c3d", {.pattern = Pat::Paint, .rough = 0.85, .local = true});
  g->add(box({0.22, 0.012, 0.30}, {0, 0.006, 0}, padMat, {.r = 0.003}));
  g->add(box({0.22, 0.014, 0.026}, {0, 0.007, -0.137}, topBand, {.r = 0.002}));

  Tex page = tex(256, 340, [heading](Canvas& c) {
    c.fillStyle("#fae684"); c.fillRect(0, 0, 256, 340);
    // Red vertical margin line
    line(c, {{38, 0}, {38, 340}}, Rgba("#d86560"), 2.2, false);
    // Blue ruled horizontal lines
    for (int y = 44; y < 328; y += 22) {
      line(c, {{8, (double)y}, {248, (double)y}}, Rgba("#6d96c8"), 1.5, false);
    }
    // Handwritten ink strokes
    c.fillStyle("#2a3248");
    c.font("Anton-Regular", 20);
    c.fillText(heading, 48, 62);
    for (int r = 0; r < 6; r++) {
      double y = 84 + r * 22;
      double len = 140 - (r % 3) * 28;
      line(c, {{48, y}, {48 + len * 0.45, y - 2}, {48 + len, y + 1}}, Rgba("#2a344c"), 2.4);
    }
  });
  g->add(decal(page, 0.21, 0.26, {0, 0.013, 0.012}, {.rot = {-PI / 2, 0, 0}, .local = true}));

  // Blue PH ballpen resting diagonally beside the pad
  Mat penBody = surf("#2c5ea8", {.pattern = Pat::Paint, .rough = 0.35, .local = true});
  Mat penTip = surf("#cfd6df", {.pattern = Pat::Chrome, .rough = 0.2, .metal = 0.8, .local = true});
  g->add(bar({0.145, 0.012, 0.09}, {0.165, 0.012, -0.06}, 0.011, penBody, true));
  g->add(bar({0.165, 0.012, -0.06}, {0.168, 0.012, -0.085}, 0.007, penTip, true));
  return g;
}

// ------------------------------------------------------------------ Iconic Pinoy Payong (Open or Folded)
inline N umbrella(vec3 at, double yaw = 0, const std::string& col = "#2a579a", bool open = true) {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat cloth = surf(col, {.pattern = Pat::Paint, .rough = 0.65, .side = Side::Double, .local = true});
  Mat trim = surf("#f5efe2", {.pattern = Pat::Paint, .rough = 0.7, .local = true});
  Mat shaft = surf("#353944", {.pattern = Pat::Metal, .rough = 0.35, .metal = 0.6, .local = true});
  Mat handle = surf("#6e442c", {.pattern = Pat::Planks, .rough = 0.55, .local = true});

  if (open) {
    // Vertical shaft + curved J-handle at bottom (origin at grip/bottom of shaft)
    g->add(bar({0, 0.08, 0}, {0, 0.94, 0}, 0.018, shaft, true));
    g->add(mesh(torusGeo(0.055, 0.014, 10, 20, PI), handle, {0.055, 0.08, 0}, euler(0, 0, PI)));
    // Curved 8-ribbed umbrella canopy using latheGeo
    std::vector<vec2> prof = {
      {0.004, 0.96}, {0.08, 0.91}, {0.22, 0.87}, {0.38, 0.81}, {0.52, 0.72}, {0.58, 0.64}
    };
    g->add(mesh(latheGeo(prof, 10), cloth, {0, 0, 0}));
    // Subtle white piping ring around canopy edge + finial tip
    g->add(mesh(torusGeo(0.578, 0.009, 8, 24), trim, {0, 0.642, 0}, euler(PI / 2, 0, 0)));
    g->add(mesh(coneGeo(0.016, 0.07, 12), shaft, {0, 0.98, 0}));
  } else {
    // Folded umbrella leaning or standing
    g->add(mesh(cylinderGeo(0.022, 0.042, 0.72, 12), cloth, {0, 0.48, 0}));
    g->add(bar({0, 0.08, 0}, {0, 0.90, 0}, 0.016, shaft, true));
    g->add(mesh(torusGeo(0.05, 0.014, 10, 18, PI), handle, {0.05, 0.08, 0}, euler(0, 0, PI)));
  }
  return g;
}

// ------------------------------------------------------------------ Smartphone (with lit chat screen)
inline N smartphone(vec3 at, double yaw = 0, double pitch = -0.35, bool lit = true) {
  N g = group();
  g->pos = at;
  g->rot = euler(pitch, yaw, 0);
  Mat body = surf("#222530", {.pattern = Pat::Metal, .rough = 0.35, .metal = 0.5, .local = true});
  g->add(box({0.076, 0.152, 0.010}, {0, 0, 0}, body, {.r = 0.006}));
  if (lit) {
    Tex scr = tex(128, 240, [](Canvas& c) {
      c.fillStyle("#e8f0fb"); c.fillRect(0, 0, 128, 240);
      c.fillStyle("#3464b8"); c.fillRect(0, 0, 128, 34);
      // Incoming & outgoing chat bubbles
      c.fillStyle("#ffffff"); c.beginPath(); c.roundRect(12, 50, 74, 30, 10); c.fill();
      c.fillStyle("#4a8af0"); c.beginPath(); c.roundRect(42, 92, 74, 34, 10); c.fill();
      c.fillStyle("#ffffff"); c.beginPath(); c.roundRect(12, 140, 82, 32, 10); c.fill();
      c.fillStyle("#4a8af0"); c.beginPath(); c.roundRect(50, 184, 66, 26, 10); c.fill();
    });
    g->add(decal(scr, 0.068, 0.138, {0, 0, 0.006}, {.emit = 0.85, .local = true}));
  }
  return g;
}

// ------------------------------------------------------------------ Student Backpack
inline N backpack(vec3 at, double yaw = 0, const std::string& col = "#34507a") {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat bag = surf(col, {.pattern = Pat::Paint, .rough = 0.82, .local = true});
  Mat trim = surf("#252a36", {.pattern = Pat::Paint, .rough = 0.78, .local = true});
  Mat zip = surf("#e6b84c", {.pattern = Pat::Metal, .rough = 0.35, .metal = 0.5, .local = true});
  g->add(box({0.34, 0.44, 0.18}, {0, 0.22, 0}, bag, {.r = 0.05}));
  g->add(box({0.26, 0.18, 0.08}, {0, 0.14, 0.10}, bag, {.r = 0.03}));  // front zip pocket
  g->add(box({0.22, 0.015, 0.02}, {0, 0.21, 0.14}, zip));               // zipper bar
  g->add(mesh(torusGeo(0.05, 0.014, 8, 16, PI), trim, {0, 0.44, -0.02}));  // top carry loop
  return g;
}

// ------------------------------------------------------------------ Unzipped Open Student Backpack (Yellow Pad + Pen Poking Out!)
inline N openBackpack(vec3 at, double yaw = 0, const std::string& col = "#34507a") {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat bag  = surf(col, {.pattern = Pat::Paint, .rough = 0.82, .local = true});
  Mat dark = surf("#1e2430", {.pattern = Pat::Paint, .rough = 0.92, .local = true});
  Mat zip  = surf("#e6b84c", {.pattern = Pat::Metal, .rough = 0.35, .metal = 0.5, .local = true});
  Mat pen  = surf("#2c5ea8", {.pattern = Pat::Paint, .rough = 0.35, .local = true});
  // Main lower bag shell + dark open interior pocket cavity at top
  g->add(box({0.34, 0.38, 0.18}, {0, 0.19, 0}, bag, {.r = 0.04}));
  g->add(box({0.28, 0.07, 0.14}, {0, 0.37, 0.01}, dark, {.r = 0.01}));
  // Open unzipped top flap folded backward/hanging open!
  g->add(box({0.32, 0.05, 0.17}, {0, 0.38, 0.11}, bag, {.r = 0.02, .rot = {0.72, 0, 0}}));
  g->add(box({0.26, 0.17, 0.08}, {0, 0.14, 0.10}, bag, {.r = 0.03}));
  g->add(box({0.22, 0.014, 0.02}, {0, 0.21, 0.14}, zip));
  // Classic PH Yellow Pad sticking halfway out of the open zipper!
  N pad = yellowPad({0.02, 0.44, 0.03}, 0.12, "FILIPINO 10");
  pad->rot = euler(1.25, 0.15, -0.22);
  g->add(pad);
  // Extra loose yellow sheet fluttering/peeking out + blue ballpen dangling!
  g->add(box({0.19, 0.24, 0.008}, {-0.05, 0.43, 0.06}, surf("#fae684", {.rough = 0.85, .local = true}), {.rot = {0.42, 0.1, 0.25}}));
  g->add(bar({0.10, 0.36, 0.05}, {0.16, 0.50, 0.09}, 0.013, pen, true));
  return g;
}

// ------------------------------------------------------------------ Fallen / Scattered Yellow Pad Pages on Ground
inline N fallenYellowPad(vec3 at, double yaw = 0) {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  g->add(yellowPad({0, 0, 0}, 0.25, "FILIPINO 10"));
  Mat sheet = surf("#fae684", {.pattern = Pat::Paint, .rough = 0.86, .local = true});
  g->add(box({0.21, 0.004, 0.28}, {0.22, 0.004, 0.08}, sheet, {.rot = {0, -0.45, 0}}));
  g->add(box({0.21, 0.004, 0.28}, {-0.19, 0.004, 0.16}, sheet, {.rot = {0, 0.62, 0}}));
  return g;
}

// ------------------------------------------------------------------ Iconic Pinoy Monobloc Plastic Chair
inline N monoblocChair(vec3 at, double yaw = 0, const std::string& col = "#f0ede4") {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat plastic = surf(col, {.pattern = Pat::Paint, .rough = 0.48, .local = true});
  // Seat pan
  g->add(box({0.44, 0.045, 0.42}, {0, 0.45, 0}, plastic, {.r = 0.015}));
  // 4 slightly splayed tapered legs
  g->add(bar({-0.19, 0.44, -0.18}, {-0.23, 0.0, -0.22}, 0.036, plastic, true));
  g->add(bar({0.19, 0.44, -0.18}, {0.23, 0.0, -0.22}, 0.036, plastic, true));
  g->add(bar({-0.19, 0.44, 0.17}, {-0.22, 0.0, 0.21}, 0.036, plastic, true));
  g->add(bar({0.19, 0.44, 0.17}, {0.22, 0.0, 0.21}, 0.036, plastic, true));
  // Backrest frame + vertical monobloc slats
  g->add(bar({-0.19, 0.46, -0.19}, {-0.21, 0.88, -0.23}, 0.04, plastic, true));
  g->add(bar({0.19, 0.46, -0.19}, {0.21, 0.88, -0.23}, 0.04, plastic, true));
  g->add(box({0.44, 0.10, 0.035}, {0, 0.86, -0.23}, plastic, {.r = 0.015, .rot = {-0.08, 0, 0}}));
  for (double x : {-0.10, 0.0, 0.10}) {
    g->add(bar({x, 0.47, -0.19}, {x, 0.83, -0.23}, 0.026, plastic, false));
  }
  return g;
}

// ------------------------------------------------------------------ Iconic Pinoy School Wooden/Steel Armchair
inline N schoolArmchair(vec3 at, double yaw = 0) {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat wood = surf("#a66e3d", {.pattern = Pat::Planks, .w = 0.8, .h = 0.14, .rough = 0.65, .local = true});
  Mat steel = surf("#2e3540", {.pattern = Pat::Metal, .rough = 0.45, .metal = 0.4, .local = true});

  // Wooden seat & backrest
  g->add(box({0.46, 0.032, 0.42}, {0, 0.44, 0}, wood, {.r = 0.01}));
  g->add(box({0.46, 0.24, 0.028}, {0, 0.72, -0.21}, wood, {.r = 0.01, .rot = {-0.10, 0, 0}}));
  // Under-seat book rack shelf
  g->add(box({0.40, 0.018, 0.36}, {0, 0.28, 0}, steel));
  // Steel tubular legs
  for (double sx : {-0.20, 0.20}) {
    for (double sz : {-0.18, 0.18}) {
      g->add(bar({sx, 0.0, sz}, {sx, 0.44, sz}, 0.026, steel, true));
    }
    g->add(bar({sx, 0.44, -0.19}, {sx, 0.82, -0.22}, 0.024, steel, true));
  }
  // Right-side writing tablet arm (iconic PH school armchair!)
  g->add(bar({0.20, 0.44, 0.17}, {0.24, 0.68, 0.22}, 0.024, steel, true));
  g->add(bar({0.20, 0.66, -0.18}, {0.24, 0.68, 0.22}, 0.024, steel, true));
  g->add(box({0.28, 0.026, 0.48}, {0.26, 0.69, 0.14}, wood, {.r = 0.015}));
  // Armrest extension
  g->add(box({0.09, 0.024, 0.26}, {0.22, 0.68, -0.08}, wood, {.r = 0.01}));
  return g;
}

// ------------------------------------------------------------------ Iconic Live Spinning Pinoy Electric Fan
inline N electricFan(World& w, vec3 at, double yaw = 0, bool wallMounted = false, const std::string& bladeCol = "#4b95cf") {
  N root = group();
  root->pos = at;
  root->rot = euler(0, yaw, 0);
  root->dynamic = true;  // keep outside bake() so blades & oscillation animate!

  Mat body = surf("#ebe9e1", {.pattern = Pat::Paint, .rough = 0.42, .local = true});
  Mat accent = surf("#2e5f8f", {.pattern = Pat::Paint, .rough = 0.45, .local = true});
  Mat grill = surf("#cfd5dc", {.pattern = Pat::Metal, .rough = 0.35, .metal = 0.6, .local = true});
  Mat blade = surf(bladeCol, {.pattern = Pat::Paint, .rough = 0.35, .opacity = 0.86, .blend = Blend::Alpha, .local = true});

  double headY = wallMounted ? 0.0 : 1.18;
  if (!wallMounted) {
    // Classic weighted stand base + speed buttons + vertical pole
    root->add(mesh(cylinderGeo(0.18, 0.22, 0.055, 24), body, {0, 0.028, 0}));
    root->add(box({0.14, 0.04, 0.09}, {0, 0.065, 0.12}, accent, {.r = 0.01}));
    root->add(bar({0, 0.05, 0}, {0, headY, 0}, 0.036, grill, true));
  } else {
    // Wall bracket
    root->add(box({0.12, 0.16, 0.05}, {0, 0, -0.14}, body, {.r = 0.01}));
    root->add(bar({0, 0, -0.12}, {0, 0, 0}, 0.034, body, true));
  }

  // Oscillating fan head
  N head = group();
  head->pos = {0, headY, 0};
  head->dynamic = true;
  if (wallMounted) head->rot = euler(0.24, 0, 0);  // tilted slightly down toward room
  head->add(mesh(cylinderGeo(0.075, 0.065, 0.16, 18), body, {0, 0, -0.06}, euler(PI / 2, 0, 0)));
  // Protective wire cage (outer rim + spoke rings)
  head->add(mesh(torusGeo(0.24, 0.012, 10, 28), grill, {0, 0, 0.06}));
  head->add(mesh(torusGeo(0.16, 0.007, 8, 24), grill, {0, 0, 0.09}));
  head->add(mesh(cylinderGeo(0.045, 0.045, 0.025, 16), accent, {0, 0, 0.105}, euler(PI / 2, 0, 0)));

  // Spinning 3-blade rotor
  N rotor = group();
  rotor->pos = {0, 0, 0.06};
  rotor->dynamic = true;
  for (int i = 0; i < 3; i++) {
    double a = i * 2.0 * PI / 3.0;
    N b = group();
    b->rot = euler(0, 0, a);
    b->add(box({0.095, 0.17, 0.010}, {0, 0.11, 0}, blade, {.r = 0.025, .rot = {0, 0.28, 0}}));
    rotor->add(b);
  }
  head->add(rotor);
  root->add(head);

  // Live spin + gentle oscillation!
  w.tick([rotor, head, wallMounted](double t, World&) {
    rotor->rot = euler(0, 0, t * 22.0);
    double osc = std::sin(t * 0.85) * 0.42;
    head->rot = euler(wallMounted ? 0.24 : 0.0, osc, 0);
  });
  return root;
}

// ------------------------------------------------------------------ Coffee Mug
inline N coffeeMug(vec3 at, const std::string& col = "#d85742") {
  N g = group();
  g->pos = at;
  Mat ceramic = surf(col, {.pattern = Pat::Paint, .rough = 0.35, .local = true});
  g->add(mesh(cylinderGeo(0.048, 0.044, 0.10, 18), ceramic, {0, 0.05, 0}));
  g->add(mesh(torusGeo(0.028, 0.008, 8, 16, PI), ceramic, {0.046, 0.052, 0}, euler(0, 0, -PI / 2)));
  return g;
}

}  // namespace ph
