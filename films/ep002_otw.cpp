// Page 2 Comedy — Episode 2: "OTW Na Ako, Promise!" (40.80s Upgraded Viral Flow)
// Synced frame-by-frame to audio/episodes/p2-ep002/master_mix.wav (39.23s VO + 1.57s cheeky hold = 40.80s)
// Features: 0:00.05 loud hook + 3s muted-friendly banner, ping-pong Messenger Voice-Note lies,
// iconic Pinoy tabo/timba + kanin/patis gags, 3-way panic montage, & 3D camera pull-out electric fan twist!
#include "kit.h"
#include "../assets_ph/pinoy_cast.h"
#include "../assets_ph/pinoy_props.h"
#include "../assets_ph/pinoy_rooms.h"

using namespace rk;

namespace {

// Dedicated sunlit bedroom for Renz with a wide bright-sky window behind x = 0.95
// so tight close-ups (Shots 1, 2, 6, 8, 9, & start of 13) look 100% like bright outdoor sky,
// until Shot 13's dramatic 3D camera pull-out reveals the window frame, bed, & spinning electric fan!
N renzBedroom(World& w, bool showFan = true) {
  N set = group();
  Mat floorWood = surf("#9c724d", {.pattern = Pat::Planks, .w = 1.6, .h = 0.16, .rough = 0.72});
  Mat wallSky   = surf("#c8d7e6", {.pattern = Pat::Paint, .rough = 0.88});
  Mat woodDark  = surf("#583b27", {.pattern = Pat::Planks, .rough = 0.70});
  Mat whiteTrim = surf("#f6f0e4", {.pattern = Pat::Paint, .rough = 0.84});
  Mat blanket   = surf("#325d8a", {.pattern = Pat::Paint, .rough = 0.88});
  Mat pillow    = surf("#faf6ee", {.pattern = Pat::Paint, .rough = 0.85});

  set->add(box({8.4, 0.2, 8.4}, {0, -0.1, 0}, floorWood));
  set->add(box({8.4, 0.2, 8.4}, {0, 3.25, 0}, whiteTrim));
  // Wide sunlit balcony/bedroom window opening at x = -0.35 .. 2.25, y = 0.20 .. 2.72
  set->add(wall(-4.2, 4.2, 0, 3.25, -2.15, {{-0.35, 0.20, 2.25, 2.72}}, 0.2, wallSky));
  set->add(box({0.2, 3.25, 8.4}, {-3.1, 1.625, 0}, wallSky));
  set->add(box({0.2, 3.25, 8.4}, {3.1, 1.625, 0}, wallSky));
  set->add(box({8.4, 0.12, 0.05}, {0, 0.06, -2.12}, whiteTrim));

  // Window outer frame + curtains wide at edges (pure blue sky + clouds behind Renz!)
  for (double x : {-0.35, 2.25}) set->add(box({0.07, 2.58, 0.10}, {x, 1.46, -2.13}, whiteTrim));
  for (double y : {0.20, 2.72})  set->add(box({2.68, 0.07, 0.10}, {0.95, y, -2.13}, whiteTrim));
  Mat curtain = surf("#4a79ab", {.pattern = Pat::Paint, .rough = 0.86});
  set->add(box({0.30, 2.58, 0.09}, {-0.38, 1.46, -2.04}, curtain, {.r = 0.02}));
  set->add(box({0.30, 2.58, 0.09}, {2.28, 1.46, -2.04}, curtain, {.r = 0.02}));

  // Bright outdoor PH afternoon sky + fluffy clouds behind window
  Tex skyTex = tex(420, 280, [](Canvas& c) {
    c.fillStyle("#7ec2f4"); c.fillRect(0, 0, 420, 280);
    c.fillStyle("#b5e0fc"); c.fillRect(0, 155, 420, 125);
    c.fillStyle("rgba(255,253,248,0.92)");
    c.beginPath(); c.arc(90, 95, 38, 0, 2 * PI); c.arc(134, 88, 46, 0, 2 * PI); c.arc(180, 98, 34, 0, 2 * PI); c.fill();
    c.beginPath(); c.arc(295, 118, 32, 0, 2 * PI); c.arc(336, 112, 40, 0, 2 * PI); c.arc(374, 122, 28, 0, 2 * PI); c.fill();
  });
  set->add(decal(skyTex, 5.6, 3.8, {0.95, 1.70, -2.65}, {.emit = 0.94}));

  // Renz's unmade bed on the left (x = -1.35, z = -0.75) — revealed on camera pull-out!
  set->add(box({1.22, 0.34, 2.04}, {-1.35, 0.24, -0.75}, woodDark, {.r = 0.02}));
  set->add(box({1.22, 0.94, 0.08}, {-1.35, 0.47, -1.77}, woodDark, {.r = 0.02}));
  set->add(box({1.16, 0.22, 1.96}, {-1.35, 0.46, -0.75}, whiteTrim, {.r = 0.04}));
  set->add(box({1.18, 0.20, 1.32}, {-1.30, 0.50, -0.40}, blanket, {.r = 0.05, .rot = {0, 0.08, 0}}));
  set->add(box({0.68, 0.15, 0.40}, {-1.36, 0.63, -1.46}, pillow, {.r = 0.06, .rot = {0, -0.10, 0}}));

  // Low wooden Pinoy bedroom stool (no tall chair backrest poking behind Renz's shoulder in tight close-ups!)
  set->add(box({0.46, 0.05, 0.44}, {0.95, 0.45, -0.58}, woodDark, {.r = 0.015}));
  for (double dx : {-0.18, 0.18}) for (double dz : {-0.17, 0.17}) {
    set->add(box({0.05, 0.44, 0.05}, {0.95 + dx, 0.22, -0.58 + dz}, woodDark));
  }
  set->add(ph::backpack({-0.52, 0, -1.52}, 0.38, "#34507a"));
  set->add(ph::bathTowel({-1.18, 0.60, -0.35}, 0.18, "#f7f3e8", "#2d6ea8"));

  w.lamps = {
    {{0.95, 2.25, 0.65}, hex("#fff3dc"), 1.25, 8.0},
    {{-0.85, 2.15, 0.55}, hex("#ffe5c2"), 0.95, 7.5}
  };

  N root = group({bake(set)});
  if (showFan) {
    // Spinning blue electric fan angled in 3/4 view pointing directly at Renz (+x, -z)!
    root->add(ph::electricFan(w, {-0.18, 0, 0.05}, 1.38, false, "#3492db", false));
  }
  return root;
}

void attachPhoneToPoint(World& w, vec3 p, double yaw, double pitch = -0.20) {
  w.add(ph::smartphone(p, yaw, pitch, true));
}

// ================================================================== SHOT 1 (0.00 - 3.70, 3.70s)
// "Hoy! Ala-una na! Asan na kayo?! Kanina pa ako dito!"
// Trick windy close-up + bold 3-second muted-friendly Top Hook Banner!
std::shared_ptr<World> hookRenzWindShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.55});
  w->look.face.cast = "#f8edd9";
  breathe(*w, {.place = "city"});
  w->add(renzBedroom(*w, true));

  // Renz seated cleanly on monobloc chair (pose="driveFront", hip at y=0.46, head at y~1.34)!
  auto renz = ph::actor(*w, ph::profile("kuya", ph::Outfit::PambahaySando, "#e8edf2"),
                        {.at = {0.95, 0.46, -0.55}, .base = 0.0, .turn = 0.25, .seated = true});
  vec3 phonePos = {1.12, 1.12, -0.30};
  attachPhoneToPoint(*w, phonePos, -0.35, -0.15);

  renz->key({.t = 0.0, .dur = 0, .face = "angry", .pose = "driveFront", .gaze = vec2{0.04, 0.02},
             .gripR = phonePos, .talk = "shout", .wind = 0.92, .pop = 0.65})
       .key({.t = 0.55, .dur = 0.14, .face = "angry", .tilt = -5, .lean = 6, .talk = "shout", .wind = 0.95})
       .key({.t = 1.45, .dur = 0.14, .face = "surprised", .brows = "angry", .yaw = 0.16, .tilt = 5, .pop = 0.45})
       .key({.t = 2.38, .dur = 0.14, .face = "angry", .yaw = -0.12, .lean = 8, .talk = "shout"})
       .key({.t = 3.50, .dur = 0.12, .face = "stern", .talk = "off"})
       .blink({1.35, 2.30})
       .live(*w);

  // Bold 3-second Top Hook Banner cleanly at 14.5%-28% (ZERO overlap with @kwentukutu at 10.8% OR Renz's hair!)
  N banner = ph::hookBannerCard("YUNG BARKADA MONG", "\"OTW NA\" DAW!", {0.95, 1.72, -0.35}, 0, 0.58, 0.165);
  banner->dynamic = true;
  w->add(banner);
  w->tick([banner](double t, World&) {
    if (t >= 3.35) {
      banner->pos = {0.95, 9.0, -0.35};
    } else {
      double drop = (t < 0.14) ? (1.0 - t / 0.14) * 0.03 : 0.0;
      banner->pos = {0.95, 1.72 + drop + std::sin(t * 4.5) * 0.003, -0.35};
    }
  });

  w->nearShadow = {{0.95, 1.0, -0.55}, 8};
  // Pure sky top-to-bottom (ZERO floorboards/chair seat!), top 0-13.5% clear for @kwentukutu watermark,
  // Banner 14.5-28%, Renz head 36-61%, captions 64-74% clear on white sando!
  w->camera = cameraPath({
    {.t = 0.0, .p = {0.95, 1.38, 1.18}, .look = vec3{0.95, 1.38, -0.55}, .fov = 43, .creep = 0.05}
  });
  return w;
}

