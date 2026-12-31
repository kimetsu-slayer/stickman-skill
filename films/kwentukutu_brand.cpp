// Custom High-Res 3D Source Renders for Kwentukutu (@kwentukutu) Facebook Launch Kit:
//   1. profile_trio    — Anthology Cast Trio (Kuya + Claire + Marco) expressive comedy close-up for 1080x1080 Profile Photo
//   2. cover_ensemble  — Full Pinoy Cast outside Aling Nena's Sari-Sari Store + "CUBAO - QUIAPO" Jeepney for 1640x624 Cover
//   3. thumb_marco     — Clean caption-free full-res Marco smug/wink in golden classroom for Ep1 Thumbnail top half
//   4. thumb_claire    — Clean caption-free full-res Claire >< squinting + open backpack gag for Ep1 Thumbnail bottom half
#include "kit.h"
#include "../assets_ph/pinoy_cast.h"
#include "../assets_ph/pinoy_props.h"
#include "../assets_ph/pinoy_school.h"
#include "../assets_ph/pinoy_street.h"
#include "../assets_ph/pinoy_vehicles.h"

using namespace rk;

namespace {

// 1. Profile Photo Source: Expressive 3-character Pinoy comedy trio against sunny blue/warm backdrop!
std::shared_ptr<World> profileTrioShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.42, 0.86, -0.68});
  breathe(*w, {.place = "city"});

  // Clean vibrant studio-sunny sky & teal backdrop wall behind trio so faces POP at 40px icon size!
  Mat bg = surf("#2a8fa8", {.pattern = Pat::Paint, .rough = 0.9});
  Mat floor = surf("#f2c249", {.pattern = Pat::Paint, .rough = 0.85});
  N set = group();
  set->add(box({12, 0.2, 12}, {0, -0.1, 0}, floor));
  set->add(box({12, 8.0, 0.2}, {0, 4.0, 3.2}, bg));
  w->add(bake(set));

  // Trio tightly clustered shoulder-to-shoulder: Kuya (laughing/smug), Claire (happy/shocked), Marco (wink!)
  auto kuya   = ph::actor(*w, ph::profile("kuya", ph::Outfit::DriverTee), {.at = {-0.54, 0, 0.25}, .base = PI - 0.15});
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.0, 0, 0.0}, .base = PI});
  auto marco  = ph::actor(*w, ph::profile("marco"), {.at = {0.54, 0, 0.25}, .base = PI + 0.15});

  kuya->key({.t = 0, .dur = 0, .face = "laugh", .pose = "relaxed", .yaw = -0.25, .tilt = -6}).live(*w);
  claire->key({.t = 0, .dur = 0, .face = "shock", .pose = "armsUp", .yaw = 0.0, .tilt = 3}).live(*w);
  marco->key({.t = 0, .dur = 0, .face = "wink", .pose = "handOnHip", .yaw = 0.25, .tilt = 6}).live(*w);

  w->nearShadow = {{0, 0.8, 0.1}, 8};
  // Slightly wider so all 3 faces (Marco, Claire, Kuya) fit 100% inside Facebook's circular avatar crop!
  w->camera = cameraPath({
    {.t = 0, .p = {0.0, 1.56, -2.75}, .look = vec3{0.0, 1.48, 0.15}, .fov = 58}
  });
  return w;
}

