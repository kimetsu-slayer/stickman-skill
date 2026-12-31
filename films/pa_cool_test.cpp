#include "kit.h"
using namespace rk;

namespace {
// Sunny flower-shop pavement stretch (x = 8.2..11.8, z = 7.6) is completely free of trees/meters.
// Bench sits at x = 12.5, z = 6.5 — keep all cameras at x <= 11.6 when looking at z = 7.6 so bench never blocks Ivy!
constexpr double Z_WALK = 7.6;
constexpr double CAR_LANE_Z = 2.6;

struct Stage {
  std::shared_ptr<World> w;
  std::shared_ptr<Actor> leo, ivy;
};

Stage makeStage(vec3 leoAt, double leoBase, vec3 ivyAt, double ivyBase) {
  Stage s;
  s.w = std::make_shared<World>("taxiDay");
  World& w = *s.w;
  w.sun({0.6, 0.55, -0.65});
  breathe(w, {.place = "city", .time = "golden"});
  w.add(cityStreet());
  w.add(parked({
      {-2.0, 0, 4.35, 0, "#1f4fa8", "sedan"},
      {19.5, 0, 4.35, 0, "#8a1a26", "estate"},
  }));

  s.leo = w.keep(std::make_shared<Actor>("leo", ActorOpt{.at = leoAt, .base = leoBase}));
  s.ivy = w.keep(std::make_shared<Actor>("ivy", ActorOpt{.at = ivyAt, .base = ivyBase}));
  w.add(s.leo->node);
  w.add(s.ivy->node);
  w.nearShadow = {{10.2, 0.5, 6.2}, 16};
  return s;
}

// SHOT 1 (2.2s): Tighter mobile-friendly two-shot (3.4m) — Leo struts up to Ivy and slips on cool shades with sun glint!
std::shared_ptr<World> strutShot() {
  Stage s = makeStage({9.15, WALK_Y, Z_WALK}, PI + 0.5, {10.95, WALK_Y, Z_WALK + 0.06}, PI - 0.65);

  s.leo->key({.t = 0, .dur = 0, .face = "smug", .pose = "strut"});
  s.leo->key({.t = 0.001, .dur = 1.15, .ease = "linear", .at = vec3{9.95, WALK_Y, Z_WALK}, .walk = 1});
  s.leo->key({.t = 1.20, .dur = 0.16, .ease = "back", .pose = "pockets", .yaw = -0.35, .tilt = -4});
  s.leo->putOnShades(1.18, 0.68);
  s.leo->blink({0.55});
  s.leo->live(*s.w);

  s.ivy->key({.t = 0, .dur = 0, .face = "content", .pose = "handOnHip", .yaw = 0.45});
  s.ivy->key({.t = 0.95, .dur = 0.12, .face = "suspicious", .gaze = vec2{0.6, 0}, .tilt = 4});
  s.ivy->blink({0.42, 0.92});
  s.ivy->live(*s.w);

  s.w->camera = cameraPath({
      {.t = 0, .p = {9.92, 1.40, 4.00}, .look = vec3{10.18, 1.26, Z_WALK}, .fov = 68, .creep = 0.22},
  });
  return s.w;
}

// SHOT 2 (1.8s): Snappy close-up with constant physical acting -> handOnHip wink -> eye-leads-head snap -> shock!
std::shared_ptr<World> smugCloseShot() {
  Stage s = makeStage({9.95, WALK_Y, Z_WALK}, PI + 0.25, {11.35, WALK_Y, Z_WALK + 0.1}, PI - 0.65);

  s.leo->key({.t = 0, .dur = 0, .face = "smug", .pose = "pockets", .yaw = -0.25, .tilt = -3, .shades = 1.0});
  s.leo->key({.t = 0.28, .dur = 0.16, .ease = "back", .face = "wink", .pose = "handOnHip", .browR = 14, .tilt = 5, .shades = 1.25});
  s.leo->key({.t = 0.72, .dur = 0.14, .ease = "soft", .pose = "point", .yaw = -0.1, .tilt = -2});
  // Eye-leads-head snap toward oncoming car (-x = picture RIGHT)!
  s.leo->key({.t = 1.02, .dur = 0.08, .face = "spot", .gaze = vec2{0.95, 0.0}, .shades = 1.25});
  s.leo->key({.t = 1.10, .dur = 0.14, .ease = "back", .yaw = 0.90, .tilt = -5});
  s.leo->key({.t = 1.42, .dur = 0.08, .face = "shock", .pose = "armsUp", .pop = 1.0});
  s.leo->blink({0.25, 1.39});
  s.leo->live(*s.w);

  s.ivy->key({.t = 0, .dur = 0, .face = "suspicious", .pose = "handOnHip", .yaw = 0.5});
  s.ivy->live(*s.w);

  s.w->camera = cameraPath({
      {.t = 0, .p = {9.48, 1.44, 5.55}, .look = vec3{9.90, 1.28, Z_WALK}, .fov = 66, .creep = 0.16},
  });
  return s.w;
}

// SHOT 3 (1.45s): Tight pure-action car blast — red sports car rockets past lens, shockwave & dust slam straight into Leo (cuts cleanly at impact peak into RUINED!)
std::shared_ptr<World> carBlastShot() {
  Stage s = makeStage({9.95, WALK_Y, Z_WALK}, PI, {10.95, WALK_Y, Z_WALK + 0.06}, PI - 0.55);
  World& w = *s.w;

  auto racer = car({.type = "coupe", .col = "#d9482f", .plate = "FAST 99", .sport = true});
  w.add(racer->node);

  auto dust = w.keep(std::make_shared<DustTrail>(DustOpt{
      .path = [](double t) { return vec3{-1.0 + 15.0 * t, 0.0, CAR_LANE_Z}; },
      .from = 0.10,
      .to = 1.15,
      .size = 1.05,
      .amount = 0.85,
      .blown = 0.82,
  }));
  w.add(dust->node);

  const vec3 waveOrigin{9.8, 0.0, 3.3};
  auto wave = w.keep(std::make_shared<Shockwave>(ShockOpt{.at = waveOrigin, .start = 0.72, .speed = 32, .size = 20}));
  w.add(wave->node);

  const vec3 lensBase{13.8, 1.52, 4.25};  // Stays safely on kerb side (1.65m clear of CAR_LANE_Z=2.6 — car never clips camera!)
  auto bits = w.keep(std::make_shared<Debris>(DebrisOpt{
      .at = {9.9, 0.0, 5.4},
      .half = {6.5, 4.0},
      .papers = 24,
      .leaves = 34,
      .cups = 4,
      .lens = lensBase,
      .close = 4,
  }, *wave));
  w.add(bits->node);

  auto birds = pigeons({{8.9, WALK_Y, 6.4}, {9.5, WALK_Y, 6.0}, {10.3, WALK_Y, 6.5}}, 3);
  w.add(birds.node);

  const double hitLeo = wave->reaches({9.95, WALK_Y, Z_WALK});
  const double hitIvy = wave->reaches({10.95, WALK_Y, Z_WALK + 0.06});
  const Kick kick{.at = wave->reaches(lensBase), .power = 0.10};

  s.leo->key({.t = 0, .dur = 0, .face = "shock", .pose = "armsUp", .gaze = vec2{0.9, 0}, .yaw = 0.75, .shades = 1.25});
  s.leo->key({.t = hitLeo, .dur = 0.06, .face = "terror", .pop = 1.0, .shades = 0.0});
  s.leo->key({.t = hitLeo + 0.02, .dur = 0.12, .ease = "back", .pose = "armsUp", .tilt = -10, .lean = -12, .wind = 1.0});
  s.leo->live(w);

  s.ivy->key({.t = 0, .dur = 0, .face = "content", .pose = "handOnHip", .yaw = 0.45});
  s.ivy->key({.t = hitIvy, .dur = 0.08, .face = "surprised", .pose = "duck", .wind = 0.8, .pop = 0.5});
  s.ivy->live(w);

  w.tick([=](double t, World&) {
    double x = -1.0 + 15.0 * t;
    racer->put(x, 0.0, CAR_LANE_Z, 0.0);
    racer->roll(x);
    racer->spinBlur(Car::spinAt(15.0));
    racer->headlights(0.5);
    birds.put(t, 0.62);
  });
  w.lateTick([=](double t, World& q) {
    dust->show(t, q);
    wave->show(t, q);
    bits->show(t, q);
  });

  w.nearShadow = {{9.6, 0.5, 4.5}, 20};
  // Camera tracks car rushing past, then swings cleanly to x = 11.1 (CLEAR of the bench at x = 12.5!) right into the impact!
  w.camera = [=](double t, Camera& c) {
    double trackK = smoothstep(0.60, 1.32, t);
    vec3 p = mix(lensBase, vec3{11.1, 1.44, 3.85}, trackK) + kick(t);
    vec3 lookTarget = mix(vec3{7.2, 0.95, 3.2}, vec3{10.35, 1.26, Z_WALK}, trackK);
    c.pos = p;
    c.lookAt(lookTarget, kick.roll(t));
    c.fov = 72;
  };
  return s.w;
}

// SHOT 4 (2.65s): Seamless continuation from blast -> Leo slumps & shrinks in total humiliation while Ivy laughs & points!
std::shared_ptr<World> ruinedShot() {
  Stage s = makeStage({9.98, WALK_Y, Z_WALK}, PI + 0.3, {10.95, WALK_Y, Z_WALK + 0.04}, PI - 0.55);

  // Continues smoothly from the wind blast (zero action reset, arm cleanly inside frame!)
  s.leo->key({.t = 0, .dur = 0, .face = "wince", .pose = "brace", .tilt = -8, .lean = -8, .wind = 0.8});
  s.leo->key({.t = 0.32, .dur = 0.24, .ease = "soft", .pose = "slump", .tilt = 4, .lean = 3, .wind = 0.0});
  s.leo->key({.t = 0.42, .dur = 0.10, .face = "nervousPeak", .gaze = vec2{-0.75, 0.15}, .sweat = 1.0, .shake = 1.3});
  s.leo->key({.t = 1.55, .dur = 0.18, .ease = "back", .face = "dazed", .pose = "tuck", .tilt = 10, .lean = 8, .shake = 0.8});
  s.leo->blink({0.39, 1.52});
  s.leo->live(*s.w);

  s.ivy->key({.t = 0, .dur = 0, .face = "surprised", .pose = "duck", .yaw = 0.5});
  s.ivy->key({.t = 0.35, .dur = 0.16, .ease = "soft", .face = "grin", .pose = "relaxed", .gaze = vec2{0.6, 0.1}});
  s.ivy->key({.t = 0.72, .dur = 0.10, .ease = "back", .face = "laugh", .pose = "handOnHip", .tilt = 7, .pop = 0.5});
  s.ivy->key({.t = 1.35, .dur = 0.16, .ease = "back", .pose = "point", .tilt = -6, .lean = 5});
  s.ivy->key({.t = 1.95, .dur = 0.16, .ease = "soft", .pose = "handOnHip", .tilt = 8, .pop = 0.35});
  s.ivy->blink({0.32, 0.69});
  s.ivy->live(*s.w);

  s.w->camera = cameraPath({
      {.t = 0, .p = {10.42, 1.40, 4.30}, .look = vec3{10.46, 1.24, Z_WALK}, .fov = 68, .creep = 0.28},
  });
  return s.w;
}
}  // namespace

RK_SCENE(pa_cool_test) {
  Film f = joinShots({
      {"strut", 2.2, strutShot},
      {"smugClose", 1.8, smugCloseShot},
      {"carBlast", 1.45, carBlastShot},
      {"ruined", 2.65, ruinedShot},
  });

  // Crisp, snappy 0.35-0.65s Taglish caption rhythm (zero gaps, zero dead lingering!)
  f.captions = {
      {"Pa-cool", 0.0, 0.50},
      {"si Leo", 0.50, 1.00},
      {"sa harap", 1.00, 1.55},
      {"ni crush...", 1.55, 2.20},
      {"\"Chill lang,", 2.20, 2.75},
      {"pogi points", 2.75, 3.25},
      {"'to.\"", 3.25, 3.55},
      {"WAIT—", 3.55, 4.00},
      {"HOY!!", 4.00, 4.55},
      {"HUMINTO KA!!", 4.55, 5.45},
      {"WALA NA...", 5.45, 6.15},
      {"BASAG", 6.15, 6.75},
      {"ANG PORMA", 6.75, 7.35},
      {"NI LEO!", 7.35, 8.10},
  };
  return f;
}
