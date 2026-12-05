# Setup and Collaboration Workflow

## One-time setup

1. Choose the team's supported operating system(s) and compiler(s).
2. Install a C++17 compiler, CMake, and Allegro 5 using the appropriate official installation method.
3. Add a minimal `CMakeLists.txt` and `main.cpp` that opens an Allegro window.
4. Ensure both teammates can build the **same commit** before adding gameplay.
5. Commit a `.gitignore` for build directories and editor-specific local files.
6. Keep project assets inside `assets/` and use paths consistently.

**Note:** Allegro installation and CMake linking depend on Windows vs. macOS/Linux. Decide that first; don't copy another operating system's setup commands blindly.

## Feature branches

```bash
git switch main
git pull
git switch -c feature/player-combat    # Developer A
# or: feature/zombie-waves              # Developer B
```

For future work, use a fresh branch from updated `main`. Submit a pull request after your feature builds and passes its test scene.

## Before opening a pull request

- [ ] Changes compile locally.
- [ ] Run a short manual test for the feature.
- [ ] No unrelated edits to the other teammate's module.
- [ ] Mention any changes to public headers or constants.
- [ ] Include a short description and how to test.

## Integration policy

- Both review changes to `include/`, `src/game/`, and `CMakeLists.txt`.
- Never silently rename public methods another module depends on.
- Merge working features frequently, ideally after each small milestone.
- Keep a playable `main` branch; test after merging.
- For shared `src/game/` changes, arrange a short paired integration session instead of both editing it at once.

## First working session agenda

1. Confirm scope: one arena, one gun, one zombie type, five waves.
2. Set up Allegro and verify a working window on both machines.
3. Agree on methods from `ARCHITECTURE.md` and freeze them for milestone 1.
4. Create branches and build independent test scenes.
5. Decide how to capture significant AI prompts in `AI_USAGE_LOG.md`.

## Helpful references

- Allegro official site: https://liballeg.org/
- CMake documentation: https://cmake.org/documentation/
- Git documentation: https://git-scm.com/doc