// ================================================================== SHOT 2 (3.70 - 7.75, 4.05s)
// "Nag-voice note si Marco — OTW na raw, traffic lang!"
std::shared_ptr<World> gcMarcoLieShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.55});
  w->look.face.cast = "#f8edd9";
  breathe(*w, {.place = "city"});
  w->add(renzBedroom(*w, true));

  auto renz = ph::actor(*w, ph::profile("kuya", ph::Outfit::PambahaySando, "#e8edf2"),
                        {.at = {0.95, 0.46, -0.55}, .base = 0.0, .turn = 0.25, .seated = true});
  vec3 phonePos = {0.78, 1.04, -0.30};
  attachPhoneToPoint(*w, phonePos, 0.35, -0.40);

  renz->key({.t = 0.0, .dur = 0, .face = "suspicious", .pose = "driveFront", .gaze = vec2{-0.18, 0.40},
             .yaw = -0.10, .gripL = phonePos, .talk = "off", .wind = 0.88})
       .key({.t = 0.48, .dur = 0.14, .face = "smug", .gaze = vec2{0.05, 0.02}, .yaw = 0.12, .tilt = 4, .talk = "calm"})
       .key({.t = 1.90, .dur = 0.16, .face = "wince", .browL = 10, .yaw = -0.16, .tilt = -5, .talk = "calm"})
       .key({.t = 3.20, .dur = 0.14, .face = "smug", .yaw = 0.08, .talk = "calm"})
       .key({.t = 3.85, .dur = 0.12, .face = "suspicious", .talk = "off"})
       .blink({0.42, 1.82, 3.12})
       .live(*w);

  // Messenger GC Voice Note Card cleanly at 14.5%-29% (100% below @kwentukutu watermark & above Renz's hair!)
  N card = ph::gcBubbleCard("MARCO", "M", "#2f8254", "\"OTW na bro! Traffic!\"", true, {0.95, 1.72, -0.35}, 0, 0.58, 0.18);
  card->dynamic = true;
  w->add(card);
  w->tick([card](double t, World&) {
    double popY = (t < 0.16) ? (1.78 - 0.06 * (t / 0.16)) : 1.72;
    card->pos = {0.95, popY, -0.35};
  });

  w->nearShadow = {{0.95, 1.0, -0.55}, 8};
  w->camera = cameraPath({
    {.t = 0.0, .p = {1.06, 1.38, 1.20}, .look = vec3{0.95, 1.38, -0.55}, .fov = 43, .creep = 0.05}
  });
  return w;
}

