// Visual Showcase of ALL Reusable Pinoy 3D Sets, Vehicles & Props (assets_ph/)
#include "kit.h"
#include "../assets_ph/pinoy_cast.h"
#include "../assets_ph/pinoy_props.h"
#include "../assets_ph/pinoy_school.h"
#include "../assets_ph/pinoy_rooms.h"
#include "../assets_ph/pinoy_vehicles.h"
#include "../assets_ph/pinoy_street.h"

using namespace rk;

namespace {

// Shot 1: PH School Corridor / Hallway (golden uwian sun!)
std::shared_ptr<World> hallwayShot() {
  auto w = std::make_shared<World>("golden");
  w->sun({-0.75, 0.42, 0.35});
  w->look.face.cast = "#f6e4cc";  // keep faces bright under corridor roof
  breathe(*w, {.place = "city", .time = "golden"});
  w->add(ph::schoolHallway(*w));

  auto marco  = ph::actor(*w, ph::profile("marco"), {.at = {-0.45, 0, -1.6}, .base = 0.25});
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.52, 0, -2.0}, .base = -0.35});
  marco->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .yaw = 0.35}).live(*w);
  claire->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed", .yaw = -0.35}).live(*w);

  w->nearShadow = {{0, 0.8, -2.0}, 14};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.25, 1.42, 2.35}, .look = vec3{0.05, 1.32, -3.5}, .fov = 68, .creep = 0.08}
  });
  return w;
}

// Shot 2: PH Classroom (chalkboard, armchairs, yellow pad, spinning wall electric fan)
std::shared_ptr<World> classroomShot() {
  auto w = std::make_shared<World>("office");
  w->sun({-0.7, 0.55, 0.3});
  breathe(*w, {.place = "room"});
  w->add(ph::schoolClassroom(*w));

  auto marco  = ph::actor(*w, ph::profile("marco"), {.at = {-0.75, 0, -2.2}, .base = 0.25});
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.55, 0, -2.1}, .base = -0.30});
  marco->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "relaxed", .yaw = 0.3}).live(*w);
  claire->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .yaw = -0.3}).live(*w);

  w->nearShadow = {{0, 0.8, -2.0}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {0.15, 1.48, 1.45}, .look = vec3{-0.05, 1.38, -3.0}, .fov = 68, .creep = 0.06}
  });
  return w;
}

// Shot 3: Rainy PH Waiting Shed (with shelter, warm overhead bulb, & open Pinoy payong!)
std::shared_ptr<World> shedRainShot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f4dcc0";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.4});
  w->add(ph::waitingShed(*w, true));
  // Open Pinoy umbrella held comfortably above Marco's head on his outer side!
  w->add(ph::umbrella({-1.02, WALK_Y + 1.24, 1.72}, 0.2, "#2a5b9c", true));
  w->add(ph::backpack({1.35, WALK_Y, 2.25}, -0.3, "#36507a"));

  auto marco  = ph::actor(*w, ph::profile("marco"), {.at = {-0.58, WALK_Y, 1.75}, .base = PI + 0.2});
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.55, WALK_Y, 1.85}, .base = PI - 0.25});
  marco->key({.t = 0, .dur = 0, .face = "nervous", .pose = "relaxed", .yaw = -0.35, .gripR = vec3{-1.02, WALK_Y + 1.32, 1.72}}).live(*w);
  claire->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = 0.35}).live(*w);

  w->nearShadow = {{0, 0.8, 1.8}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {0.15, 1.42, -2.55}, .look = vec3{0.0, 1.38, 1.8}, .fov = 66, .creep = 0.06}
  });
  return w;
}

// Shot 4: Pinoy Sala / Dining Room (Nanay & Tatay, checkered table, monobloc chairs, spinning fan)
std::shared_ptr<World> salaShot() {
  auto w = std::make_shared<World>("roomNight");
  w->look.face.cast = "#f8e2c4";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoySala(*w));

  auto nanay = ph::actor(*w, ph::profile("nanay"), {.at = {-0.52, 0, -0.45}, .base = 0.25});
  auto tatay = ph::actor(*w, ph::profile("tatay"), {.at = {0.58, 0, -0.45}, .base = -0.25});
  nanay->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .yaw = 0.25}).live(*w);
  tatay->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = -0.25}).live(*w);

  w->nearShadow = {{0, 0.8, 0}, 10};
  w->camera = cameraPath({
    {.t = 0, .p = {0.12, 1.52, 3.15}, .look = vec3{-0.05, 1.25, -0.6}, .fov = 66, .creep = 0.06}
  });
  return w;
}

