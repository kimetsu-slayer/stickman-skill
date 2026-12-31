// Page 2 Comedy — Episode 1: "Lagi Siyang Nakatitig Sa'kin" (Format A: Dual-POV Delulu)
// Synced frame-by-frame to audio/episodes/p2-ep001/voice.wav (71.90s + 1.10s final hold = 73.00s)
#include "kit.h"
#include "../assets_ph/pinoy_cast.h"
#include "../assets_ph/pinoy_props.h"
#include "../assets_ph/pinoy_school.h"
#include "../assets_ph/pinoy_vehicles.h"

using namespace rk;

namespace {

// Attach an open backpack (with yellow pad poking out!) directly to Marco's walking back!
void attachOpenBag(World& w, const std::shared_ptr<ph::Actor>& a, vec3 offset, double yaw) {
  auto bag = ph::openBackpack(offset, yaw, "#34507a");
  bag->dynamic = true;
  w.add(bag);
  w.tick([a, bag, offset](double t, World&) {
    vec3 p = a->placeAt(t);
    bag->pos = p + offset;
  });
}

// ================================================================== PART 1: POV NI MARCO (Dreamy Golden K-Drama Delulu!)

// 1. m_hook_1 (0.00 - 3.40, 3.40s): "<chuckle> Hindi naman sa nagmamayabang..."
std::shared_ptr<World> mHook1Shot() {
  auto w = std::make_shared<World>("golden");
  w->sun({-0.75, 0.42, 0.35});
  w->look.face.cast = "#f8e6ce";
  breathe(*w, {.place = "city", .time = "golden"});
  w->add(ph::schoolHallway(*w));

  // Background classmates walking down the corridor for real school life!
  ph::walker(*w, ph::profile("paolo"), {-0.85, 0, -5.2}, {-0.85, 0, -9.8}, 1.0, {.face = "cheerful"});
  ph::walker(*w, ph::profile("bea"),   {0.55, 0, -6.4},  {0.55, 0, -10.4}, 0.95, {.face = "happy"});

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.15, 0, -3.2}, .base = 0.0, .turn = 1});
  marco->key({.t = -0.3, .dur = 0, .face = "smug", .pose = "strut", .wind = 0.45})
        .key({.t = 0.0, .dur = 3.2, .ease = "linear", .at = vec3{-0.15, 0, -0.4}, .walk = 1})
        .key({.t = 1.30, .dur = 0.14, .face = "grin", .talk = "calm", .tilt = 4, .wind = 0.55})
        .key({.t = 3.05, .dur = 0.12, .face = "smug", .talk = "off"})
        .blink({0.95, 2.75})
        .live(*w);

  w->nearShadow = {{0, 0.8, -1.6}, 14};
  w->camera = cameraPath({
    {.t = 0, .p = {0.25, 1.48, 2.45}, .look = vec3{-0.12, 1.38, -2.5}, .fov = 66, .creep = 0.16}
  });
  return w;
}

// 2. m_hook_2 (3.40 - 6.90, 3.50s): "pero halata namang may gusto sa'kin si Claire."
std::shared_ptr<World> mHook2Shot() {
  auto w = std::make_shared<World>("golden");
  w->sun({-0.75, 0.42, 0.35});
  w->look.face.cast = "#f8e6ce";
  breathe(*w, {.place = "city", .time = "golden"});
  w->add(ph::schoolHallway(*w));

  // Claire standing further down the golden hallway in the background
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.62, 0, -5.8}, .base = -0.15});
  claire->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = -0.2}).live(*w);

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.32, 0, -0.85}, .base = 0.12});
  marco->key({.t = 0.0, .dur = 0, .face = "smug", .pose = "handOnHip", .yaw = 0.15, .wind = 0.55, .talk = "calm"})
        .key({.t = 1.15, .dur = 0.14, .face = "cheerful", .gaze = vec2{0.35, -0.05}, .yaw = 0.25, .tilt = -4})
        .key({.t = 2.45, .dur = 0.12, .face = "wink", .pop = 0.35})
        .key({.t = 3.05, .dur = 0.10, .face = "smug", .talk = "off"})
        .blink({0.95, 2.38})
        .live(*w);

  w->nearShadow = {{0, 0.8, -1.2}, 14};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.15, 1.50, 1.30}, .look = vec3{-0.22, 1.44, -0.85}, .fov = 60, .creep = 0.12}
  });
  return w;
}

// 3. m_class_1 (6.90 - 10.90, 4.00s): "Kanina sa classroom, sampung minuto siyang nakatitig sa'kin."
std::shared_ptr<World> mClass1Shot() {
  auto w = std::make_shared<World>("golden");
  w->sun({-0.8, 0.45, 0.25});
  w->look.face.cast = "#f8e8d0";
  breathe(*w, {.place = "room"});
  w->add(ph::schoolClassroom(*w));

  // Classmates Paolo & Bea in the classroom
  auto paolo = ph::actor(*w, ph::profile("paolo"), {.at = {-1.45, 0, -0.35}, .base = PI});
  auto bea   = ph::actor(*w, ph::profile("bea"),   {.at = {1.25, 0, -1.65}, .base = PI});
  paolo->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{0, -0.2}}).live(*w);
  bea->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = -0.2}).live(*w);

  // Claire staring intensely forward (planted clue: NO glasses, squinting slightly!)
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.42, 0, -0.25}, .base = PI - 0.15});
  claire->key({.t = 0.0, .dur = 0, .face = "spot", .pose = "relaxed", .gaze = vec2{-0.2, -0.15}, .yaw = -0.18, .lean = 6})
         .key({.t = 1.6, .dur = 0.18, .face = "suspicious", .lean = 6, .gaze = vec2{-0.25, -0.18}})
         .key({.t = 2.9, .dur = 0.16, .face = "spot", .lean = 9, .tilt = -4})
         .live(*w);

  w->nearShadow = {{0, 0.8, -1.0}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.20, 1.52, -2.55}, .look = vec3{0.35, 1.42, -0.25}, .fov = 62, .creep = 0.14}
  });
  return w;
}

