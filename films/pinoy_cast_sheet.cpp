// Visual Cast & Outfit Showcase for Stickman Stories PH (assets_ph/pinoy_cast.h)
#include "kit.h"
#include "../assets_ph/pinoy_cast.h"
#include "../assets_ph/pinoy_props.h"

using namespace rk;

namespace {

std::shared_ptr<World> makeStage() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.42, 0.88, -0.68});
  breathe(*w, {.place = "city"});
  w->add(cityStreet());
  w->nearShadow = {{9.5, 0.5, 6.8}, 14};
  return w;
}

// Shot 1: Marco (SchoolBoy) & Claire (SchoolGirl) — default youth pair
std::shared_ptr<World> youthShot() {
  auto w = makeStage();
  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {8.85, WALK_Y, 6.9}, .base = PI});
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {10.05, WALK_Y, 6.9}, .base = PI});

  marco->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = 0.15})
        .key({.t = 0.8, .dur = 0.25, .face = "happy", .yaw = -0.35, .gaze = vec2{-0.3, 0}, .blink = true})
        .live(*w);
  claire->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed", .yaw = -0.15})
         .key({.t = 0.9, .dur = 0.25, .face = "content", .yaw = 0.35, .gaze = vec2{0.3, 0}, .blink = true})
         .live(*w);

  w->camera = cameraPath({
    {.t = 0, .p = {9.45, 1.32, 3.65}, .look = vec3{9.45, 1.24, 6.9}, .fov = 62, .creep = 0.08}
  });
  return w;
}

// Shot 2: Kuya (DriverTee + towel), Nanay (DasterApron), Tatay (PoloBarong)
std::shared_ptr<World> familyShot() {
  auto w = makeStage();
  auto kuya  = ph::actor(*w, ph::profile("kuya", ph::Outfit::DriverTee), {.at = {8.35, WALK_Y, 6.9}, .base = PI});
  auto nanay = ph::actor(*w, ph::profile("nanay"), {.at = {9.45, WALK_Y, 6.9}, .base = PI});
  auto tatay = ph::actor(*w, ph::profile("tatay"), {.at = {10.55, WALK_Y, 6.9}, .base = PI});

  kuya->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .yaw = 0.15}).live(*w);
  nanay->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .yaw = 0.0}).live(*w);
  tatay->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = -0.15}).live(*w);

  w->camera = cameraPath({
    {.t = 0, .p = {9.45, 1.30, 2.85}, .look = vec3{9.45, 1.20, 6.9}, .fov = 66, .creep = 0.06}
  });
  return w;
}

// Shot 3: Modular Outfit Swap — Marco (Hoodie + glasses), Claire (CasualTee), Kuya (PambahaySando)
std::shared_ptr<World> outfitsShot() {
  auto w = makeStage();
  auto marco  = ph::actor(*w, ph::profile("marco", ph::Outfit::Hoodie, "#345b52", std::nullopt, true), {.at = {8.35, WALK_Y, 6.9}, .base = PI});
  auto claire = ph::actor(*w, ph::profile("claire", ph::Outfit::CasualTee, "#c76158"), {.at = {9.45, WALK_Y, 6.9}, .base = PI});
  auto kuya   = ph::actor(*w, ph::profile("kuya", ph::Outfit::PambahaySando), {.at = {10.55, WALK_Y, 6.9}, .base = PI});

  marco->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed", .yaw = 0.2}).live(*w);
  claire->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = 0.0}).live(*w);
  kuya->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .yaw = -0.2}).live(*w);

  w->camera = cameraPath({
    {.t = 0, .p = {9.45, 1.30, 2.85}, .look = vec3{9.45, 1.20, 6.9}, .fov = 66, .creep = 0.06}
  });
  return w;
}

// Shot 4: Close-up Expression, Turn, Sweat & Lip-Sync Test (Marco & Claire)
std::shared_ptr<World> actingShot() {
  auto w = makeStage();
  auto marco  = ph::actor(*w, ph::profile("marco"), {.at = {9.00, WALK_Y, 6.9}, .base = PI});
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {9.85, WALK_Y, 6.9}, .base = PI});

  marco->key({.t = 0.0, .dur = 0, .face = "cheerful", .pose = "relaxed", .yaw = 0.42})
        .key({.t = 0.6, .dur = 0.16, .face = "nervous", .gaze = vec2{0.6, 0}, .yaw = 0.52, .sweat = 0.85, .talk = "calm"})
        .key({.t = 1.3, .dur = 0.14, .face = "surprised", .yaw = -0.35, .pop = 0.8, .talk = "off"})
        .live(*w);
  claire->key({.t = 0.0, .dur = 0, .face = "happy", .pose = "relaxed", .yaw = -0.40})
         .key({.t = 0.7, .dur = 0.18, .face = "suspicious", .gaze = vec2{-0.6, 0}, .yaw = -0.50})
         .key({.t = 1.3, .dur = 0.14, .face = "shock", .yaw = 0.25, .pop = 0.9})
         .live(*w);

  w->camera = cameraPath({
    {.t = 0, .p = {9.42, 1.44, 4.15}, .look = vec3{9.42, 1.38, 6.9}, .fov = 58, .creep = 0.05}
  });
  return w;
}

// Shot 5: 3D Planted-Foot Walk Cycle Test (Marco & Claire walking together)
std::shared_ptr<World> walkShot() {
  auto w = makeStage();
  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {7.6, WALK_Y, 6.7}, .base = PI, .turn = 1});
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {8.4, WALK_Y, 7.2}, .base = PI, .turn = 1});

  marco->key({.t = -0.5, .dur = 0, .face = "content", .pose = "relaxed"})
        .key({.t = 0.0, .dur = 2.0, .at = vec3{10.2, WALK_Y, 6.7}, .walk = 1})
        .live(*w);
  claire->key({.t = -0.5, .dur = 0, .face = "cheerful", .pose = "relaxed"})
         .key({.t = 0.0, .dur = 2.0, .at = vec3{11.0, WALK_Y, 7.2}, .walk = 1})
         .live(*w);

  w->camera = cameraPath({
    {.t = 0, .p = {9.4, 1.35, 3.0}, .look = vec3{9.3, 1.20, 6.9}, .fov = 66, .creep = 0.08}
  });
  return w;
}

// Shot 6: New Reusable Classmates (Paolo & Bea) + Open Backpack + Fallen Yellow Pad
std::shared_ptr<World> classmatesShot() {
  auto w = makeStage();
  auto paolo = ph::actor(*w, ph::profile("paolo"), {.at = {8.85, WALK_Y, 6.9}, .base = PI});
  auto bea   = ph::actor(*w, ph::profile("bea"), {.at = {10.05, WALK_Y, 6.9}, .base = PI});
  paolo->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed", .yaw = 0.2}).live(*w);
  bea->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .yaw = -0.25}).live(*w);
  w->add(ph::openBackpack({9.45, WALK_Y, 6.55}, PI, "#34507a"));
  w->add(ph::fallenYellowPad({9.45, WALK_Y + 0.005, 5.95}, 0.2));

  w->camera = cameraPath({
    {.t = 0, .p = {9.45, 1.32, 3.65}, .look = vec3{9.45, 1.18, 6.8}, .fov = 62, .creep = 0.05}
  });
  return w;
}

}  // namespace

RK_SCENE(pinoy_cast_sheet) {
  return joinShots({
    {"youth",      2.0, youthShot},
    {"family",     2.0, familyShot},
    {"outfits",    2.0, outfitsShot},
    {"acting",     2.0, actingShot},
    {"walk",       2.0, walkShot},
    {"classmates", 2.0, classmatesShot},
  });
}
