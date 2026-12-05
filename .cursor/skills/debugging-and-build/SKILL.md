---
name: debugging-and-build
description: Diagnose Zombie Rush compiler errors, link errors, crashes, and gameplay bugs, then verify the build. Use when a compile fails, the game crashes, behavior is wrong, or the user asks to debug or confirm it builds.
---

# Debugging and Build Verification

Fix the cause. Do not hide a bug behind a special case. Do not edit unrelated files.

## Compiler and link errors

1. Read the first error. Later errors are often fallout.
2. Confirm the file is listed in `CMakeLists.txt` and the Allegro module it uses is linked.
3. Confirm includes use `include/` (`GameConfig.h`, `Vector2.h`) and headers have `#pragma once`.
4. Reconfigure when flags or linked libraries change:

```bash
cmake -S . -B build
cmake --build build
```

A missing `pkg-config` or `allegro-5` is an environment problem. Say so. Do not replace CMake with another build system.

## Crashes and gameplay bugs

- Null Allegro pointers: check the create call and the destroy order.
- Do not draw a bitmap or use a display after it was destroyed.
- Do not erase from a `std::vector` while a range-for loop is using it. Erase after the pass, or iterate by index.
- Double score or double damage: deactivate the bullet, and award points once per death.
- `dt` is in seconds. A huge jump means objects are moving outside the timer tick.

## What "tested" means

Run the build and report its result. Never say the code compiles, runs, or was play-tested unless that command or play session actually ran in this session. If it was not run, say it was not run.