// 4. m_class_2 (10.90 - 13.30, 2.40s): "Hindi man lang kumukurap."
std::shared_ptr<World> mClass2Shot() {
  auto w = std::make_shared<World>("golden");
  w->sun({-0.8, 0.45, 0.25});
  w->look.face.cast = "#f8e8d0";
  breathe(*w, {.place = "room"});
  w->add(ph::schoolClassroom(*w));

  // Marco standing near the front chalkboard, thinking Claire is admiring HIM!
  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.48, 0, -2.35}, .base = 0.12});
  marco->key({.t = 0.0, .dur = 0, .face = "content", .pose = "pockets", .yaw = -0.25, .gaze = vec2{0.6, 0}})
        .key({.t = 0.45, .dur = 0.16, .ease = "back", .face = "smug", .yaw = 0.22, .tilt = 5, .talk = "calm"})
        .key({.t = 1.45, .dur = 0.12, .face = "grin", .browL = 10, .pop = 0.3, .talk = "off"})
        .blink({0.42, 1.42})
        .live(*w);

  w->nearShadow = {{0, 0.8, -2.2}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.15, 1.50, -0.35}, .look = vec3{-0.42, 1.45, -2.35}, .fov = 58, .creep = 0.14}
  });
  return w;
}

// 5. m_hall_1 (13.30 - 17.20, 3.90s): "Tapos nung uwian sa hallway, nginitian ko lang nang konti..."
std::shared_ptr<World> mHall1Shot() {
  auto w = std::make_shared<World>("golden");
  w->sun({-0.75, 0.42, 0.35});
  w->look.face.cast = "#f8e6ce";
  breathe(*w, {.place = "city", .time = "golden"});
  w->add(ph::schoolHallway(*w));

  ph::walker(*w, ph::profile("bea"), {-0.95, 0, -6.5}, {-0.95, 0, -11.0}, 1.0, {.face = "happy"});

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.65, 0, -2.15}, .base = -0.25});
  claire->key({.t = 0.0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = -0.4})
         .key({.t = 2.1, .dur = 0.14, .face = "spot", .gaze = vec2{-0.7, 0.25}, .yaw = -0.55})
         .key({.t = 3.0, .dur = 0.10, .face = "surprised", .pop = 0.45})
         .blink({2.05})
         .live(*w);

  // Marco walks past Claire smiling smugly — stays cleanly inside left safe margin!
  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.38, 0, -4.3}, .base = 0.25, .turn = 1});
  marco->key({.t = -0.2, .dur = 0, .face = "smug", .pose = "strut", .wind = 0.5})
        .key({.t = 0.0, .dur = 3.8, .ease = "linear", .at = vec3{-0.26, 0, -1.65}, .walk = 1})
        .key({.t = 1.9, .dur = 0.14, .face = "grin", .yaw = 0.5, .tilt = 4, .talk = "calm"})
        .key({.t = 3.4, .dur = 0.12, .face = "wink", .talk = "off"})
        .blink({1.85})
        .live(*w);
  attachOpenBag(*w, marco, {0.10, 0.72, -0.24}, PI);  // subtle clue visible as he walks!

  w->nearShadow = {{0, 0.8, -2.2}, 14};
  w->camera = cameraPath({
    {.t = 0, .p = {0.05, 1.46, 2.25}, .look = vec3{0.08, 1.38, -2.2}, .fov = 64, .creep = 0.08}
  });
  return w;
}

// 6. m_hall_2 (17.20 - 19.80, 2.60s): "natulala siya bigla. Speechless."
std::shared_ptr<World> mHall2Shot() {
  auto w = std::make_shared<World>("golden");
  w->sun({-0.75, 0.42, 0.35});
  w->look.face.cast = "#f8e6ce";
  breathe(*w, {.place = "city", .time = "golden"});
  w->add(ph::schoolHallway(*w));

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.42, 0, -2.0}, .base = -0.15});
  claire->key({.t = 0.0, .dur = 0, .face = "surprised", .pose = "relaxed", .gaze = vec2{-0.65, 0.15}, .yaw = -0.35})
         .key({.t = 0.55, .dur = 0.12, .ease = "back", .face = "shock", .pop = 0.65, .pose = "armsUp"})
         .key({.t = 1.55, .dur = 0.18, .face = "surprised", .pose = "relaxed", .gaze = vec2{-0.85, 0.25}, .yaw = -0.55})
         .blink({0.52, 1.50})
         .live(*w);

  w->nearShadow = {{0.4, 0.8, -2.0}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {0.08, 1.46, 0.05}, .look = vec3{0.38, 1.42, -2.0}, .fov = 58, .creep = 0.18}
  });
  return w;
}

