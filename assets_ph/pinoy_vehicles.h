// Reusable Pinoy Vehicles Library for Stickman Stories PH:
//   Iconic Philippine Jeepney in real 3D OpenGL with stainless steel hood, painted racing stripes,
//   route signboard decal, chrome bumper, headlights, roof rack, and live spinning wheels!
#pragma once

#include <cmath>
#include <memory>
#include <string>
#include <vector>

#include "kit.h"

namespace ph {

using namespace rk;

struct Jeepney {
  N node;                  // root node (nose along local +x, wheels sit on y = 0)
  N body;                  // sprung body (subtle bounce when driving!)
  std::vector<N> wheels;   // 4 wheel nodes that spin with roll(dist)

  void roll(double dist, double t = 0) {
    const double R = 0.36;
    quat q = euler(0, 0, -dist / R);
    for (auto& wh : wheels) wh->rot = q;
    if (body) body->pos.y = 0.012 * std::sin(t * 14.0);
  }
};

// Build an iconic 3D Philippine Jeepney!
// Origin: ground (y = 0) at wheelbase center, nose pointing along +x.
inline std::shared_ptr<Jeepney> jeepney(const std::string& bodyCol = "#d93c34",
                                        const std::string& stripeCol = "#f4c438",
                                        const std::string& route = "CUBAO - QUIAPO") {
  auto j = std::make_shared<Jeepney>();
  j->node = group();
  j->node->dynamic = true;
  j->body = group();
  j->body->dynamic = true;
  j->node->add(j->body);

  Mat paint   = surf(bodyCol, {.pattern = Pat::Paint, .rough = 0.34, .local = true, .env = 0.14});
  Mat stripe  = surf(stripeCol, {.pattern = Pat::Paint, .rough = 0.36, .local = true});
  Mat accent  = surf("#245294", {.pattern = Pat::Paint, .rough = 0.36, .local = true});
  // Gleaming silver stainless steel (low sky env reflection so it stays bright silver, never dark blue!)
  Mat chrome  = surf("#e3e7ec", {.pattern = Pat::Metal, .rough = 0.30, .metal = 0.28, .local = true, .env = 0.16});
  Mat roofMat = surf("#f2eee4", {.pattern = Pat::Paint, .rough = 0.45, .local = true});
  Mat darkInt = surf("#2a262c", {.pattern = Pat::Paint, .rough = 0.88, .local = true});
  Mat benchM  = surf("#8c2d2a", {.pattern = Pat::Leather, .rough = 0.65, .local = true});
  Mat glass   = surf("#9fc4dc", {.pattern = Pat::None, .rough = 0.12, .local = true, .env = 0.55, .opacity = 0.52, .blend = Blend::Alpha});
  Mat headlight = surf("#fff4c8", {.emit = 0.85, .local = true});
  Mat taillight = surf("#e82b2b", {.emit = 0.75, .local = true});

  N b = j->body;

  // 1. Classic long stainless-steel Jeepney nose / engine hood (+x = front: x = +1.05 .. +2.55)
  b->add(box({1.45, 0.72, 1.38}, {1.78, 0.92, 0}, chrome, {.r = 0.08}));
  // Painted hood center racing stripe + chrome side louvers
  b->add(box({1.35, 0.04, 0.42}, {1.76, 1.29, 0}, paint, {.r = 0.015}));
  b->add(box({1.35, 0.045, 0.14}, {1.76, 1.30, 0}, stripe, {.r = 0.01}));
  // Iconic chrome front bumper + radiator grille bars + round twin headlights + hood horse finial!
  b->add(box({0.18, 0.24, 1.88}, {2.58, 0.46, 0}, chrome, {.r = 0.04}));
  for (int i = -3; i <= 3; i++) {
    b->add(box({0.06, 0.48, 0.05}, {2.52, 0.88, i * 0.14}, darkInt));
  }
  for (double sz : {-0.54, 0.54}) {
    b->add(mesh(cylinderGeo(0.11, 0.11, 0.08, 18), chrome, {2.50, 0.88, sz}, euler(0, 0, PI / 2)));
    b->add(mesh(cylinderGeo(0.085, 0.085, 0.05, 16), headlight, {2.53, 0.88, sz}, euler(0, 0, PI / 2)));
    // Flared Jeepney front mudguard fenders
    b->add(box({0.95, 0.12, 0.30}, {1.62, 0.82, sz * 1.48}, paint, {.r = 0.03}));
    b->add(box({0.14, 0.32, 0.28}, {2.08, 0.68, sz * 1.48}, paint, {.r = 0.02}));
  }
  // Mini chrome hood ornament trio (classic Pinoy jeepney horses!)
  for (double sz : {-0.18, 0.0, 0.18}) {
    b->add(box({0.12, 0.10, 0.03}, {2.32, 1.34, sz}, chrome, {.r = 0.01}));
  }

  // 2. Main passenger cabin lower body (x = -2.35 .. +1.08, y = 0.46 .. 1.32)
  b->add(box({3.45, 0.16, 1.84}, {-0.64, 0.50, 0}, darkInt));                  // floor pan
  b->add(box({3.45, 0.82, 0.12}, {-0.64, 0.94, 0.86}, paint, {.r = 0.03}));    // right wall
  b->add(box({3.45, 0.82, 0.12}, {-0.64, 0.94, -0.86}, paint, {.r = 0.03}));   // left wall
  // Vibrant Pinoy side racing stripes (yellow + blue + chrome beltline!)
  for (double sz : {-0.925, 0.925}) {
    b->add(box({3.38, 0.16, 0.025}, {-0.64, 0.96, sz}, stripe));
    b->add(box({3.38, 0.08, 0.028}, {-0.64, 0.82, sz}, accent));
    b->add(box({3.42, 0.05, 0.035}, {-0.64, 1.30, sz}, chrome));
  }
  // Interior long parallel passenger benches + rear stepboard
  for (double sz : {-0.64, 0.64}) {
    b->add(box({2.65, 0.10, 0.36}, {-0.92, 0.78, sz}, benchM, {.r = 0.02}));
  }
  b->add(box({0.26, 0.06, 1.30}, {-2.46, 0.34, 0}, chrome, {.r = 0.01}));      // rear boarding step

  // 3. Windshield, upper pillars, open passenger windows & iconic extended Jeepney roof!
  b->add(box({0.06, 0.72, 1.66}, {1.06, 1.68, 0}, glass, {.rot = {0, 0, 0.14}}));
  for (double px : {-2.32, -1.25, -0.15, 1.02}) {
    for (double sz : {-0.86, 0.86}) {
      b->add(box({0.09, 0.84, 0.09}, {px, 1.72, sz}, chrome, {.r = 0.015}));
    }
  }
  // Roof canopy + front sun visor eyebrow + chrome roof rack rails
  b->add(box({3.75, 0.14, 1.92}, {-0.52, 2.16, 0}, roofMat, {.r = 0.04}));
  b->add(box({0.46, 0.07, 1.88}, {1.38, 2.08, 0}, paint, {.r = 0.02, .rot = {0, 0, -0.22}}));  // visor!
  for (double sz : {-0.76, 0.76}) {
    b->add(bar({-2.20, 2.34, sz}, {0.95, 2.34, sz}, 0.032, chrome, true));
    for (double px : {-2.0, -0.6, 0.8}) b->add(bar({px, 2.22, sz}, {px, 2.34, sz}, 0.028, chrome, true));
  }
  // Overhead passenger grab bar inside + rear taillights
  b->add(bar({-2.20, 1.98, 0}, {0.75, 1.98, 0}, 0.03, chrome, true));
  for (double sz : {-0.74, 0.74}) {
    b->add(box({0.06, 0.14, 0.18}, {-2.36, 0.86, sz}, taillight, {.r = 0.015}));
  }

  // 4. Iconic Pinoy Route Signboard Decal on front roof header & windshield placard!
  Tex routeTex = tex(384, 88, [route](Canvas& c) {
    c.fillStyle("#f8f3e4"); c.fillRect(0, 0, 384, 88);
    c.strokeStyle("#d63830"); c.lineWidth(8); c.strokeRect(4, 4, 376, 80);
    c.fillStyle("#1e315c"); c.font("Anton-Regular", 38); c.textAlign("center");
    c.fillText(route, 192, 58);
  });
  // Top header route sign (facing +x) + lower windshield placard
  b->add(decal(routeTex, 1.24, 0.24, {1.36, 2.18, 0}, {.rot = {0, PI / 2, 0}, .emit = 0.22, .local = true}));
  b->add(decal(routeTex, 0.72, 0.17, {1.12, 1.48, 0.34}, {.rot = {0, PI / 2, 0}, .emit = 0.18, .local = true}));

  // 5. Four 3D wheels with chrome hubcaps (dynamic for live spinning!)
  Mat tire = surf("#25272d", {.pattern = Pat::Paint, .rough = 0.86, .local = true});
  const vec3 wheelPos[4] = {{1.55, 0.36, 0.90}, {1.55, 0.36, -0.90}, {-1.38, 0.36, 0.90}, {-1.38, 0.36, -0.90}};
  for (int i = 0; i < 4; i++) {
    N wh = group();
    wh->pos = wheelPos[i];
    wh->dynamic = true;
    wh->add(mesh(cylinderGeo(0.36, 0.36, 0.24, 24), tire, {0, 0, 0}, euler(PI / 2, 0, 0)));
    wh->add(mesh(cylinderGeo(0.20, 0.20, 0.26, 18), chrome, {0, 0, 0}, euler(PI / 2, 0, 0)));
    wh->add(mesh(cylinderGeo(0.08, 0.08, 0.28, 12), paint, {0, 0, 0}, euler(PI / 2, 0, 0)));
    j->node->add(wh);
    j->wheels.push_back(wh);
  }

  return j;
}

}  // namespace ph
