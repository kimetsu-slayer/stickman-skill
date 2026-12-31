# Reusable Pinoy 3D & Character Asset Library (`assets_ph/`)

> [!IMPORTANT]
> **REFERENCE IMPLEMENTATION FOR `@kwentukutu` — CUSTOMIZE FOR YOUR OWN CHANNEL!**
> If you or your AI agent cloned this repository to build a **different** page/channel, treat these headers (`pinoy_cast.h`, `pinoy_school.h`, `pinoy_street.h`, `pinoy_vehicles.h`, `pinoy_rooms.h`, `pinoy_props.h`) as an **architectural reference only**:
> - **Create your own cast** (new hairstyles, outfits, accessories, color palettes, and names — do NOT reuse `marco`, `claire`, `kuya`, `nanay`, `tatay`, `paolo`, `bea` verbatim).
> - **Customize signature 3D sets & signage** (change store names like `"ALING NENA'S SARI-SARI STORE"`, jeepney routes like `"CUBAO - QUIAPO"`, classroom boards, and wall colors) so your videos have a distinct visual identity and avoid Facebook/TikTok Limited Originality of Content (LOC) collisions.

All reusable custom Pinoy characters, modular outfits, 3D sets, vehicles, and props live here — **keeping `cartoon-shorts/` 100% read-only and untouched**.

Because `cartoon-shorts/scripts/short.py` compiles scenes with `-I cartoon-shorts/engine/src`, links all `kit/*.cpp` engine object files, and tracks header dependencies via `-MMD`, any film in `films/` can include these headers in one line:

```cpp
#include "kit.h"
#include "../assets_ph/pinoy_cast.h"
```

---

## 1. Custom Pinoy Cast & Modular Outfits (`assets_ph/pinoy_cast.h`)

`ph::Actor` links directly to the engine's internal `kit/people_int.h` functions (`drawFigure`, `poseOf`, `faceOf`, `walkPose`, `talkMouth`, `carryShades`, `reachArm`, `moveHand`, etc.), so **100% of built-in animation features work identically to `rk::Actor`**:
- All **31 built-in faces** (`angry`, `asleep`, `cheerful`, `content`, `dazed`, `deadpan`, `drive`, `glance`, `grin`, `happy`, `laugh`, `mean`, `nervous`, `nervousPeak`, `notice`, `panic`, `relieved`, `sad`, `shock`, `smug`, `spot`, `stern`, `surprised`, `surprisedL`, `suspicious`, `talk`, `terror`, `tired`, `wince`, `wink`) + `.eyes` / `.brows` / `.mouth` overrides
- All **25+ built-in poses** + planted-foot **3D walk cycle** (`walk = 1`)
- Auto & placed **blinks**, **eye-leads-head gaze**, `.dart`, `.sweat`, `.shake`, `.pop`, `.wind`, `.squeeze`
- **Lip-sync** (`.talk = "calm" | "shout" | "off"`), `.gripL`/`.gripR`, `.pressL`/`.pressR`, `.putOnShades()`, `ph::seatDriver()`, and ground shadows

### Current Starter Cast (`ph::profile(who, outfit, accent, skin, glasses)`)
| ID (`who`) | Archetype | Default Outfit | Default Skin Tone | Signature Details |
| :--- | :--- | :--- | :--- | :--- |
| `marco` | Pinoy Teen / College Guy | `SchoolBoy` | `SkinTone::Warm` | Soft side-swept dark hair with swaying front lock, optional glasses |
| `claire` | Pinoy Teen / College Girl | `SchoolGirl` | `SkinTone::Fair` | Sleek dark layered hair w/ wispy bangs (collar-clear chin cut), coral hairclip, gold studs |
| `kuya` | Pinoy Barkada / Kuya / Driver | `CasualTee` | `SkinTone::Moreno` | Short textured crop w/ energetic top tuft, slightly broader build |
| `nanay` | Pinoy Nanay / Tita | `DasterApron` | `SkinTone::Moreno` | Warm espresso hair parted into cozy back bun, pearl stud earrings |
| `tatay` | Pinoy Tatay / Manong | `PoloBarong` | `SkinTone::DeepTan` | Sculpted graying side-combed hair, neat salt-and-pepper moustache |
| `paolo` | Pinoy Male Classmate | `SchoolBoy` | `SkinTone::Moreno` | Dark curly/wavy hair + round glasses |
| `bea` | Pinoy Female Classmate | `SchoolGirl` | `SkinTone::Warm` | Sleek dark high ponytail w/ yellow scrunchie + pearl studs |