// 7. m_shed_1 (19.80 - 24.10, 4.30s): "At ngayon sa waiting shed — kahit umuulan, tumatakbo siya papunta sa'kin."
std::shared_ptr<World> mShed1Shot() {
  auto w = std::make_shared<World>("dusk");
  w->sun({-0.6, 0.35, -0.5});
  w->look.face.cast = "#f6e0c6";
  breathe(*w, {.place = "city", .time = "dusk", .weather = "rain", .strength = 1.35});
  w->add(ph::waitingShed(*w, true));
  w->add(ph::umbrella({-0.95, WALK_Y + 1.24, 1.72}, 0.15, "#2a5b9c", true));

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.52, WALK_Y, 1.75}, .base = PI + 0.15});
  marco->key({.t = 0.0, .dur = 0, .face = "content", .pose = "relaxed", .yaw = -0.35, .gripR = vec3{-0.95, WALK_Y + 1.32, 1.72}})
        .key({.t = 1.4, .dur = 0.14, .face = "spot", .gaze = vec2{-0.8, 0}, .yaw = -0.55})
        .key({.t = 2.6, .dur = 0.16, .face = "grin", .pop = 0.45, .wind = 0.4})
        .blink({1.35, 2.55})
        .live(*w);

  // Claire sprinting clearly inside frame down the rainy sidewalk toward the waiting shed!
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {2.45, WALK_Y, 1.65}, .base = PI - 0.5, .turn = 1});
  claire->key({.t = -0.2, .dur = 0, .face = "nervous", .pose = "relaxed", .lean = 8, .wind = 0.7})
         .key({.t = 0.3, .dur = 3.8, .ease = "linear", .at = vec3{0.72, WALK_Y, 1.65}, .walk = 1})
         .live(*w);

  w->nearShadow = {{0, 0.8, 1.7}, 14};
  w->camera = cameraPath({
    {.t = 0, .p = {0.42, 1.45, -3.15}, .look = vec3{0.32, 1.38, 1.72}, .fov = 66, .creep = 0.12}
  });
  return w;
}

// 8. m_shed_2 (24.10 - 26.80, 2.70s): "<chuckle> Confirmed. Aamin na 'to."
std::shared_ptr<World> mShed2Shot() {
  auto w = std::make_shared<World>("dusk");
  w->sun({-0.6, 0.35, -0.5});
  w->look.face.cast = "#f6e0c6";
  breathe(*w, {.place = "city", .time = "dusk", .weather = "rain", .strength = 1.25});
  w->add(ph::waitingShed(*w, true));
  w->add(ph::umbrella({-0.95, WALK_Y + 1.24, 1.72}, 0.15, "#2a5b9c", true));

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.52, WALK_Y, 1.75}, .base = PI + 0.1});
  marco->key({.t = 0.0, .dur = 0, .face = "smug", .pose = "relaxed", .yaw = 0.15, .wind = 0.6, .gripR = vec3{-0.95, WALK_Y + 1.32, 1.72}})
        .key({.t = 0.45, .dur = 0.14, .face = "grin", .talk = "calm", .pop = 0.4, .tilt = 4})
        .key({.t = 1.55, .dur = 0.12, .face = "smug", .browR = 10, .yaw = -0.25})
        .key({.t = 2.35, .dur = 0.10, .talk = "off"})
        .blink({0.42, 1.52})
        .live(*w);

  w->nearShadow = {{-0.5, 0.8, 1.7}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.35, 1.50, -0.45}, .look = vec3{-0.50, 1.48, 1.75}, .fov = 56, .creep = 0.15}
  });
  return w;
}

// 9. m_shed_3 (26.80 - 31.10, 4.30s): "Claire... alam ko na matagal mo nang—" -> FREEZE!
std::shared_ptr<World> mShed3Shot() {
  auto w = std::make_shared<World>("dusk");
  w->sun({-0.6, 0.35, -0.5});
  w->look.face.cast = "#f6e0c6";
  breathe(*w, {.place = "city", .time = "dusk", .weather = "rain", .strength = 1.3});
  w->add(ph::waitingShed(*w, true));
  w->add(ph::umbrella({-0.88, WALK_Y + 1.24, 1.65}, 0.15, "#2a5b9c", true));

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.45, WALK_Y, 1.70}, .base = PI + 0.15});
  marco->key({.t = 0.0, .dur = 0, .face = "smug", .pose = "relaxed", .yaw = -0.25, .wind = 0.7, .gripR = vec3{-0.88, WALK_Y + 1.32, 1.65}})
        .key({.t = 0.35, .dur = 0.14, .face = "cheerful", .talk = "calm", .lean = 4, .tilt = -4})
        .key({.t = 1.55, .dur = 0.16, .face = "smug", .yaw = -0.15, .lean = 6})
        .key({.t = 3.55, .dur = 0.08, .talk = "off"})  // cut off mid-sentence!
        .blink({0.30, 1.48})
        .live(*w);

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.58, WALK_Y, 1.72}, .base = PI - 0.25});
  claire->key({.t = 0.0, .dur = 0, .face = "shock", .pose = "relaxed", .yaw = 0.45}).live(*w);

  w->nearShadow = {{0, 0.8, 1.7}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.14, 1.46, -1.75}, .look = vec3{-0.12, 1.42, 1.70}, .fov = 64, .creep = 0.08}
  });
  return w;
}

// ================================================================== SMASH-CUT PIVOT (Cold Reality Snap!)

// 10. pivot_1 (31.10 - 33.30, 2.20s): "<sigh> Sandali lang. Cut muna."
std::shared_ptr<World> pivot1Shot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f6e6d4";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.2});
  w->add(ph::waitingShed(*w, true));

  // Crisp 3-frame white flash snap right on the POV switch (Marco Delulu -> Claire Reality!)
  w->tick([](double t, World& q) {
    static const double f[] = {0.72, 0.40, 0.16, 0.04};
    int n = (int)std::floor(t * 30.0 + 1e-6);
    q.flash = (n >= 0 && n < 4) ? f[n] : 0.0;
  });

  // Claire steps straight up facing the camera — deadpan annoyed!
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.0, WALK_Y, 1.55}, .base = PI});
  claire->key({.t = 0.0, .dur = 0, .face = "tired", .pose = "hipsHands", .yaw = 0.0, .tilt = -4})
         .key({.t = 0.55, .dur = 0.12, .ease = "back", .face = "stern", .pose = "point", .talk = "calm", .pop = 0.5})
         .key({.t = 1.85, .dur = 0.10, .face = "suspicious", .talk = "off"})
         .blink({0.52})
         .live(*w);

  w->nearShadow = {{0, 0.8, 1.6}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {0.0, 1.46, -0.65}, .look = vec3{0.0, 1.44, 1.55}, .fov = 58, .creep = 0.08}
  });
  return w;
}