// ================================================================== SHOT 3 (7.75 - 10.90, 3.15s)
// SMASH-CUT LAUGH #1: "Eh dinig na dinig yung alarm niya! Kakagising pa lang!"
// Zero wrong lip-sync (talk="off"), distinct mustard sleep tee + Fair skin, ONE smartphone + ringing RED twin-bell alarm clock!
std::shared_ptr<World> lie1MarcoBedShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.80, 0.55});
  w->look.face.cast = "#f8ecd8";
  breathe(*w, {.place = "room"});
  // Marco's sage-green sunlit bedroom!
  w->add(ph::pinoyBedroomStyled(*w, "#bfd2be", "#3b6b5d", true, true, "DEC"));

  // Classic RED twin-bell alarm clock visibly ringing & bouncing on the nightstand!
  N clock = ph::alarmClock({-0.44, 0.54, -1.44}, 0.28, "#d9362e");
  clock->dynamic = true;
  w->add(clock);
  w->tick([clock](double t, World&) {
    double cyc = std::fmod(t, 0.68);
    bool ring = (cyc < 0.42);
    double jx = ring ? std::sin(t * 88.0) * 0.015 : 0.0;
    double jy = ring ? std::fabs(std::sin(t * 44.0)) * 0.016 : 0.0;
    double rz = ring ? std::sin(t * 68.0) * 0.14 : 0.0;
    clock->pos = {-0.44 + jx, 0.54 + jy, -1.44};
    clock->rot = euler(0, 0.28, rz);
  });

  // Marco in warm mustard sleep tee + Fair skin (100% distinct from Renz!), sitting groggily on bed edge!
  auto marco = ph::actor(*w, ph::profile("marco", ph::Outfit::CasualTee, "#dfa03a", ph::SkinTone::Fair),
                         {.at = {-0.98, 0.52, -0.82}, .base = 0.42, .turn = 0.45, .seated = true});
  // ONE smartphone held cleanly to his left side (unclipped inside frame & clear of chin/neck!)
  vec3 heldPhone = {-1.16, 1.03, -0.54};
  attachPhoneToPoint(*w, heldPhone, 0.42, -0.30);

  // Silent expressive sleepy acting ONLY (talk = "off" — Renz's voiceover is narrating!)
  marco->key({.t = 0.0, .dur = 0, .face = "asleep", .pose = "driveFront", .lean = 10, .tilt = -9,
              .gripL = heldPhone, .gripR = vec3{-0.52, 0.72, -1.32}, .talk = "off"})
        .key({.t = 0.75, .dur = 0.22, .face = "tired", .eyes = "sleepy", .mouth = "ooh",
              .gaze = vec2{0.45, 0.35}, .yaw = 0.22, .tilt = -5, .gripR = vec3{-0.46, 0.74, -1.40}})
        .key({.t = 1.65, .dur = 0.18, .face = "dazed", .eyes = "half", .mouth = "flat",
              .gaze = vec2{-0.35, 0.35}, .yaw = -0.10, .lean = 12, .sweat = 0.55})
        .key({.t = 2.55, .dur = 0.20, .face = "tired", .eyes = "sleepy", .mouth = "pout", .tilt = -10})
        .blink({0.68, 1.58, 2.48})
        .live(*w);

  w->nearShadow = {{-0.8, 0.8, -1.0}, 10};
  w->camera = cameraPath({
    {.t = 0.0, .p = {-0.14, 1.24, 1.12}, .look = vec3{-0.84, 1.00, -0.95}, .fov = 60, .creep = 0.12}
  });
  return w;
}

// ================================================================== SHOT 4 (10.90 - 13.70, 2.80s)
// SMASH-CUT LAUGH #2: "Wait lang Renz, ang bagal ng jeep!"
std::shared_ptr<World> lie2BeaEatShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.82, 0.55});
  w->look.face.cast = "#f8edd8";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoySala(*w));

  w->add(ph::pinoyMealPlate({0.06, 0.80, 0.22}, 0.05));
  w->add(ph::patisBottle({-0.64, 0.80, 0.24}, 0.15));

  // Bea seated cleanly at the dining table (pose="driveFront", hip at y=0.45, head at y~1.30!)
  auto bea = ph::actor(*w, ph::profile("bea", ph::Outfit::CasualTee, "#d85a4a"),
                       {.at = {0.14, 0.45, -0.45}, .base = 0.0, .turn = 0.35, .seated = true});
  vec3 phonePos = {-0.08, 1.16, -0.18};
  attachPhoneToPoint(*w, phonePos, 0.30, -0.15);

  bea->key({.t = 0.0, .dur = 0, .face = "content", .pose = "driveFront", .gaze = vec2{-0.15, 0.20},
            .gripL = phonePos, .gripR = vec3{0.20, 0.88, 0.12}, .talk = "calm"})
      .key({.t = 0.85, .dur = 0.16, .face = "cheerful", .tilt = 4, .gripR = vec3{0.14, 1.06, -0.04}, .talk = "calm"})
      .key({.t = 1.95, .dur = 0.16, .face = "happy", .gaze = vec2{-0.35, 0.08}, .yaw = -0.15, .talk = "calm"})
      .key({.t = 2.60, .dur = 0.12, .face = "content", .talk = "off"})
      .blink({0.78, 1.88})
      .live(*w);

  auto nanay = ph::actor(*w, ph::profile("nanay", ph::Outfit::DasterApron), {.at = {-1.02, 0, -0.22}, .base = 0.85});
  nanay->key({.t = 0.0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{0.55, 0.05}}).live(*w);

  // Crisp Messenger Voice Note Card cleanly below @kwentukutu watermark & above Bea's head!
  N card = ph::gcBubbleCard("BEA", "B", "#d85a4a", "\"Nasa jeep na ako!\"", true, {0.12, 1.70, -0.28}, 0, 0.84, 0.255);
  w->add(card);

  w->nearShadow = {{0, 0.9, 0.0}, 10};
  w->camera = cameraPath({
    {.t = 0.0, .p = {0.22, 1.40, 1.70}, .look = vec3{0.10, 1.28, -0.32}, .fov = 58, .creep = 0.08}
  });
  return w;
}

