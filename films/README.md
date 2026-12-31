# Films Workspace (`Stickman Stories PH`)

All of our C++ episode scenes live here — **never inside `cartoon-shorts/`**!

## Naming Convention
- `films/<episode>.cpp` — Main scene file (`RK_SCENE(<episode>) { ... }`). Include `../assets_ph/pinoy_cast.h` (and any `../assets_ph/pinoy_*.h` set/prop headers) to use our reusable Custom Pinoy Cast & 3D assets!
- `films/<episode>_props.cpp` — Optional episode-only 3D props (`box`, `bar`, `wall`, `mesh`, `decal`, `bake`) automatically compiled with `<episode>.cpp`!
- `films/<episode>_timing.txt` — Shot lengths, ordering, and slow-mo speeds (`name seconds speed`), editable without recompiling.
- `films/out/<episode>/` — Auto-generated stills, contact sheets, cached per-shot `.mp4` files (`shots/`), half-res previews, and final `1080×1920` masters (git-ignored).
- Existing reference scenes: `films/pa_cool_test.cpp` (8.1s engine benchmark) and `films/pinoy_cast_sheet.cpp` (Pinoy cast & modular outfit visual sheet).

## Quick Commands (From Workspace Root)
```powershell
# Start a new film from a cartoon-shorts template (walker or driver)
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" new walker my_film --to "films"

# Inspect stills & contact sheet before rendering video
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" stills "films\my_film.cpp" shot1:0,shot1:1.2
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" sheet "films\my_film.cpp"

# Render half-res preview or full 1080x1920 30fps master
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" preview "films\my_film.cpp"
.\.venv\Scripts\python.exe "cartoon-shorts\scripts\short.py" film "films\my_film.cpp"
```