// 11. pivot_2 (33.30 - 35.50, 2.20s): "Hindi naman ganyan yung nangyari eh."
std::shared_ptr<World> pivot2Shot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f6e6d4";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.2});
  w->add(ph::waitingShed(*w, true));

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.0, WALK_Y, 1.55}, .base = PI});
  claire->key({.t = 0.0, .dur = 0, .face = "suspicious", .pose = "hipsHands", .yaw = 0.1, .talk = "calm"})
         .key({.t = 0.65, .dur = 0.14, .face = "angry", .pose = "shrug", .yaw = -0.15, .tilt = 5})
         .key({.t = 1.85, .dur = 0.10, .face = "deadpan", .talk = "off"})
         .blink({0.62})
         .live(*w);

  w->nearShadow = {{0, 0.8, 1.6}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {0.22, 1.48, -0.35}, .look = vec3{0.0, 1.44, 1.55}, .fov = 54, .creep = 0.12}
  });
  return w;
}

// ================================================================== PART 2: POV NI CLAIRE (Brutal Awkward Reality!)

// 12. c_class_1 (35.50 - 39.80, 4.30s): "Una — nakalimutan ko yung salamin ko kanina! Hindi ako nakatitig sa kanya,"
std::shared_ptr<World> cClass1Shot() {
  auto w = std::make_shared<World>("office");
  w->sun({-0.7, 0.55, 0.3});
  breathe(*w, {.place = "room"});
  w->add(ph::schoolClassroom(*w));

  auto paolo = ph::actor(*w, ph::profile("paolo"), {.at = {-1.45, 0, -0.35}, .base = PI});
  paolo->key({.t = 0, .dur = 0, .face = "content", .pose = "relaxed"}).live(*w);

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.42, 0, -0.25}, .base = PI - 0.12});
  claire->key({.t = 0.0, .dur = 0, .face = "wince", .pose = "think", .yaw = -0.15, .lean = 5, .handR = vec2{24, -76}, .talk = "calm"})
         .key({.t = 1.65, .dur = 0.14, .face = "nervous", .pose = "shrug", .sweat = 0.7, .tilt = -5})
         .key({.t = 2.85, .dur = 0.14, .face = "angry", .pose = "point", .yaw = -0.25, .pop = 0.4})
         .key({.t = 4.05, .dur = 0.10, .talk = "off"})
         .blink({1.60, 2.80})
         .live(*w);

  w->nearShadow = {{0.2, 0.8, -0.5}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.12, 1.50, -2.30}, .look = vec3{0.38, 1.44, -0.25}, .fov = 58, .creep = 0.10}
  });
  return w;
}

// 13. c_class_2 (39.80 - 43.10, 3.30s): "binabasa ko yung nakasulat sa board sa likod ng ulo niya!"
std::shared_ptr<World> cClass2Shot() {
  auto w = std::make_shared<World>("office");
  w->sun({-0.7, 0.55, 0.3});
  breathe(*w, {.place = "room"});
  w->add(ph::schoolClassroom(*w));

  // Over-the-shoulder truth reveal! Marco sitting/standing RIGHT in front of "FILIPINO 10 - TALUMPATI" grinning idiotically!
  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.38, 0, -2.25}, .base = 0.08});
  marco->key({.t = 0.0, .dur = 0, .face = "smug", .pose = "handOnHip", .yaw = 0.12})
        .key({.t = 1.2, .dur = 0.16, .face = "wink", .tilt = 6, .pop = 0.35})
        .key({.t = 2.2, .dur = 0.14, .face = "grin", .browL = 12, .browR = 12})
        .blink({1.15})
        .live(*w);

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.42, 0, -0.65}, .base = PI - 0.25});
  claire->key({.t = 0.0, .dur = 0, .face = "wince", .pose = "relaxed", .yaw = -0.35, .lean = 7, .talk = "calm"})
         .key({.t = 2.8, .dur = 0.10, .talk = "off"})
         .live(*w);

  w->nearShadow = {{0, 0.8, -2.0}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {0.22, 1.54, 1.65}, .look = vec3{-0.10, 1.52, -3.50}, .fov = 64, .creep = 0.14}
  });
  return w;
}

// 14. c_hall_1 (43.10 - 46.50, 3.40s): "Pangalawa — sa hallway, hindi ako natulala sa ngiti niya..."
std::shared_ptr<World> cHall1Shot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({-0.65, 0.78, 0.35});
  w->look.face.cast = "#f8ecd8";
  breathe(*w, {.place = "city"});
  w->add(ph::schoolHallway(*w));

  ph::walker(*w, ph::profile("paolo"), {-0.95, 0, -6.5}, {-0.95, 0, -10.5}, 1.0, {.face = "content"});

  // Marco strutting obliviously with his OPEN BACKPACK clearly visible — stays inside left safe margin!
  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.38, 0, -3.7}, .base = 0.15, .turn = 1});
  marco->key({.t = -0.2, .dur = 0, .face = "smug", .pose = "strut"})
        .key({.t = 0.0, .dur = 3.2, .ease = "linear", .at = vec3{-0.26, 0, -1.55}, .walk = 1})
        .live(*w);
  attachOpenBag(*w, marco, {0.14, 0.74, -0.24}, PI);

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.58, 0, -1.95}, .base = -0.2});
  claire->key({.t = 0.0, .dur = 0, .face = "deadpan", .pose = "relaxed", .yaw = -0.35, .talk = "calm"})
         .key({.t = 1.65, .dur = 0.12, .face = "wince", .gaze = vec2{-0.75, 0.35}, .yaw = -0.55})
         .key({.t = 3.05, .dur = 0.10, .talk = "off"})
         .blink({1.60})
         .live(*w);

  w->nearShadow = {{0, 0.8, -2.0}, 14};
  w->camera = cameraPath({
    {.t = 0, .p = {0.08, 1.44, 2.15}, .look = vec3{0.08, 1.32, -2.0}, .fov = 64, .creep = 0.08}
  });
  return w;
}