// ================================================================== SHOT 5 (13.70 - 16.25, 2.55s)
// TWO-SHOT ANGLE FLIP: "Ay, Nay — paabot po nung patis!" (Nanay blinks deadpan holding PATIS!)
std::shared_ptr<World> lie2BeaPatisShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.82, 0.55});
  w->look.face.cast = "#f8edd8";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoySala(*w));

  w->add(ph::pinoyMealPlate({0.08, 0.80, 0.22}, 0.05));
  vec3 patisPos = {-0.46, 1.04, -0.02};
  w->add(ph::patisBottle(patisPos, 0.22));

  // Bea seated cleanly on chair turning cheerfully toward Nanay while still holding phone mic!
  auto bea = ph::actor(*w, ph::profile("bea", ph::Outfit::CasualTee, "#d85a4a"),
                       {.at = {0.32, 0.45, -0.42}, .base = -0.35, .turn = 0.25, .seated = true});
  vec3 phonePos = {0.42, 1.12, -0.16};
  attachPhoneToPoint(*w, phonePos, -0.45, -0.15);

  bea->key({.t = 0.0, .dur = 0, .face = "happy", .pose = "driveFront", .gaze = vec2{-0.75, -0.05},
            .yaw = -0.35, .gripR = phonePos, .talk = "calm"})
      .key({.t = 0.45, .dur = 0.16, .face = "cheerful", .gaze = vec2{-0.85, -0.10}, .yaw = -0.55,
            .lean = 6, .gripL = vec3{-0.08, 1.02, -0.10}, .talk = "calm"})
      .key({.t = 2.05, .dur = 0.14, .face = "happy", .talk = "off"})
      .blink({0.38, 1.95})
      .live(*w);

  auto nanay = ph::actor(*w, ph::profile("nanay", ph::Outfit::DasterApron), {.at = {-0.76, 0, -0.22}, .base = 0.45});
  nanay->key({.t = 0.0, .dur = 0, .face = "content", .pose = "relaxed", .gaze = vec2{0.65, 0.10},
              .yaw = 0.25, .gripR = patisPos})
        .key({.t = 0.95, .dur = 0.14, .face = "deadpan", .gaze = vec2{0.70, 0.05}, .browL = 8, .tilt = -4})
        .key({.t = 1.75, .dur = 0.14, .face = "suspicious", .gaze = vec2{0.60, 0.15}})
        .blink({0.88, 1.68})
        .live(*w);

  w->nearShadow = {{-0.2, 0.9, -0.1}, 10};
  // Generous unclipped two-shot showing BOTH Nanay (holding PATIS!) and Bea (holding phone + kanin plate!)
  w->camera = cameraPath({
    {.t = 0.0, .p = {-0.18, 1.38, 2.58}, .look = vec3{-0.16, 1.15, -0.26}, .fov = 62, .creep = 0.08}
  });
  return w;
}

// ================================================================== SHOT 6 (16.25 - 18.90, 2.65s)
// "Tapos si Paolo — nasa kanto na raw!"
std::shared_ptr<World> gcPaoloLieShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.55});
  w->look.face.cast = "#f8edd9";
  breathe(*w, {.place = "city"});
  w->add(renzBedroom(*w, true));

  auto renz = ph::actor(*w, ph::profile("kuya", ph::Outfit::PambahaySando, "#e8edf2"),
                        {.at = {0.95, 0.46, -0.55}, .base = 0.0, .turn = 0.25, .seated = true});
  vec3 phonePos = {1.10, 1.06, -0.30};
  attachPhoneToPoint(*w, phonePos, -0.30, -0.40);

  renz->key({.t = 0.0, .dur = 0, .face = "wince", .pose = "driveFront", .gaze = vec2{0.20, 0.32},
             .yaw = 0.12, .gripR = phonePos, .talk = "calm", .wind = 0.90})
       .key({.t = 0.65, .dur = 0.16, .face = "laugh", .yaw = -0.14, .tilt = -6, .pop = 0.35, .talk = "calm"})
       .key({.t = 1.75, .dur = 0.14, .face = "grin", .browR = 10, .yaw = 0.10, .talk = "calm"})
       .key({.t = 2.45, .dur = 0.12, .face = "smug", .talk = "off"})
       .blink({0.58, 1.68})
       .live(*w);

  N card = ph::gcBubbleCard("PAOLO", "P", "#2f75c4", "\"Nasa kanto na! Pramis!\"", true, {0.95, 1.72, -0.35}, 0, 0.58, 0.18);
  w->add(card);

  w->nearShadow = {{0.95, 1.0, -0.55}, 8};
  w->camera = cameraPath({
    {.t = 0.0, .p = {0.84, 1.38, 1.20}, .look = vec3{0.95, 1.38, -0.55}, .fov = 43, .creep = 0.05}
  });
  return w;
}

