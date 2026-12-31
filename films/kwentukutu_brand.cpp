// Custom High-Res 3D Source Renders for Kwentukutu (@kwentukutu) Facebook Launch Kit:
//   1. profile_trio    — Anthology Cast Trio (Kuya + Claire + Marco) expressive comedy close-up for 1080x1080 Profile Photo
//   2. cover_ensemble  — Full Pinoy Cast outside Aling Nena's Sari-Sari Store + "CUBAO - QUIAPO" Jeepney for 1640x624 Cover
//   3. thumb_marco     — Clean caption-free full-res Marco smug/wink in golden classroom for Ep1 Thumbnail top half
//   4. thumb_claire    — Clean caption-free full-res Claire >< squinting + open backpack gag for Ep1 Thumbnail bottom half
#include "kit.h"
#include "../assets_ph/pinoy_cast.h"
#include "../assets_ph/pinoy_props.h"
#include "../assets_ph/pinoy_rooms.h"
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

// 5. Episode 2 Thumbnail Top Half: Renz yelling at phone against sunny sky ("SA GROUP CHAT: OTW NA AKO!") — caption-free!
std::shared_ptr<World> thumbEp2TopShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.55});
  w->look.face.cast = "#f8edd9";
  breathe(*w, {.place = "city"});

  // Bright PH afternoon sky + fluffy clouds backdrop
  Tex skyTex = tex(420, 280, [](Canvas& c) {
    c.fillStyle("#7ec2f4"); c.fillRect(0, 0, 420, 280);
    c.fillStyle("#b5e0fc"); c.fillRect(0, 155, 420, 125);
    c.fillStyle("rgba(255,253,248,0.92)");
    c.beginPath(); c.arc(90, 95, 38, 0, 2 * PI); c.arc(134, 88, 46, 0, 2 * PI); c.arc(180, 98, 34, 0, 2 * PI); c.fill();
    c.beginPath(); c.arc(295, 118, 32, 0, 2 * PI); c.arc(336, 112, 40, 0, 2 * PI); c.arc(374, 122, 28, 0, 2 * PI); c.fill();
  });
  w->add(decal(skyTex, 6.0, 4.2, {0, 1.55, -2.4}, {.emit = 0.94}));

  auto renz = ph::actor(*w, ph::profile("kuya", ph::Outfit::PambahaySando, "#e8edf2"),
                        {.at = {-0.08, 0.0, -0.45}, .base = 0.0, .turn = 0.25});
  vec3 phonePos = {0.30, 1.32, -0.22};
  w->add(ph::smartphone(phonePos, -0.35, -0.15, true));
  renz->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .yaw = 0.14, .tilt = -4,
             .gripR = phonePos, .wind = 0.92}).live(*w);

  w->nearShadow = {{0, 1.0, -0.45}, 8};
  w->camera = cameraPath({
    {.t = 0, .p = {0.02, 1.54, 1.58}, .look = vec3{0.0, 1.52, -0.45}, .fov = 50}
  });
  return w;
}

// 6. Episode 2 Thumbnail Bottom Half: Paolo sweating in tiled Pinoy CR holding bright blue TABO + phone! — caption-free!
std::shared_ptr<World> thumbEp2BotShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.45});
  w->look.face.cast = "#f8f0e4";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoyCR(*w));

  auto paolo = ph::actor(*w, ph::profile("paolo", ph::Outfit::PambahaySando, "#cce5f6"),
                         {.at = {0.10, 0, -0.68}, .base = 0.0, .turn = 0.35});
  vec3 taboHandle = {-0.28, 0.98, -0.42};
  vec3 phonePos   = {0.34, 1.18, -0.38};
  w->add(ph::tabo({-0.44, 0.87, -0.42}, 0.12, "#2f94e0"));
  w->add(ph::smartphone(phonePos, -0.35, -0.15, true));
  paolo->key({.t = 0, .dur = 0, .face = "wince", .eyes = "wide", .mouth = "gritted",
              .pose = "relaxed", .sweat = 1.0, .gripL = taboHandle, .gripR = phonePos}).live(*w);

  w->nearShadow = {{0, 0.8, -0.8}, 8};
  w->camera = cameraPath({
    {.t = 0, .p = {0.02, 1.30, 1.44}, .look = vec3{-0.05, 1.12, -0.85}, .fov = 60}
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
    {"thumb_ep2_top",  1.0, thumbEp2TopShot},
    {"thumb_ep2_bot",  1.0, thumbEp2BotShot},
  });
}