// 15. c_hall_2 (46.50 - 50.20, 3.70s): "bukas yung bag niya tapos mahuhulog na yung yellow pad niya sa sahig!"
std::shared_ptr<World> cHall2Shot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({-0.65, 0.78, 0.35});
  w->look.face.cast = "#f8ecd8";
  breathe(*w, {.place = "city"});
  w->add(ph::schoolHallway(*w));

  // HERO GAG SHOT: Open backpack seated behind Marco's shoulder + animated yellow pad sheet visibly tipping/slipping out!
  w->add(ph::openBackpack({-0.24, 0.70, -1.90}, 0.32, "#34507a"));
  auto slipPad = ph::yellowPad({-0.18, 1.12, -1.84}, 0.25, "FILIPINO 10");
  slipPad->dynamic = true;
  w->add(slipPad);
  w->tick([slipPad](double t, World&) {
    double u = smoothstep(0.9, 3.4, t);
    slipPad->pos = {-0.18 + u * 0.14, 1.12 - u * 0.28, -1.82 + u * 0.08};
    slipPad->rot = euler(1.15 + u * 0.65, 0.25, -0.25 - u * 0.55);
  });

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.48, 0, -1.72}, .base = 0.45});
  marco->key({.t = 0.0, .dur = 0, .face = "smug", .pose = "strut", .yaw = 0.55}).live(*w);

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.50, 0, -1.85}, .base = -0.3});
  claire->key({.t = 0.0, .dur = 0, .face = "nervous", .pose = "point", .gaze = vec2{-0.65, 0.35}, .yaw = -0.45, .sweat = 0.85, .talk = "calm"})
         .key({.t = 1.65, .dur = 0.14, .face = "shock", .pose = "armsUp", .pop = 0.5})
         .key({.t = 3.25, .dur = 0.10, .talk = "off"})
         .blink({1.60})
         .live(*w);

  w->nearShadow = {{0, 0.8, -1.7}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {0.02, 1.40, 1.75}, .look = vec3{0.02, 1.26, -1.75}, .fov = 62, .creep = 0.06}
  });
  return w;
}

// 16. c_shed_1 (50.20 - 53.30, 3.10s): "At pangatlo — hindi ako tumatakbo papunta sa kanya!"
std::shared_ptr<World> cShed1Shot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f6e6d4";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.4});
  w->add(ph::waitingShed(*w, true));

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {1.35, WALK_Y, 1.35}, .base = PI - 0.35});
  claire->key({.t = 0.0, .dur = 0, .face = "nervous", .pose = "relaxed", .gaze = vec2{-0.85, 0.0}, .yaw = -0.55, .sweat = 0.7, .talk = "calm"})
         .key({.t = 1.35, .dur = 0.14, .face = "angry", .pose = "hipsHands", .yaw = 0.15, .gaze = vec2{0.0, 0.0}})
         .key({.t = 2.75, .dur = 0.10, .talk = "off"})
         .blink({1.30})
         .live(*w);

  w->nearShadow = {{1.2, 0.8, 1.4}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {1.05, 1.44, -1.05}, .look = vec3{1.32, 1.40, 1.35}, .fov = 60, .creep = 0.10}
  });
  return w;
}

// 17. c_shed_2 (53.30 - 57.60, 4.30s): "Huling biyahe na ng jeep pa-Cubao sa likod niya, baka maubusan ako ng upuan!"
std::shared_ptr<World> cShed2Shot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f6e6d4";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.45});
  w->add(ph::waitingShed(*w, true));
  w->add(ph::umbrella({-0.38, WALK_Y + 1.24, 1.72}, 0.15, "#2a5b9c", true));

  // TRUTH REVEAL: Jeepney pulls cleanly into frame-right (never obscuring Marco!) while Claire sprints right past Marco toward it!
  auto jeep = w->keep(ph::jeepney("#d93c34", "#f4c438", "CUBAO - QUIAPO"));
  w->add(jeep->node);
  w->lamps.push_back({{-2.6, 1.3, -1.8}, hex("#ffe8b0"), 2.4, 10.0});
  w->tick([jeep](double t, World&) {
    double u = smoothstep(0.0, 2.9, t);
    double x = lerp(-6.6, -3.45, u);
    jeep->node->pos = {x, 0, -2.25};
    jeep->roll(x, t);
  });

  // Marco obliviously posing smugly under the shed — 100% visible beside the jeepney!
  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {0.05, WALK_Y, 1.75}, .base = PI + 0.15});
  marco->key({.t = 0, .dur = 0, .face = "smug", .pose = "relaxed", .gripR = vec3{-0.38, WALK_Y + 1.32, 1.72}}).live(*w);

  // Claire sprinting continuously past Marco toward the jeepney ("baka maubusan ako ng upuan!")
  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {2.15, WALK_Y, 1.32}, .base = PI - 0.5, .turn = 1});
  claire->key({.t = 0.0, .dur = 0, .face = "panic", .pose = "armsUp", .sweat = 0.9, .talk = "shout"})
         .key({.t = 0.20, .dur = 3.9, .ease = "linear", .at = vec3{-0.55, WALK_Y, 1.05}, .walk = 1})
         .key({.t = 3.9, .dur = 0.10, .talk = "off"})
         .live(*w);

  w->nearShadow = {{0, 0.8, 0.0}, 18};
  w->camera = cameraPath({
    {.t = 0, .p = {1.15, 1.66, -6.15}, .look = vec3{-0.25, 1.38, 0.25}, .fov = 66, .creep = 0.08}
  });
  return w;
}

