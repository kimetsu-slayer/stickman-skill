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
inline N electricFan(World& w, vec3 at, double yaw = 0, bool wallMounted = false, const std::string& bladeCol = "#4b95cf", bool oscillate = true) {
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

  // Live spin + optional gentle oscillation!
  w.tick([rotor, head, wallMounted, oscillate](double t, World&) {
    rotor->rot = euler(0, 0, t * 24.0);
    double osc = oscillate ? std::sin(t * 0.85) * 0.42 : 0.0;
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

// ------------------------------------------------------------------ Iconic Pinoy Plastic Tabo (Water Dipper)
inline N tabo(vec3 at, double yaw = 0, const std::string& col = "#3498e0") {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat plastic = surf(col, {.pattern = Pat::Paint, .rough = 0.34, .side = Side::Double, .local = true});
  Mat rim     = surf("#2478b8", {.pattern = Pat::Paint, .rough = 0.32, .local = true});
  Mat water   = surf("#9fdcf8", {.pattern = Pat::Paint, .rough = 0.15, .opacity = 0.78, .blend = Blend::Alpha, .local = true});
  // Tapered dipper bowl (wider at top)
  g->add(mesh(cylinderGeo(0.088, 0.064, 0.135, 22), plastic, {0, 0.068, 0}));
  g->add(mesh(torusGeo(0.089, 0.008, 8, 22), rim, {0, 0.135, 0}, euler(PI / 2, 0, 0)));
  // Water fill inside bowl
  g->add(mesh(cylinderGeo(0.080, 0.075, 0.014, 18), water, {0, 0.108, 0}));
  // Iconic Pinoy extended flat-ish grip handle protruding along +x
  g->add(box({0.145, 0.024, 0.032}, {0.148, 0.118, 0}, plastic, {.r = 0.008, .rot = {0, 0, 0.10}}));
  g->add(mesh(torusGeo(0.014, 0.005, 6, 12), rim, {0.215, 0.125, 0}, euler(PI / 2, 0, 0)));  // hanging hole
  return g;
}

// ------------------------------------------------------------------ Classic Pinoy Plastic Timba (Bathroom Bucket)
inline N timba(vec3 at, const std::string& col = "#d94b3e") {
  N g = group();
  g->pos = at;
  Mat plastic = surf(col, {.pattern = Pat::Paint, .rough = 0.42, .side = Side::Double, .local = true});
  Mat rim     = surf("#b6362b", {.pattern = Pat::Paint, .rough = 0.38, .local = true});
  Mat water   = surf("#8fd4f5", {.pattern = Pat::Paint, .rough = 0.14, .opacity = 0.80, .blend = Blend::Alpha, .local = true});
  Mat wire    = surf("#cfd5dc", {.pattern = Pat::Metal, .rough = 0.3, .metal = 0.7, .local = true});
  g->add(mesh(cylinderGeo(0.185, 0.142, 0.34, 24), plastic, {0, 0.17, 0}));
  g->add(mesh(torusGeo(0.188, 0.012, 8, 24), rim, {0, 0.34, 0}, euler(PI / 2, 0, 0)));
  g->add(mesh(cylinderGeo(0.172, 0.168, 0.016, 20), water, {0, 0.285, 0}));
  g->add(mesh(torusGeo(0.19, 0.006, 6, 20, PI), wire, {0, 0.33, 0}, euler(0.45, 0, 0)));
  return g;
}

// ------------------------------------------------------------------ Pinoy Lunch Plate (Kanin + Ulam + Spoon & Fork)
inline N pinoyMealPlate(vec3 at, double yaw = 0) {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat plate = surf("#f7f4ec", {.pattern = Pat::Paint, .rough = 0.28, .local = true});
  Mat rim   = surf("#3a6da8", {.pattern = Pat::Paint, .rough = 0.35, .local = true});
  Mat rice  = surf("#fffdf8", {.pattern = Pat::Paint, .rough = 0.85, .local = true});
  Mat ulam  = surf("#b5632a", {.pattern = Pat::Paint, .rough = 0.55, .local = true});
  Mat sauce = surf("#8f3f1d", {.pattern = Pat::Paint, .rough = 0.42, .local = true});
  Mat veg   = surf("#4e9445", {.pattern = Pat::Paint, .rough = 0.65, .local = true});
  Mat metal = surf("#d4dbe2", {.pattern = Pat::Metal, .rough = 0.22, .metal = 0.85, .local = true});

  // Ceramic plate + blue Pinoy rim stripe
  g->add(mesh(cylinderGeo(0.155, 0.115, 0.022, 24), plate, {0, 0.011, 0}));
  g->add(mesh(torusGeo(0.148, 0.005, 6, 24), rim, {0, 0.022, 0}, euler(PI / 2, 0, 0)));
  // Fluffy mound of kanin (rice) on left half
  g->add(box({0.112, 0.046, 0.102}, {-0.042, 0.036, 0.008}, rice, {.r = 0.022}));
  g->add(mesh(sphereGeo(0.036, 12, 10), rice, {-0.045, 0.048, 0.005}));
  // Fried ulam / adobo / chicken pieces on right half
  g->add(box({0.072, 0.030, 0.052}, {0.048, 0.030, -0.015}, ulam, {.r = 0.012, .rot = {0, 0.35, 0}}));
  g->add(box({0.058, 0.026, 0.046}, {0.036, 0.028, 0.042}, sauce, {.r = 0.010, .rot = {0, -0.25, 0}}));
  g->add(mesh(sphereGeo(0.018, 10, 8), veg, {0.008, 0.028, -0.048}));
  // Metal spoon & fork resting beside/across plate
  g->add(bar({0.18, 0.012, 0.09}, {0.18, 0.012, -0.08}, 0.008, metal, true));
  g->add(box({0.026, 0.007, 0.046}, {0.18, 0.014, -0.098}, metal, {.r = 0.003}));
  g->add(bar({-0.18, 0.012, 0.09}, {-0.18, 0.012, -0.08}, 0.008, metal, true));
  return g;
}

// ------------------------------------------------------------------ Iconic Amber Pinoy Patis Bottle
inline N patisBottle(vec3 at, double yaw = 0) {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat glass = surf("#8c4414", {.pattern = Pat::Paint, .rough = 0.22, .local = true});
  Mat cap   = surf("#f2c230", {.pattern = Pat::Paint, .rough = 0.40, .local = true});
  // Classic tall Pinoy patis bottle silhouette
  g->add(mesh(cylinderGeo(0.034, 0.034, 0.145, 18), glass, {0, 0.0725, 0}));
  g->add(mesh(cylinderGeo(0.015, 0.034, 0.048, 18), glass, {0, 0.168, 0}));
  g->add(mesh(cylinderGeo(0.015, 0.015, 0.045, 16), glass, {0, 0.214, 0}));
  g->add(mesh(cylinderGeo(0.017, 0.017, 0.020, 16), cap, {0, 0.244, 0}));
  // Bold red/yellow "PATIS" front label!
  Tex lbl = tex(160, 110, [](Canvas& c) {
    c.fillStyle("#d93228"); c.fillRect(0, 0, 160, 110);
    c.fillStyle("#ffd644"); c.fillRect(0, 0, 160, 16); c.fillRect(0, 94, 160, 16);
    c.fillStyle("#fffdf2"); c.font("Anton-Regular", 44); c.textAlign("center");
    c.fillText("PATIS", 80, 72);
  });
  g->add(decal(lbl, 0.068, 0.056, {0, 0.078, 0.035}, {.local = true}));
  return g;
}

// ------------------------------------------------------------------ Folded / Draped Pinoy Bath Towel
inline N bathTowel(vec3 at, double yaw = 0, const std::string& col = "#f4efe2", const std::string& stripe = "#3a78b8") {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat cloth = surf(col, {.pattern = Pat::Paint, .rough = 0.88, .local = true});
  Mat band  = surf(stripe, {.pattern = Pat::Paint, .rough = 0.85, .local = true});
  // Soft draped U-fold towel (works resting on bed/chair OR slung over shoulder/held!)
  g->add(box({0.26, 0.045, 0.42}, {0, 0.024, 0}, cloth, {.r = 0.018}));
  g->add(box({0.265, 0.048, 0.045}, {0, 0.025, 0.13}, band, {.r = 0.008}));
  g->add(box({0.265, 0.048, 0.045}, {0, 0.025, -0.13}, band, {.r = 0.008}));
  return g;
}

// ------------------------------------------------------------------ Classic Red Twin-Bell Bedside Alarm Clock
inline N alarmClock(vec3 at, double yaw = 0, const std::string& col = "#d9362e") {
  N g = group();
  g->pos = at;
  g->rot = euler(0, yaw, 0);
  Mat body   = surf(col, {.pattern = Pat::Paint, .rough = 0.35, .local = true});
  Mat chrome = surf("#d6dce4", {.pattern = Pat::Metal, .rough = 0.22, .metal = 0.82, .local = true});
  Mat dark   = surf("#241b1f", {.pattern = Pat::Paint, .rough = 0.6, .local = true});

  // Two angled chrome feet
  g->add(bar({-0.055, 0.035, 0}, {-0.078, 0.0, 0}, 0.014, chrome, true));
  g->add(bar({0.055, 0.035, 0},  {0.078, 0.0, 0},  0.014, chrome, true));
  // Round red alarm casing
  g->add(mesh(cylinderGeo(0.088, 0.088, 0.062, 24), body, {0, 0.112, 0}, euler(PI / 2, 0, 0)));
  g->add(mesh(torusGeo(0.088, 0.008, 8, 24), chrome, {0, 0.112, 0.030}));
  // Classic twin chrome bells on top + center striker hammer
  g->add(mesh(sphereGeo(0.034, 14, 10), chrome, {-0.066, 0.194, 0}));
  g->add(mesh(sphereGeo(0.034, 14, 10), chrome, {0.066, 0.194, 0}));
  g->add(bar({0, 0.192, 0}, {0, 0.228, 0}, 0.009, chrome, true));
  g->add(mesh(sphereGeo(0.013, 10, 8), dark, {0, 0.232, 0}));
  // Crisp white analog clock face pointing right at 1:00 PM!
  Tex dial = tex(192, 192, [](Canvas& c) {
    c.fillStyle("#fffdf6"); c.beginPath(); c.arc(96, 96, 86, 0, 2 * PI); c.fill();
    for (int i = 0; i < 12; i++) {
      double a = i * PI / 6.0;
      line(c, {{96 + std::cos(a) * 64, 96 + std::sin(a) * 64}, {96 + std::cos(a) * 78, 96 + std::sin(a) * 78}}, Rgba("#2a1e22"), 5, false);
    }
    // 1:00 PM hands (minute straight up at 12, hour at 1, red alarm hand!)
    line(c, {{96, 96}, {96, 36}}, Rgba("#241a1e"), 7, false);
    line(c, {{96, 96}, {126, 52}}, Rgba("#241a1e"), 9, false);
    line(c, {{96, 96}, {148, 118}}, Rgba("#d93228"), 4, false);
    ell(c, 96, 96, 8, 8, 0, fillInk(Rgba("#d93228")));
  });
  g->add(decal(dial, 0.155, 0.155, {0, 0.112, 0.034}, {.emit = 0.22, .local = true}));
  return g;
}

// ------------------------------------------------------------------ Ringing Bedside Alarm Phone ("12:56 PM ALARM!")
inline N alarmPhone(vec3 at, double yaw = 0, double pitch = -0.55, const std::string& clockStr = "12:56") {
  N g = group();
  g->pos = at;
  g->rot = euler(pitch, yaw, 0);
  Mat body = surf("#1e222c", {.pattern = Pat::Metal, .rough = 0.35, .metal = 0.5, .local = true});
  g->add(box({0.088, 0.172, 0.012}, {0, 0, 0}, body, {.r = 0.007}));
  Tex scr = tex(180, 320, [clockStr](Canvas& c) {
    c.fillStyle("#2a1216"); c.fillRect(0, 0, 180, 320);
    c.fillStyle("#e83e33"); c.beginPath(); c.roundRect(14, 24, 152, 42, 12); c.fill();
    c.fillStyle("#fffaf0"); c.font("ArchivoBlack-Regular", 22); c.textAlign("center");
    c.fillText("ALARM #5!", 90, 53);
    c.fillStyle("#ffd84a"); c.font("Anton-Regular", 64);
    c.fillText(clockStr, 90, 158);
    c.fillStyle("#f2ede2"); c.font("BarlowCondensed-ExtraBold", 24);
    c.fillText("1:00 PM LAKAD", 90, 198);
    c.fillStyle("#e83e33"); c.beginPath(); c.roundRect(22, 232, 136, 54, 24); c.fill();
    c.fillStyle("#ffffff"); c.font("ArchivoBlack-Regular", 24);
    c.fillText("SNOOZE", 90, 267);
  });
  g->add(decal(scr, 0.078, 0.154, {0, 0, 0.007}, {.emit = 0.95, .local = true}));
  return g;
}

// ------------------------------------------------------------------ Bold 3-Second Muted-Friendly Top Hook Banner Card
inline N hookBannerCard(const std::string& line1, const std::string& line2, vec3 at, double yaw = 0, double w = 1.05, double h = 0.30) {
  Tex t = tex(760, 220, [line1, line2](Canvas& c) {
    c.clearRect(0, 0, 760, 220);
    // Bold Kwentukutu comic pill card (dark ink border + bright yellow fill)
    c.fillStyle("#24191e"); c.beginPath(); c.roundRect(10, 12, 740, 196, 28); c.fill();
    c.fillStyle("#ffd63a"); c.beginPath(); c.roundRect(20, 22, 720, 176, 22); c.fill();
    c.fillStyle("#24191e"); c.font("ArchivoBlack-Regular", 44); c.textAlign("center");
    c.fillText(line1, 380, 92);
    c.fillStyle("#d92e27"); c.font("Anton-Regular", 68);
    c.fillText(line2, 380, 170);
  });
  N d = decal(t, w, h, at, {.rot = {0, yaw, 0}, .emit = 1.0, .local = true});
  return d;
}

// ------------------------------------------------------------------ Messenger GC Voice-Note / Chat Bubble Card
inline N gcBubbleCard(const std::string& sender, const std::string& initial, const std::string& avatarHex,
                      const std::string& quote, bool voiceNote, vec3 at, double yaw = 0, double w = 1.08, double h = 0.34) {
  Tex t = tex(780, 246, [sender, initial, avatarHex, quote, voiceNote](Canvas& c) {
    c.clearRect(0, 0, 780, 246);
    // Drop shadow + dark comic ink outline + crisp Messenger white/blue card
    c.fillStyle("#22181d"); c.beginPath(); c.roundRect(8, 12, 764, 224, 30); c.fill();
    c.fillStyle("#fbf9f4"); c.beginPath(); c.roundRect(18, 22, 744, 204, 24); c.fill();
    // Messenger blue top header strip ("GC: BARKADA LAKAD 1PM")
    c.fillStyle("#1877f2"); c.beginPath(); c.roundRect(18, 22, 744, 54, 18); c.fill();
    c.fillStyle("#ffffff"); c.font("ArchivoBlack-Regular", 26); c.textAlign("left");
    c.fillText("GC: BARKADA LAKAD 1PM", 40, 58);
    c.fillStyle("#ffdf4d"); c.textAlign("right");
    c.fillText("1:00 PM", 738, 58);

    // Circular sender avatar on left
    c.fillStyle("#22181d"); c.beginPath(); c.arc(78, 152, 42, 0, 2 * PI); c.fill();
    c.fillStyle(avatarHex); c.beginPath(); c.arc(78, 152, 36, 0, 2 * PI); c.fill();
    c.fillStyle("#ffffff"); c.font("Anton-Regular", 44); c.textAlign("center");
    c.fillText(initial, 78, 168);

    // Sender name + optional Voice Note waveform pill
    c.fillStyle("#22181d"); c.font("ArchivoBlack-Regular", 28); c.textAlign("left");
    c.fillText(sender, 136, 122);
    if (voiceNote) {
      c.fillStyle("#1877f2"); c.beginPath(); c.roundRect(300, 94, 210, 34, 16); c.fill();
      c.fillStyle("#ffffff"); c.font("BarlowCondensed-ExtraBold", 22); c.textAlign("center");
      c.fillText(">  ||| ||| ||  0:04", 405, 118);
    }

    // Main bold quote text
    c.fillStyle("#1b2130"); c.font("Anton-Regular", 48); c.textAlign("left");
    c.fillText(quote, 136, 186);
  });
  return decal(t, w, h, at, {.rot = {0, yaw, 0}, .emit = 1.0, .local = true});
}

// ------------------------------------------------------------------ Messenger Sent-Photo Card (Fake Waiting Shed Proof!)
inline N gcPhotoCard(vec3 at, double yaw = 0, double w = 0.96, double h = 0.42) {
  Tex t = tex(680, 300, [](Canvas& c) {
    c.clearRect(0, 0, 680, 300);
    c.fillStyle("#22181d"); c.beginPath(); c.roundRect(8, 8, 664, 284, 26); c.fill();
    c.fillStyle("#1877f2"); c.beginPath(); c.roundRect(18, 18, 644, 264, 20); c.fill();
    c.fillStyle("#ffffff"); c.font("ArchivoBlack-Regular", 26); c.textAlign("left");
    c.fillText("RENZ sent a photo", 38, 56);
    c.fillStyle("#ffdf4d"); c.textAlign("right");
    c.fillText("WAITING SHED", 642, 56);
    // Mini cartoon waiting shed photo thumbnail inside!
    c.fillStyle("#9fd0f5"); c.beginPath(); c.roundRect(36, 72, 608, 188, 14); c.fill();
    c.fillStyle("#6a737d"); c.fillRect(36, 206, 608, 54);          // road
    c.fillStyle("#e8cf58"); c.fillRect(36, 198, 608, 10);          // yellow curb
    c.fillStyle("#2f68a8"); c.fillRect(150, 96, 380, 32);          // waiting shed roof
    c.fillStyle("#ffffff"); c.font("Anton-Regular", 22); c.textAlign("center");
    c.fillText("WAITING SHED", 340, 120);
    c.fillStyle("#3d4552"); c.fillRect(172, 128, 16, 74); c.fillRect(492, 128, 16, 74);
    c.fillStyle("#e6a23c"); c.fillRect(216, 174, 248, 22);         // bench
    // Subtle 2nd-watch clue: old camera date stamp ("NOV 2024") in bottom-right corner!
    c.fillStyle("rgba(34,24,29,0.74)"); c.beginPath(); c.roundRect(472, 224, 158, 28, 7); c.fill();
    c.fillStyle("#ffd84a"); c.font("BarlowCondensed-ExtraBold", 20); c.textAlign("center");
    c.fillText("NOV 12, 2024", 551, 245);
  });
  return decal(t, w, h, at, {.rot = {0, yaw, 0}, .emit = 1.0, .local = true});
}

}  // namespace ph