// 2. Cover Photo Source: Full Pinoy Anthology Cast outside Aling Nena's Sari-Sari Store + "CUBAO - QUIAPO" Jeepney!
std::shared_ptr<World> coverEnsembleShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.48, 0.84, -0.65});
  breathe(*w, {.place = "city"});
  w->add(ph::pinoyStreet(*w, false));

  // Jeepney parked cleanly on the right road lane showing its silver nose & "CUBAO - QUIAPO" sign!
  auto jeep = w->keep(ph::jeepney("#d93c34", "#f4c438", "CUBAO - QUIAPO"));
  jeep->node->pos = {-3.15, 0, 1.65};
  w->add(jeep->node);

  // Full Pinoy Anthology Cast standing on left & right of center (leaving room for centered FB circle & upper logo!)
  auto tatay  = ph::actor(*w, ph::profile("tatay"), {.at = {2.35, WALK_Y, 5.25}, .base = PI - 0.2});
  auto nanay  = ph::actor(*w, ph::profile("nanay"), {.at = {1.50, WALK_Y, 5.30}, .base = PI - 0.1});
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.65, WALK_Y, 5.20}, .base = PI - 0.05});
  auto marco  = ph::actor(*w, ph::profile("marco"), {.at = {-0.65, WALK_Y, 5.20}, .base = PI + 0.05});
  auto kuya   = ph::actor(*w, ph::profile("kuya", ph::Outfit::DriverTee), {.at = {-1.55, WALK_Y, 5.25}, .base = PI + 0.15});

  tatay->key({.t = 0, .dur = 0, .face = "happy", .pose = "relaxed", .yaw = -0.2}).live(*w);
  nanay->key({.t = 0, .dur = 0, .face = "laugh", .pose = "wave", .yaw = -0.1}).live(*w);
  claire->key({.t = 0, .dur = 0, .face = "cheerful", .pose = "handOnHip", .yaw = 0.1}).live(*w);
  marco->key({.t = 0, .dur = 0, .face = "wink", .pose = "strut", .yaw = -0.1}).live(*w);
  kuya->key({.t = 0, .dur = 0, .face = "smug", .pose = "hipsHands", .yaw = 0.2}).live(*w);

  w->nearShadow = {{0, 0.8, 4.2}, 18};
  // Tighter horizontal band so the full cast + Sari-Sari Store + Jeepney look big & crisp in 1640x624 Cover Photo!
  w->camera = cameraPath({
    {.t = 0, .p = {-0.15, 1.62, -2.95}, .look = vec3{-0.10, 1.68, 4.9}, .fov = 72}
  });
  return w;
}

// 3. Episode 1 Thumbnail Top Half: Marco's Smug Golden Delulu Close-Up (caption-free!)
std::shared_ptr<World> thumbMarcoShot() {
  auto w = std::make_shared<World>("golden");
  w->sun({-0.8, 0.45, 0.25});
  w->look.face.cast = "#f8e8d0";
  breathe(*w, {.place = "room"});
  w->add(ph::schoolClassroom(*w));

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.35, 0, -2.25}, .base = 0.10});
  marco->key({.t = 0, .dur = 0, .face = "wink", .pose = "handOnHip", .yaw = 0.18, .tilt = 6, .wind = 0.6}).live(*w);

  w->nearShadow = {{0, 0.8, -2.2}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.12, 1.54, -0.55}, .look = vec3{-0.32, 1.50, -2.25}, .fov = 56}
  });
  return w;
}

// 4. Episode 1 Thumbnail Bottom Half: Claire's Reality Reveal (squinting >< + open backpack w/ yellow pad!)
std::shared_ptr<World> thumbClaireShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({-0.65, 0.78, 0.35});
  w->look.face.cast = "#f8ecd8";
  breathe(*w, {.place = "city"});
  w->add(ph::schoolHallway(*w));

  w->add(ph::openBackpack({-0.18, 0.72, -1.88}, 0.28, "#34507a"));
  auto slipPad = ph::yellowPad({-0.06, 0.96, -1.78}, 0.25, "FILIPINO 10");
  slipPad->rot = euler(1.55, 0.25, -0.65);
  w->add(slipPad);

  auto marco  = ph::actor(*w, ph::profile("marco"), {.at = {-0.46, 0, -1.72}, .base = 0.45});
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.46, 0, -1.82}, .base = -0.3});
  marco->key({.t = 0, .dur = 0, .face = "smug", .pose = "strut", .yaw = 0.55}).live(*w);
  claire->key({.t = 0, .dur = 0, .face = "wince", .pose = "armsUp", .yaw = -0.45, .sweat = 0.9}).live(*w);

  w->nearShadow = {{0, 0.8, -1.7}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {0.02, 1.44, 1.35}, .look = vec3{0.02, 1.34, -1.75}, .fov = 60}
  });
  return w;
}

}  // namespace

RK_SCENE(kwentukutu_brand) {
  return joinShots({
    {"profile_trio",   1.0, profileTrioShot},
    {"cover_ensemble", 1.0, coverEnsembleShot},
    {"thumb_marco",    1.0, thumbMarcoShot},
    {"thumb_claire",   1.0, thumbClaireShot},
  });
}