### Modular Swappable Outfits (`ph::Outfit`)
Any character can wear any outfit (total character standing height stays consistent automatically when swapping between skirt/dress and trousers):
- `Outfit::SchoolBoy` — PH white polo uniform + navy collar trim + pocket w/ patch & ballpen + school ID lanyard + navy slacks & belt
- `Outfit::SchoolGirl` — PH white blouse + navy sailor collar & ribbon bow + red ID lanyard + pleated navy skirt
- `Outfit::CasualTee` — Crew-neck tee (customizable `accent` hex) + varsity chest stripes & pocket + maong jeans
- `Outfit::Hoodie` — College/commute hoodie (customizable `accent` hex) + cowl + cream drawstrings + kangaroo pocket
- `Outfit::PambahaySando` — Classic Pinoy ribbed sando tank top (scoop neck + clear armhole straps) + basketball shorts
- `Outfit::DasterApron` — Floral Pinoy house daster + tied cream kitchen apron w/ pocket
- `Outfit::PoloBarong` — Cream Pinoy polo barong w/ twin vertical pintuck embroidery panels + pearl buttons + slacks
- `Outfit::DriverTee` — Street/driver crew tee + classic white **"Good Morning" face towel** (red/blue stripes) slung around neck

### Mix Skin Tones (`ph::SkinTone`)
- `SkinTone::Fair` (`#fcf0e1`) · `SkinTone::Warm` (`#f4d8ba`) · `SkinTone::Moreno` (`#e6be94`) · `SkinTone::DeepTan` (`#d6a578`)

### Quick Usage Example
```cpp
// Default look:
auto marco = ph::actor(*w, ph::profile("marco"), {.at = {8.85, WALK_Y, 6.9}, .base = PI});

// Swap outfit, accent color, skin tone, or glasses in one line:
auto marcoCasual = ph::actor(*w, ph::profile("marco", ph::Outfit::Hoodie, "#345b52", std::nullopt, true),
                             {.at = {8.35, WALK_Y, 6.9}, .base = PI});

// Walk cycle helper:
auto claireWalk = ph::walker(*w, ph::profile("claire"), {7.6, WALK_Y, 7.0}, {10.5, WALK_Y, 7.0}, 1.2);
```

---

## 2. Reusable Pinoy 3D Sets, Vehicles & Props (ALL BUILT & STILL-VERIFIED!)

Every set & prop below was verified in `films/pinoy_sets_sheet.cpp` (`films/out/pinoy_sets_sheet/stills/sheet_stills.jpg`):