// ================================================================== PART 3: BACK TO PRESENT (The Clash + Delulu Callback!)

// 18. clash_1a (57.60 - 59.70, 2.10s): "Claire..."
std::shared_ptr<World> clash1aShot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f6e6d4";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.4});
  w->add(ph::waitingShed(*w, true));
  w->add(ph::umbrella({-0.88, WALK_Y + 1.24, 1.65}, 0.15, "#2a5b9c", true));

  auto jeep = w->keep(ph::jeepney("#d93c34", "#f4c438", "CUBAO - QUIAPO"));
  jeep->node->pos = {-3.45, 0, -2.25};
  w->add(jeep->node);

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.45, WALK_Y, 1.68}, .base = PI + 0.15});
  marco->key({.t = 0.0, .dur = 0, .face = "smug", .pose = "relaxed", .yaw = -0.3, .talk = "calm", .gripR = vec3{-0.88, WALK_Y + 1.32, 1.65}})
        .key({.t = 0.85, .dur = 0.16, .face = "cheerful", .lean = 4, .tilt = -4})
        .blink({0.80})
        .live(*w);

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.65, WALK_Y, 1.68}, .base = PI - 0.25});
  claire->key({.t = 0.0, .dur = 0, .face = "shock", .pose = "relaxed", .yaw = 0.45, .sweat = 0.8})
         .key({.t = 1.1, .dur = 0.14, .face = "deadpan", .gaze = vec2{0.55, 0}})
         .blink({1.05})
         .live(*w);

  w->nearShadow = {{0, 0.8, 1.6}, 14};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.12, 1.44, -1.65}, .look = vec3{-0.08, 1.40, 1.68}, .fov = 64, .creep = 0.08}
  });
  return w;
}

// 19. clash_1b (59.70 - 62.20, 2.50s): "alam ko na matagal mo nang gustong sabihin."
std::shared_ptr<World> clash1bShot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f6e6d4";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.4});
  w->add(ph::waitingShed(*w, true));
  w->add(ph::umbrella({-0.88, WALK_Y + 1.24, 1.65}, 0.15, "#2a5b9c", true));

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.45, WALK_Y, 1.68}, .base = PI + 0.15});
  marco->key({.t = 0.0, .dur = 0, .face = "smug", .pose = "relaxed", .yaw = -0.25, .wind = 0.55, .talk = "calm", .gripR = vec3{-0.88, WALK_Y + 1.32, 1.65}})
        .key({.t = 1.25, .dur = 0.14, .face = "wink", .tilt = 5, .pop = 0.3})
        .key({.t = 2.05, .dur = 0.10, .face = "smug", .talk = "off"})
        .blink({1.20})
        .live(*w);

  w->nearShadow = {{-0.4, 0.8, 1.6}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.28, 1.50, -0.35}, .look = vec3{-0.45, 1.46, 1.68}, .fov = 54, .creep = 0.14}
  });
  return w;
}

// 20. clash_2a (62.20 - 64.80, 2.60s): "<gasp> Ha?! Yung jeep aalis na!"
std::shared_ptr<World> clash2aShot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f6e6d4";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.4});
  w->add(ph::waitingShed(*w, true));

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.55, WALK_Y, 1.68}, .base = PI - 0.15});
  claire->key({.t = 0.0, .dur = 0, .face = "shock", .pose = "armsUp", .yaw = 0.25, .pop = 0.85, .sweat = 0.85})
         .key({.t = 0.45, .dur = 0.12, .ease = "back", .face = "angry", .pose = "point", .talk = "shout", .yaw = 0.45})
         .key({.t = 2.35, .dur = 0.10, .talk = "off"})
         .blink({0.42})
         .live(*w);

  w->nearShadow = {{0.5, 0.8, 1.6}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {0.35, 1.48, -0.38}, .look = vec3{0.55, 1.44, 1.68}, .fov = 56, .creep = 0.10}
  });
  return w;
}