// ================================================================== SHOT 7 (18.90 - 21.95, 3.05s)
// SMASH-CUT LAUGH #3: "Eh may tunog pa ng tabo sa background! Hindi pa naliligo!"
// Inside our BRAND-NEW 3D Tiled Pinoy CR / Bathroom (zero copy-paste bedroom, zero wrong lip-sync!)
std::shared_ptr<World> lie3PaoloTaboShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.45});
  w->look.face.cast = "#f8f0e4";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoyCR(*w));

  // Paolo barefoot in light sky-blue PambahaySando inside his tiled Pinoy CR holding bright blue TABO + smartphone!
  auto paolo = ph::actor(*w, ph::profile("paolo", ph::Outfit::PambahaySando, "#cce5f6"),
                         {.at = {0.10, 0, -0.68}, .base = 0.0, .turn = 0.35});
  vec3 taboHandle = {-0.28, 0.96, -0.42};
  vec3 phonePos   = {0.31, 1.16, -0.38};
  N taboNode = ph::tabo({-0.44, 0.85, -0.42}, 0.12, "#2f94e0");
  taboNode->dynamic = true;
  w->add(taboNode);
  w->tick([taboNode](double t, World&) {
    double dip = std::sin(t * 4.8) * 0.045;
    taboNode->pos = {-0.44, 0.85 + dip, -0.42};
    taboNode->rot = euler(0.10 * std::sin(t * 4.8), 0.12, 0.18 * std::sin(t * 4.8));
  });
  attachPhoneToPoint(*w, phonePos, -0.35, -0.15);

  // Silent awkward sweating acting ONLY (talk = "off" — Renz's voiceover is roasting him!)
  paolo->key({.t = 0.0, .dur = 0, .face = "nervous", .pose = "relaxed", .gaze = vec2{0.18, 0.05},
              .sweat = 0.85, .gripL = taboHandle, .gripR = phonePos, .talk = "off"})
        .key({.t = 0.95, .dur = 0.16, .face = "nervousPeak", .gaze = vec2{-0.50, 0.30}, .yaw = -0.14,
              .sweat = 0.95, .tilt = 5})
        .key({.t = 1.95, .dur = 0.16, .face = "wince", .eyes = "wide", .mouth = "gritted",
              .gaze = vec2{0.35, 0.12}, .yaw = 0.12, .sweat = 1.0, .shake = 2.5})
        .blink({0.88, 1.88})
        .live(*w);

  w->nearShadow = {{0.0, 0.8, -0.8}, 8};
  // Clean CR reveal showing tiled walls, chrome faucet, red timba, soap shelf, towel rail, & Paolo w/ blue tabo!
  w->camera = cameraPath({
    {.t = 0.0, .p = {0.02, 1.30, 1.48}, .look = vec3{-0.06, 1.06, -0.85}, .fov = 62, .creep = 0.12}
  });
  return w;
}

// ================================================================== SHOT 8 (21.95 - 25.00, 3.05s)
// "Last five minutes! Ayan oh, sinend ko na yung picture —"
std::shared_ptr<World> renzUltimatum1Shot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.55});
  w->look.face.cast = "#f8edd9";
  breathe(*w, {.place = "city"});
  w->add(renzBedroom(*w, true));

  auto renz = ph::actor(*w, ph::profile("kuya", ph::Outfit::PambahaySando, "#e8edf2"),
                        {.at = {0.95, 0.46, -0.55}, .base = 0.0, .turn = 0.25, .seated = true});
  vec3 phonePos = {1.12, 1.12, -0.30};
  attachPhoneToPoint(*w, phonePos, -0.35, -0.15);

  renz->key({.t = 0.0, .dur = 0, .face = "angry", .pose = "driveFront", .lean = 6,
             .gripR = phonePos, .talk = "shout", .wind = 0.94, .pop = 0.55})
       .key({.t = 1.45, .dur = 0.14, .face = "stern", .yaw = 0.15, .tilt = -4, .talk = "shout"})
       .key({.t = 2.15, .dur = 0.14, .face = "smug", .brows = "angry", .yaw = -0.08, .talk = "shout"})
       .blink({1.38, 2.08})
       .live(*w);

  // Sent waiting-shed photo card (with sneaky "NOV 12, 2024" clue!) cleanly at 14%-31% (ZERO overlap with watermark or hair!)
  N photo = ph::gcPhotoCard({0.95, 1.71, -0.35}, 0, 0.52, 0.225);
  photo->dynamic = true;
  w->add(photo);
  w->tick([photo](double t, World&) {
    if (t < 1.55) {
      photo->pos = {0.95, 9.0, -0.35};
    } else {
      double u = std::min(1.0, (t - 1.55) / 0.16);
      photo->pos = {0.95, 1.78 - 0.07 * u, -0.35};
    }
  });

  w->nearShadow = {{0.95, 1.0, -0.55}, 8};
  w->camera = cameraPath({
    {.t = 0.0, .p = {0.95, 1.38, 1.20}, .look = vec3{0.95, 1.38, -0.55}, .fov = 43, .creep = 0.05}
  });
  return w;
}

// ================================================================== SHOT 9 (25.00 - 28.20, 3.20s)
// "dito na ako sa waiting shed! Pag wala pa kayo, uuwi na ako!"
std::shared_ptr<World> renzUltimatum2Shot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.55});
  w->look.face.cast = "#f8edd9";
  breathe(*w, {.place = "city"});
  w->add(renzBedroom(*w, true));

  auto renz = ph::actor(*w, ph::profile("kuya", ph::Outfit::PambahaySando, "#e8edf2"),
                        {.at = {0.95, 0.46, -0.55}, .base = 0.0, .turn = 0.25, .seated = true});
  vec3 phonePos = {0.78, 1.12, -0.30};
  attachPhoneToPoint(*w, phonePos, 0.35, -0.15);

  renz->key({.t = 0.0, .dur = 0, .face = "angry", .pose = "driveFront", .lean = 8,
             .gripL = phonePos, .talk = "shout", .wind = 0.96})
       .key({.t = 1.40, .dur = 0.14, .face = "mean", .yaw = -0.14, .tilt = 5, .lean = 10, .pop = 0.45, .talk = "shout"})
       .key({.t = 2.75, .dur = 0.12, .face = "stern", .talk = "off"})
       .blink({1.32, 2.68})
       .live(*w);

  w->nearShadow = {{0.95, 1.0, -0.55}, 8};
  w->camera = cameraPath({
    {.t = 0.0, .p = {1.04, 1.34, 1.04}, .look = vec3{0.95, 1.32, -0.55}, .fov = 42, .creep = 0.06}
  });
  return w;
}