// Shot 5: Pinoy Student Bedroom (night desk lamp, yellow pad, lit phone, bed, spinning stand fan)
std::shared_ptr<World> bedroomShot() {
  auto w = std::make_shared<World>("roomNight");
  w->look.face.cast = "#f6e0c2";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoyBedroom(*w));

  auto marco = ph::actor(*w, ph::profile("marco", ph::Outfit::PambahaySando), {.at = {0.32, 0, -0.75}, .base = -0.35});
  marco->key({.t = 0, .dur = 0, .face = "tired", .pose = "relaxed", .gaze = vec2{0.35, 0.4}, .yaw = 0.2}).live(*w);

  w->nearShadow = {{0, 0.8, -1.0}, 10};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.25, 1.48, 2.35}, .look = vec3{0.15, 1.18, -1.2}, .fov = 68, .creep = 0.06}
  });
  return w;
}

// Shot 6: Pinoy Barangay Street + Aling Nena's Sari-Sari Store + Driving 3D Jeepney!
std::shared_ptr<World> streetJeepShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.48, 0.84, -0.65});
  breathe(*w, {.place = "city"});
  w->add(ph::pinoyStreet(*w, false));

  // Our iconic 3D Pinoy Jeepney rolling down the street cleanly framed in 3/4 view!
  auto jeep = w->keep(ph::jeepney("#d93c34", "#f4c438", "CUBAO - QUIAPO"));
  w->add(jeep->node);
  w->tick([jeep](double t, World&) {
    double x = -1.6 + t * 2.2;
    jeep->node->pos = {x, 0, 1.45};
    jeep->roll(x, t);
  });

  // Kuya (DriverTee + Good Morning towel) standing outside Aling Nena's Sari-Sari Store
  auto kuya = ph::actor(*w, ph::profile("kuya", ph::Outfit::DriverTee), {.at = {-1.15, WALK_Y, 5.45}, .base = PI});
  kuya->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .yaw = 0.25}).live(*w);

  w->nearShadow = {{0, 0.8, 3.8}, 18};
  w->camera = cameraPath({
    {.t = 0, .p = {3.85, 1.68, -4.45}, .look = vec3{-0.35, 1.45, 3.2}, .fov = 66, .creep = 0.06}
  });
  return w;
}

// Shot 7: Episode 2 New Custom Pinoy Props + Daytime Bedroom Variant Showcase
std::shared_ptr<World> ep002PropsShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.82, 0.55});
  w->look.face.cast = "#f8ecd8";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoyBedroomStyled(*w, "#c7d6c2", "#3b6b5d", true, false, "DEC"));
  w->add(ph::electricFan(*w, {0.42, 0, -1.15}, -0.45, false, "#3e92d6", false));

  // New Episode 2 Pinoy Props laid out cleanly for full-res visual inspection!
  w->add(ph::alarmPhone({-0.45, 0.62, -1.45}, 0.25, -0.35, "12:56"));
  w->add(ph::pinoyMealPlate({1.02, 0.785, -1.48}, 0.08));
  w->add(ph::patisBottle({1.36, 0.785, -1.45}, -0.25));
  w->add(ph::timba({-0.45, 0, -0.45}, "#d94b3e"));
  w->add(ph::tabo({-0.12, 0.0, -0.28}, 0.4, "#3498e0"));
  w->add(ph::bathTowel({-1.15, 0.60, -0.65}, 0.15, "#f4efe2", "#3a78b8"));

  // Crisp glowing UI cards (Hook Banner + GC Voice Note Bubble + Sent Photo Card)
  w->add(ph::hookBannerCard("YUNG BARKADA MONG", "\"OTW NA\" DAW!", {0.15, 2.28, -0.65}, 0, 1.38, 0.38));
  w->add(ph::gcBubbleCard("MARCO", "M", "#2f8254", "\"OTW na bro! Traffic!\"", true, {0.15, 1.84, -0.65}, 0, 1.42, 0.44));
  w->add(ph::gcPhotoCard({0.15, 1.30, -0.65}, 0, 1.18, 0.52));

  w->nearShadow = {{0, 0.8, -1.0}, 10};
  w->camera = cameraPath({
    {.t = 0, .p = {0.15, 1.38, 2.15}, .look = vec3{0.15, 1.28, -0.95}, .fov = 66, .creep = 0.0}
  });
  return w;
}

}  // namespace

RK_SCENE(pinoy_sets_sheet) {
  return joinShots({
    {"hallway",    2.0, hallwayShot},
    {"classroom",  2.0, classroomShot},
    {"shed_rain",  2.0, shedRainShot},
    {"sala",       2.0, salaShot},
    {"bedroom",    2.0, bedroomShot},
    {"street_jeep", 2.0, streetJeepShot},
    {"ep002_props", 2.0, ep002PropsShot},
  });
}