// 21. clash_2b (64.80 - 67.60, 2.80s): "Tsaka bukas bag mo, nahuhulog na gamit mo! Tabi!"
std::shared_ptr<World> clash2bShot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f6e6d4";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.4});
  w->add(ph::waitingShed(*w, true));
  w->add(ph::umbrella({-0.88, WALK_Y + 1.24, 1.65}, 0.15, "#2a5b9c", true));
  w->add(ph::openBackpack({-0.65, WALK_Y + 0.72, 1.92}, PI + 0.2, "#34507a"));

  // Animated yellow pad spilling out of Marco's bag onto the tiles right as Claire brushes past ("Tabi!")!
  auto dropPad = ph::fallenYellowPad({-0.55, WALK_Y + 0.92, 1.62}, 0.3);
  dropPad->dynamic = true;
  w->add(dropPad);
  w->tick([dropPad](double t, World&) {
    double u = ease(clamp((t - 2.15) / 0.55), "in");
    dropPad->visible = t >= 2.12;
    dropPad->pos = {lerp(-0.52, -0.12, u), lerp(WALK_Y + 0.85, WALK_Y + 0.005, u), lerp(1.62, 1.35, u)};
  });

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.45, WALK_Y, 1.68}, .base = PI + 0.15});
  marco->key({.t = 0.0, .dur = 0, .face = "surprised", .pose = "relaxed", .yaw = -0.35, .gripR = vec3{-0.88, WALK_Y + 1.32, 1.65}})
        .key({.t = 0.85, .dur = 0.12, .face = "shock", .pop = 0.7, .sweat = 0.7})
        .key({.t = 2.15, .dur = 0.14, .face = "dazed", .gaze = vec2{0.35, 0.55}, .yaw = -0.10})
        .blink({0.80})
        .live(*w);

  auto claire = ph::actor(*w, ph::profile("claire"), {.at = {0.52, WALK_Y, 1.65}, .base = PI - 0.2, .turn = 1});
  claire->key({.t = 0.0, .dur = 0, .face = "angry", .pose = "point", .yaw = 0.45, .talk = "shout"})
         .key({.t = 1.95, .dur = 0.12, .face = "panic", .pose = "armsUp", .lean = 8})
         .key({.t = 2.10, .dur = 0.70, .ease = "linear", .at = vec3{-0.22, WALK_Y, 1.15}, .walk = 1})
         .live(*w);

  w->nearShadow = {{0, 0.8, 1.6}, 14};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.14, 1.44, -1.65}, .look = vec3{-0.12, 1.34, 1.65}, .fov = 64, .creep = 0.08}
  });
  return w;
}

// 22. clash_exit (67.60 - 69.20, 1.60s): Jeepney drives off + fallen yellow pad on wet tiles + Marco frozen!
std::shared_ptr<World> clashExitShot() {
  auto w = std::make_shared<World>("street");
  w->look.face.cast = "#f6e6d4";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.45});
  w->add(ph::waitingShed(*w, true));
  w->add(ph::umbrella({-0.88, WALK_Y + 1.24, 1.65}, 0.15, "#2a5b9c", true));
  w->add(ph::openBackpack({-0.65, WALK_Y + 0.72, 1.92}, PI + 0.2, "#34507a"));
  w->add(ph::fallenYellowPad({-0.12, WALK_Y + 0.005, 1.35}, 0.3));

  // Jeepney speeds away cleanly in the lower road lane WITHOUT clipping the camera!
  auto jeep = w->keep(ph::jeepney("#d93c34", "#f4c438", "CUBAO - QUIAPO"));
  w->add(jeep->node);
  w->tick([jeep](double t, World&) {
    double x = -1.8 + ease(clamp(t / 1.6), "in") * 10.5;
    jeep->node->pos = {x, 0, -2.55};
    jeep->roll(x, t);
  });

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.45, WALK_Y, 1.68}, .base = PI + 0.1});
  marco->key({.t = 0.0, .dur = 0, .face = "dazed", .pose = "slump", .gaze = vec2{0.35, 0.55}, .pitch = 0.25, .gripR = vec3{-0.88, WALK_Y + 1.32, 1.65}})
        .key({.t = 0.85, .dur = 0.16, .face = "notice", .gaze = vec2{0.2, 0.45}})
        .blink({0.35, 0.82})
        .live(*w);

  w->nearShadow = {{0, 0.8, 1.2}, 16};
  // Camera cleanly outside jeepney lane (z = -0.75 looking back toward shed, jeepney speeds past behind camera or visible in side-angle at z = -5.2!)
  w->camera = cameraPath({
    {.t = 0, .p = {0.35, 1.44, -0.85}, .look = vec3{-0.32, 1.15, 1.55}, .fov = 64, .creep = 0.14}
  });
  return w;
}

// 23. callback_end (69.20 - 73.00, 3.80s): "Grabe... sobrang concern niya talaga sa'kin." + 1.1s dreamy smile hold!
std::shared_ptr<World> callbackEndShot() {
  auto w = std::make_shared<World>("street");
  w->look.face.key = "#fff1d4";   // warm dreamy K-drama glow on Marco's delulu face!
  w->look.face.cast = "#fae6c8";
  breathe(*w, {.place = "city", .time = "night", .weather = "rain", .strength = 1.35});
  w->add(ph::waitingShed(*w, true));
  w->add(ph::umbrella({-0.88, WALK_Y + 1.24, 1.65}, 0.15, "#2a5b9c", true));
  w->add(ph::openBackpack({-0.65, WALK_Y + 0.72, 1.92}, PI + 0.2, "#34507a"));
  w->add(ph::fallenYellowPad({-0.12, WALK_Y + 0.005, 1.35}, 0.3));

  auto marco = ph::actor(*w, ph::profile("marco"), {.at = {-0.45, WALK_Y, 1.68}, .base = PI + 0.08});
  marco->key({.t = 0.0, .dur = 0, .face = "relieved", .pose = "relaxed", .pitch = 0.15, .gripR = vec3{-0.88, WALK_Y + 1.32, 1.65}})
        .key({.t = 0.65, .dur = 0.18, .ease = "back", .face = "cheerful", .pitch = 0.0, .tilt = 5, .talk = "calm", .wind = 0.45})
        .key({.t = 1.95, .dur = 0.16, .face = "happy", .browL = 5, .browR = 5})
        .key({.t = 2.55, .dur = 0.14, .face = "happy", .talk = "off", .tilt = 7, .pop = 0.25})  // soft ^ ^ dreamy delulu smile (zero sinister teeth!)
        .blink({0.60, 2.50})
        .live(*w);

  w->nearShadow = {{-0.4, 0.8, 1.6}, 12};
  w->camera = cameraPath({
    {.t = 0, .p = {-0.46, 1.48, -0.95}, .look = vec3{-0.56, 1.44, 1.68}, .fov = 58, .creep = 0.08}
  });
  return w;
}

}  // namespace