| Header | Functions / Assets | Highlights |
| :--- | :--- | :--- |
| **`assets_ph/pinoy_props.h`** | `yellowPad`, `umbrella`, `smartphone`, `backpack`, `openBackpack`, `fallenYellowPad`, `monoblocChair`, `schoolArmchair`, `electricFan` (w/ `oscillate` toggle), `coffeeMug`, **`tabo`**, **`timba`**, **`pinoyMealPlate`**, **`patisBottle`**, **`bathTowel`**, **`alarmClock`**, **`alarmPhone`**, **`hookBannerCard`**, **`gcBubbleCard`**, **`gcPhotoCard`** | Interactive PH props: ruled yellow pad + ballpen, unzipped backpack, open/folded payong, lit chat phone, wooden PH armchair, monobloc chair, live spinning Pinoy stand/wall fan, iconic sky-blue **`tabo`** + red **`timba`**, steaming kanin+ulam plate + amber **`PATIS`** bottle, red twin-bell **`alarmClock`**, bath towel, & glowing Messenger GC / top hook UI cards |
| **`assets_ph/pinoy_school.h`** | `schoolHallway(w)`, `schoolClassroom(w)`, `waitingShed(w, rainy)` | Sage/cream tiled PH corridor w/ courtyard trees & beams; classroom w/ `"FILIPINO 10"` chalkboard, PH flag, armchairs & spinning wall fan; `"WAITING SHED"` w/ rain `w.shelter` box & warm bulb |
| **`assets_ph/pinoy_rooms.h`** | `pinoySala(w)`, `pinoyBedroom(w)`, **`pinoyBedroomStyled(w, ...)`**, **`pinoyCR(w)`** | Warm PH sala w/ checkered dining table, monobloc chairs, `"GOD BLESS OUR HOME"` plaque, wall clock & spinning stand fan; cozy student bedroom + parameterized daytime color variants; authentic tiled **Pinoy CR/Bathroom** w/ chrome shower & gripo, frosted jalousie window, soap/shampoo shelf, towel rail & red `timba` |
| **`assets_ph/pinoy_vehicles.h`** | `jeepney(bodyCol, stripeCol, route)` | Real 3D Philippine Jeepney w/ silver stainless hood, racing stripes, `"CUBAO - QUIAPO"` route signboards, open passenger benches, roof rack, & 4 spinning wheels (`jeep->roll(dist, t)`) |
| **`assets_ph/pinoy_street.h`** | `pinoyStreet(w, night)` | Barangay road w/ yellow/black curb, `"ALING NENA'S SARI-SARI STORE"` (grill window, hanging sachets, cooler, tambay bench, monobloc chair), utility poles + sagging black wires, pastel PH houses & trees |

---

## 3. How to Add New Reusable Assets (Standard Workflow)

1. **Adding a New Character or Outfit (`assets_ph/pinoy_cast.h`):**
   - Add a new `hair<Name>()` (using `Hair` + `Lock` modeled after `cartoon-shorts/engine/src/kit/people_cast.cpp`), optional `extra<Name>()` (earrings, glasses, cap, moustache), and/or `outfit<Name>()` (using `weave`, `piece`, `penStroke`, `button`, `clothFold`).
   - Register it inside `ph::detail::buildCast()`.
   - Add a showcase shot to `films/pinoy_cast_sheet.cpp` and inspect with `SHORT stills films\pinoy_cast_sheet.cpp <shot>:0.2 --full`.
   - **Checklist:** Verify chin/collar clearance for hair, consistent standing height across skirt vs. pants, crisp readable face lighting, and clean 3/4 head turn (`yaw = ±0.45`).
2. **Adding New Reusable Pinoy 3D Sets, Vehicles, or Props:**
   - Create modular headers by domain as needed per episode:
     - `assets_ph/pinoy_props.h` — Yellow pad, ballpen, payong, phone, mug, school bag, coin purse, etc.
     - `assets_ph/pinoy_school.h` — PH classroom desks, blackboard, hallway, electric fan, waiting shed.
     - `assets_ph/pinoy_rooms.h` — Pinoy sala, dining table, bedroom, sari-sari store counter.
     - `assets_ph/pinoy_vehicles.h` — Jeepney, tricycle, commuter stops (with `w->tick` wheel/body motion!).
   - Build geometry using `rk::box`, `rk::bar`, `rk::wall`, `rk::mesh`, `rk::decal`, `rk::surf`, `rk::tex`, and `rk::bake()` (reference `cartoon-shorts/reference/api.md` and `cookbook.md`).
   - **Always verify each new set/prop with single-frame `SHORT stills --full` BEFORE animating a full episode.**