// ================================================================== SHOT 10 (28.20 - 30.25, 2.05s)
// VOICE-LOCKED PANIC CUT 1: (<gasp> "Hala, lagot!") — BEA reacts in shock right on HER OWN female voice!!
std::shared_ptr<World> panicBeaShockShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.82, 0.55});
  w->look.face.cast = "#f8edd8";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoySala(*w));
  w->add(ph::pinoyMealPlate({0.06, 0.80, 0.22}, 0.05));

  auto bea = ph::actor(*w, ph::profile("bea", ph::Outfit::CasualTee, "#d85a4a"),
                       {.at = {0.14, 0.45, -0.45}, .base = 0.0, .turn = 0.35, .seated = true});
  vec3 phonePos = {-0.08, 1.12, -0.18};
  attachPhoneToPoint(*w, phonePos, 0.30, -0.20);

  bea->key({.t = 0.0, .dur = 0, .face = "surprised", .pose = "driveFront", .gaze = vec2{-0.22, 0.28},
            .gripL = phonePos, .talk = "off"})
      .key({.t = 0.32, .dur = 0.10, .face = "shock", .sweat = 0.90, .talk = "shout", .pop = 1.0})
      .key({.t = 1.35, .dur = 0.12, .face = "panic", .sweat = 1.0, .shake = 3.5, .lean = 8, .talk = "shout"})
      .live(*w);

  w->nearShadow = {{0.1, 0.9, -0.2}, 10};
  w->camera = cameraPath({
    {.t = 0.0, .p = {0.22, 1.38, 1.42}, .look = vec3{0.10, 1.24, -0.35}, .fov = 54, .creep = 0.16}
  });
  return w;
}

// ================================================================== SHOT 11 (30.25 - 32.75, 2.50s)
// VOICE-LOCKED PANIC CUT 2: "Nandoon na pala si Renz! Nay, alis na po ako!"
std::shared_ptr<World> panicBeaRunShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.82, 0.55});
  w->look.face.cast = "#f8edd8";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoySala(*w));
  w->add(ph::pinoyMealPlate({0.08, 0.80, 0.22}, 0.05));

  vec3 patisPos = {-0.48, 1.04, -0.04};
  w->add(ph::patisBottle(patisPos, 0.22));

  auto bea = ph::actor(*w, ph::profile("bea", ph::Outfit::CasualTee, "#d85a4a"),
                       {.at = {0.28, 0, -0.35}, .base = 0.15, .turn = 0.85});
  bea->key({.t = 0.0, .dur = 0, .face = "panic", .pose = "relaxed", .gaze = vec2{-0.65, 0.0},
            .yaw = -0.35, .sweat = 1.0, .talk = "shout", .pop = 0.8})
      .key({.t = 1.15, .dur = 0.14, .face = "panic", .yaw = 0.40, .talk = "shout"})
      .key({.t = 1.30, .dur = 1.15, .ease = "linear", .face = "terror", .at = vec3{2.15, 0, -0.10}, .walk = 1, .talk = "shout"})
      .blink({1.08})
      .live(*w);

  auto nanay = ph::actor(*w, ph::profile("nanay", ph::Outfit::DasterApron), {.at = {-0.78, 0, -0.22}, .base = 0.45});
  nanay->key({.t = 0.0, .dur = 0, .face = "surprised", .pose = "relaxed", .gaze = vec2{0.65, 0.0}, .gripR = patisPos})
        .key({.t = 1.45, .dur = 0.18, .face = "dazed", .gaze = vec2{0.90, 0.05}, .yaw = 0.42})
        .blink({1.38})
        .live(*w);

  w->nearShadow = {{0.0, 0.9, -0.2}, 10};
  w->camera = cameraPath({
    {.t = 0.0, .p = {-0.26, 1.38, 2.72}, .look = vec3{-0.20, 1.15, -0.28}, .fov = 64, .creep = 0.08}
  });
  return w;
}

// ================================================================== SHOT 12 (32.75 - 33.60, 0.85s)
// SILENT FOLEY PANIC CUT 3 (ZERO wrong voiceover!): Mustard-tee Marco leaps off bed & bolts!
std::shared_ptr<World> panicMarcoShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.45, 0.80, 0.55});
  w->look.face.cast = "#f8ecd8";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoyBedroomStyled(*w, "#bfd2be", "#3b6b5d", true, true, "DEC"));
  w->add(ph::alarmClock({-0.44, 0.54, -1.44}, 0.28, "#d9362e"));

  auto marco = ph::actor(*w, ph::profile("marco", ph::Outfit::CasualTee, "#dfa03a", ph::SkinTone::Fair),
                         {.at = {-0.38, 0, -0.58}, .base = 0.35, .turn = 0.85});
  marco->key({.t = 0.0, .dur = 0, .face = "shock", .pose = "armsUp", .sweat = 1.0, .pop = 1.0, .talk = "off"})
        .key({.t = 0.22, .dur = 0.62, .ease = "linear", .face = "terror", .pose = "relaxed",
              .at = vec3{0.68, 0, -0.18}, .walk = 1})
        .live(*w);

  w->nearShadow = {{0.0, 0.8, -0.6}, 10};
  w->camera = cameraPath({
    {.t = 0.0, .p = {-0.08, 1.36, 1.98}, .look = vec3{-0.05, 1.12, -0.52}, .fov = 64, .roll = 0.05},
    {.t = 0.85, .p = {0.16, 1.36, 1.92}, .look = vec3{0.25, 1.12, -0.35}, .fov = 64, .roll = 0.05, .ease = "linear"}
  });
  return w;
}