RK_SCENE(ep001_nakatitig) {
  Film f = joinShots({
    {"m_hook_1",     3.40, mHook1Shot},
    {"m_hook_2",     3.50, mHook2Shot},
    {"m_class_1",    4.00, mClass1Shot},
    {"m_class_2",    2.40, mClass2Shot},
    {"m_hall_1",     3.90, mHall1Shot},
    {"m_hall_2",     2.60, mHall2Shot},
    {"m_shed_1",     4.30, mShed1Shot},
    {"m_shed_2",     2.70, mShed2Shot},
    {"m_shed_3",     4.30, mShed3Shot},
    {"pivot_1",      2.20, pivot1Shot},
    {"pivot_2",      2.20, pivot2Shot},
    {"c_class_1",    4.30, cClass1Shot},
    {"c_class_2",    3.30, cClass2Shot},
    {"c_hall_1",     3.40, cHall1Shot},
    {"c_hall_2",     3.70, cHall2Shot},
    {"c_shed_1",     3.10, cShed1Shot},
    {"c_shed_2",     4.30, cShed2Shot},
    {"clash_1a",     2.10, clash1aShot},
    {"clash_1b",     2.50, clash1bShot},
    {"clash_2a",     2.60, clash2aShot},
    {"clash_2b",     2.80, clash2bShot},
    {"clash_exit",   1.60, clashExitShot},
    {"callback_end", 3.80, callbackEndShot},
  });

  // Script-corrected 1-4 word Taglish captions synced directly to words.json timestamps (zero Whisper typos!)
  f.captions = {
    // PART 1: POV NI MARCO
    {"POV NI MARCO",          0.00,  1.30},
    {"Hindi naman",           1.32,  2.20},
    {"sa nagmamayabang...",   2.20,  3.20},
    {"pero halata namang",    3.42,  5.35},
    {"may gusto sa'kin",      5.35,  6.08},
    {"si Claire.",            6.08,  6.70},
    {"Kanina sa classroom,",  7.02,  8.35},
    {"sampung minuto",        8.68,  9.76},
    {"siyang nakatitig",      9.76, 10.50},
    {"sa'kin.",              10.50, 11.10},
    {"Hindi man lang",       11.30, 11.86},
    {"kumukurap.",           11.86, 12.75},
    {"Tapos nung uwian",     13.50, 14.30},
    {"sa hallway,",          14.30, 15.10},
    {"nginitian ko lang",    15.50, 16.32},
    {"nang konti...",        16.32, 17.15},
    {"Natulala siya",        17.38, 18.18},
    {"bigla.",               18.18, 18.60},
    {"Speechless.",          18.72, 19.55},
    {"At ngayon sa",         19.90, 20.54},
    {"waiting shed,",        20.54, 21.18},
    {"kahit umuulan,",       21.28, 22.30},
    {"tumatakbo siya",       22.30, 23.15},
    {"papunta sa'kin.",      23.15, 23.90},
    {"Confirmed.",           24.50, 25.15},
    {"Aamin na 'to.",        25.15, 26.35},
    {"Claire...",            27.12, 27.95},
    {"alam ko na",           28.24, 29.36},
    {"matagal mo nang—",     29.36, 30.65},
    // SMASH-CUT PIVOT
    {"POV NI CLAIRE",        31.10, 31.82},
    {"Sandali lang.",        31.82, 32.42},
    {"Cut muna.",            32.42, 33.25},
    {"Hindi naman ganyan",   33.50, 34.20},
    {"yung nangyari eh.",    34.20, 35.35},
    // PART 2: POV NI CLAIRE
    {"Una — nakalimutan ko", 35.65, 37.05},
    {"yung salamin ko",      37.05, 37.65},
    {"kanina!",              37.65, 38.20},
    {"Hindi ako nakatitig",  38.42, 39.22},
    {"sa kanya,",            39.22, 39.78},
    {"binabasa ko yung",     40.00, 40.78},
    {"nakasulat sa board",   40.78, 41.65},
    {"sa likod ng ulo niya!",41.65, 42.90},
    {"Pangalawa,",           43.25, 44.00},
    {"sa hallway,",          44.00, 44.75},
    {"hindi ako natulala",   44.90, 45.55},
    {"sa ngiti niya.",       45.55, 46.40},
    {"Bukas yung bag niya,", 46.60, 47.60},
    {"tapos mahuhulog na",   47.80, 48.72},
    {"yung yellow pad niya", 48.72, 49.40},
    {"sa sahig!",            49.40, 50.05},
    {"At pangatlo,",         50.48, 51.40},
    {"hindi ako tumatakbo",  51.65, 52.68},
    {"papunta sa kanya!",    52.68, 53.25},
    {"Huling biyahe na",     53.30, 54.45},
    {"ng jeep pa-Cubao",     54.45, 55.25},
    {"sa likod niya,",       55.25, 55.80},
    {"baka maubusan ako",    55.80, 56.68},
    {"ng upuan!",            56.68, 57.45},
    // PART 3: BACK TO PRESENT + DELULU CALLBACK
    {"Claire...",            57.82, 58.65},
    {"alam ko na",           59.00, 59.94},
    {"matagal mo nang",      59.94, 60.92},
    {"gustong sabihin.",     60.92, 61.95},
    {"Ha?!",                 62.68, 63.30},
    {"Yung jeep aalis na!",  63.40, 64.75},
    {"Tsaka bukas bag mo,",  64.95, 65.72},
    {"nahuhulog na",         65.72, 66.38},
    {"gamit mo!",            66.38, 67.00},
    {"Tabi!",                67.22, 67.85},
    {"Grabe...",             68.80, 69.75},
    {"sobrang concern niya", 70.05, 71.06},
    {"talaga sa'kin.",       71.06, 72.60},
  };

  return f;
}
