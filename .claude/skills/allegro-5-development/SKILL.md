---
name: allegro-5-development
description: Apply Allegro 5 practices for the Zombie Rush window, input, timer, drawing, sprites, fonts, and UI. Use when changing the game loop, events, rendering, or Allegro resources.
---

# Allegro 5 Development

The game loop owns Allegro. Code in `src/player/`, `src/zombies/`, and `src/progression/` receives state and `dt`. It does not install devices or call `al_get_next_event`.

## Loop

- Call `al_init()` first. Install the keyboard and mouse when input is added. Init primitives, image, font, or ttf only when that feature is drawn, and add the same module to `CMakeLists.txt`.
- Timer interval is `1.0 / Config::TargetFPS`. Game logic runs on `ALLEGRO_EVENT_TIMER`. Pass `dt` in seconds (`1.0f / Config::TargetFPS` for this fixed step).
- Move with `position += velocity * dt`. Do not step by a raw pixel count that ignores `dt`.
- Read `al_get_keyboard_state` and `al_get_mouse_state` in the loop and pass the result into `update`. Close on `ALLEGRO_EVENT_DISPLAY_CLOSE`.

## Resources

- Check every `al_create_*` and addon init. Destroy displays, timers, queues, bitmaps, and fonts on every exit, including failure paths, in reverse order of creation. Follow `src/main.cpp`.
- Draw circles and rectangles with primitives until a sprite is needed. Load an `ALLEGRO_BITMAP` once, draw it with `al_draw_bitmap` or `al_draw_scaled_bitmap`, and destroy it at shutdown.
- Animation is a frame index advanced by time. Health, score, wave, menu, victory, and game over are `al_draw_text` calls.
- Keep each object's drawing in one function. No scene graph.

## CMake

Link only the Allegro modules the code initializes. pkg-config names: `allegro-5`, `allegro_primitives-5`, `allegro_image-5`, `allegro_font-5`, `allegro_ttf-5`.