// ================================================================== SHOT 13 (33.60 - 34.45, 0.85s)
// SILENT FOLEY PANIC CUT 4 (ZERO wrong voiceover!): Paolo in tiled Pinoy CR drops blue tabo & bolts!
std::shared_ptr<World> panicPaoloShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.45});
  w->look.face.cast = "#f8f0e4";
  breathe(*w, {.place = "room"});
  w->add(ph::pinoyCR(*w));

  N droppedTabo = ph::tabo({-0.44, 0.85, -0.42}, 0.12, "#2f94e0");
  droppedTabo->dynamic = true;
  w->add(droppedTabo);
  w->tick([droppedTabo](double t, World&) {
    if (t < 0.12) {
      droppedTabo->pos = {-0.44, 0.85, -0.42};
      droppedTabo->rot = euler(0, 0.12, 0);
    } else if (t < 0.36) {
      double u = (t - 0.12) / 0.24;
      double y = std::max(0.06, 0.85 - 0.79 * u * u);
      droppedTabo->pos = {-0.44 - 0.06 * u, y, -0.42 + 0.14 * u};
      droppedTabo->rot = euler(u * 1.45, 0.12 + u * 0.5, u * 0.8);
    } else {
      double b = std::max(0.0, std::sin((t - 0.36) * 20.0)) * std::exp(-(t - 0.36) * 7.5) * 0.07;
      droppedTabo->pos = {-0.50, 0.06 + b, -0.28};
      droppedTabo->rot = euler(1.45, 0.62, 0.8);
    }
  });

  auto paolo = ph::actor(*w, ph::profile("paolo", ph::Outfit::PambahaySando, "#cce5f6"),
                         {.at = {0.06, 0, -0.64}, .base = 0.0, .turn = 0.85});
  paolo->key({.t = 0.0, .dur = 0, .face = "terror", .pose = "armsUp", .sweat = 1.0, .shake = 5.0, .pop = 1.0, .talk = "off"})
        .key({.t = 0.24, .dur = 0.60, .ease = "linear", .face = "panic", .pose = "relaxed",
              .at = vec3{0.82, 0, -0.35}, .walk = 1})
        .live(*w);

  w->nearShadow = {{0.0, 0.8, -0.7}, 8};
  w->camera = cameraPath({
    {.t = 0.0, .p = {0.02, 1.30, 1.56}, .look = vec3{-0.04, 1.04, -0.78}, .fov = 64, .roll = -0.05},
    {.t = 0.85, .p = {0.16, 1.30, 1.52}, .look = vec3{0.18, 1.04, -0.68}, .fov = 64, .roll = -0.05, .ease = "linear"}
  });
  return w;
}

// ================================================================== SHOT 13 (34.45 - 37.90, 3.45s)
// THE KILLER 3D CAMERA PULL-OUT TWIST!!
// "<chuckle> Lumang picture lang yun... at least mauuna na sila doon."
std::shared_ptr<World> twistPulloutShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.55});
  w->look.face.cast = "#f8edd9";
  breathe(*w, {.place = "room"});
  w->add(renzBedroom(*w, true));

  // Renz seated cleanly on the monobloc chair in his bedroom, spinning blue electric fan blasting his face!
  auto renz = ph::actor(*w, ph::profile("kuya", ph::Outfit::PambahaySando, "#e8edf2"),
                        {.at = {0.95, 0.46, -0.55}, .base = 0.0, .turn = 0.25, .seated = true});
  vec3 phonePos = {1.12, 1.04, -0.30};
  attachPhoneToPoint(*w, phonePos, -0.25, -0.40);

  renz->key({.t = 0.0, .dur = 0, .face = "smug", .pose = "driveFront", .gaze = vec2{0.0, 0.02},
             .gripR = phonePos, .talk = "calm", .wind = 0.92})
       .key({.t = 0.45, .dur = 0.16, .face = "grin", .browL = 10, .tilt = 5, .talk = "calm", .wind = 0.92})
       .key({.t = 1.75, .dur = 0.16, .face = "cheerful", .yaw = -0.15, .tilt = -4, .talk = "calm"})
       .key({.t = 3.05, .dur = 0.14, .face = "smug", .talk = "off"})
       .blink({0.38, 1.68})
       .live(*w);

  w->nearShadow = {{0.2, 1.0, -0.5}, 12};
  // STARTS ON EXACT SAME TIGHT SKY CROP AS SHOT 1 (0.00..0.18s) -> SNAPPY DRAMATIC 3D CAMERA PULL-OUT (0.18..1.45s!)
  // REVEALING THE SPINNING BLUE ELECTRIC FAN, UNMADE BED, & BEDROOM WALLS FOR OVER HALF THE SHOT!!
  w->camera = cameraPath({
    {.t = 0.00, .p = {0.95, 1.38, 1.18}, .look = vec3{0.95, 1.38, -0.55}, .fov = 43},
    {.t = 0.18, .p = {0.95, 1.38, 1.18}, .look = vec3{0.95, 1.38, -0.55}, .fov = 43},
    {.t = 1.45, .p = {0.42, 1.34, 2.75}, .look = vec3{0.44, 1.05, -0.55}, .fov = 64, .ease = "out"},
    {.t = 3.45, .p = {0.38, 1.34, 2.86}, .look = vec3{0.44, 1.05, -0.55}, .fov = 64, .ease = "linear"}
  });
  return w;
}

// ================================================================== SHOT 14 (37.90 - 40.80, 2.90s)
// "<chuckle> Makaligo na nga." + 1.5s cheeky wink hold holding his OWN bright blue Pinoy TABO (callback!)
std::shared_ptr<World> twistEndingShot() {
  auto w = std::make_shared<World>("cityDay");
  w->sun({0.35, 0.85, 0.55});
  w->look.face.cast = "#f8edd9";
  breathe(*w, {.place = "room"});
  w->add(renzBedroom(*w, true));

  // Hilarious full-circle callback: Renz picks up his OWN bright sky-blue Pinoy tabo while winking!
  auto renz = ph::actor(*w, ph::profile("kuya", ph::Outfit::PambahaySando, "#e8edf2"),
                        {.at = {0.72, 0, -0.35}, .base = -0.10, .turn = 0.35});
  vec3 taboGrip = {0.36, 0.96, -0.10};
  N renzTabo = ph::tabo({0.20, 0.85, -0.10}, 0.08, "#3498e0");
  renzTabo->dynamic = true;
  w->add(renzTabo);
  w->tick([renzTabo](double t, World&) {
    double bob = std::sin(t * 3.8) * 0.018;
    renzTabo->pos = {0.20, 0.85 + bob, -0.10};
    renzTabo->rot = euler(0, 0.08, 0.08 * std::sin(t * 3.8));
  });

  renz->key({.t = 0.0, .dur = 0, .face = "smug", .pose = "handOnHip", .gaze = vec2{0.0, 0.0},
             .gripL = taboGrip, .talk = "calm", .wind = 0.72})
       .key({.t = 0.45, .dur = 0.14, .face = "grin", .tilt = 4, .talk = "calm"})
       .key({.t = 1.15, .dur = 0.12, .face = "smug", .talk = "off"})
       .key({.t = 1.40, .dur = 0.14, .face = "wink", .tilt = -4, .pop = 0.38, .wind = 0.78})
       .blink({1.30})
       .live(*w);

  w->nearShadow = {{0.3, 0.9, -0.4}, 10};
  w->camera = cameraPath({
    {.t = 0.0, .p = {0.32, 1.36, 2.48}, .look = vec3{0.34, 1.12, -0.35}, .fov = 62, .creep = 0.08}
  });
  return w;
}

}  // namespace

RK_SCENE(ep002_otw) {
  Film f = joinShots({
    {"hook_renz_wind",  3.70, hookRenzWindShot},   //  0.00 -  3.70
    {"gc_marco_lie",    4.05, gcMarcoLieShot},     //  3.70 -  7.75
    {"lie1_marco_bed",  3.15, lie1MarcoBedShot},   //  7.75 - 10.90
    {"lie2_bea_eat",    2.80, lie2BeaEatShot},     // 10.90 - 13.70
    {"lie2_bea_patis",  2.55, lie2BeaPatisShot},   // 13.70 - 16.25
    {"gc_paolo_lie",    2.65, gcPaoloLieShot},     // 16.25 - 18.90
    {"lie3_paolo_tabo", 3.05, lie3PaoloTaboShot},  // 18.90 - 21.95
    {"renz_ultimatum1", 3.05, renzUltimatum1Shot}, // 21.95 - 25.00
    {"renz_ultimatum2", 3.20, renzUltimatum2Shot}, // 25.00 - 28.20
    {"panic_bea_shock", 2.05, panicBeaShockShot},  // 28.20 - 30.25 (Bea voice: <gasp> Hala, lagot!)
    {"panic_bea_run",   2.50, panicBeaRunShot},    // 30.25 - 32.75 (Bea voice: Nandoon na pala si Renz! Nay, alis na po ako!)
    {"panic_marco",     0.85, panicMarcoShot},     // 32.75 - 33.60 (Silent Foley: Marco bolts!)
    {"panic_paolo",     0.85, panicPaoloShot},     // 33.60 - 34.45 (Silent Foley: Paolo drops tabo & bolts!)
    {"twist_pullout",   3.45, twistPulloutShot},   // 34.45 - 37.90
    {"twist_ending",    2.90, twistEndingShot},    // 37.90 - 40.80
  });

  f.captions = {
    {"Hoy!",                    0.00, 0.52},
    {"Ala-una na!",             0.52, 1.38},
    {"Asan na kayo?!",          1.38, 2.35},
    {"Kanina pa ako dito!",     2.35, 3.65},

    {"Nag-voice note",          4.12, 4.86},
    {"si Marco —",              4.86, 5.58},
    {"OTW na raw,",             5.58, 6.82},
    {"traffic lang!",           6.82, 7.68},

    {"Eh dinig na dinig",       7.96, 8.82},
    {"yung alarm niya!",        8.82, 9.60},
    {"Kakagising pa lang!",     9.60, 10.78},

    {"Wait lang Renz,",        11.12, 12.22},
    {"ang bagal ng jeep!",     12.22, 13.65},

    {"Ay, Nay —",              13.72, 14.82},
    {"paabot po ng patis!",    14.82, 16.10},

    {"Tapos si Paolo —",       16.52, 17.75},
    {"nasa kanto na raw!",     17.75, 18.84},

    {"Eh may tunog pa",        19.04, 19.72},
    {"ng TABO",                19.72, 20.18},
    {"sa background!",         20.18, 20.84},
    {"Hindi pa naliligo!",     20.84, 21.84},

    {"Last five minutes!",     22.14, 23.62},
    {"Ayan oh, sinend ko",     23.62, 24.42},
    {"na yung picture —",      24.42, 24.98},

    {"dito na ako sa",         25.06, 25.56},
    {"waiting shed!",          25.56, 26.36},
    {"Pag wala pa kayo,",      26.36, 27.08},
    {"uuwi na ako!",           27.08, 28.05},

    {"Hala, lagot!",           28.65, 30.35},
    {"Nandoon na pala",        30.35, 31.05},
    {"si Renz!",               31.05, 31.65},
    {"Nay, alis na po ako!",   31.65, 32.92},

    {"Lumang picture",         34.55, 35.34},
    {"lang yun...",            35.34, 36.12},
    {"at least mauuna",        36.12, 37.02},
    {"na sila doon!",          37.02, 37.72},

    {"Makaligo na nga.",       38.25, 39.45},
  };

  return f;
}
