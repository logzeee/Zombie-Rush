# Zombie Rush audio sources and controls

Press **M** to mute/unmute. Background music stays quiet and loops through the menu,
gameplay, wave announcements and end screens. The gunshot is unchanged.

## Imported CC0 assets

### Music

- Title: **Ambient Horror Track 01**
- Creator: **Cleyton Kauffman**
- Source: https://opengameart.org/content/ambient-horror-track-01
- Original download: https://opengameart.org/sites/default/files/ambient_horror_track_01_0.zip
- Creator link: https://soundcloud.com/cleytonkauffman
- License: Creative Commons Zero (CC0), as stated by the source page and bundled readme.
- In-game file: `survival_loop.wav` (original `ambient_horror_track01.wav`, converted
  to mono 22050 Hz, 16-bit PCM WAV). The source is described as a seamless loop.

### Zombie vocal recordings

- Title: **Zombies Sound Pack**
- Creator: **artisticdude** (created for Summoning Wars)
- Source: https://opengameart.org/content/zombies-sound-pack
- Original download: https://opengameart.org/sites/default/files/zombies.zip
- License: CC0, as stated by the source page.
- Files used: zombie-16.wav -> zombie_growl.wav; zombie-17.wav -> zombie_growl_2.wav;
  zombie-21.wav -> zombie_growl_3.wav; zombie-11.wav -> zombie_hit.wav.
- Processing: converted to mono 22050 Hz, 16-bit PCM WAV; 5 ms leading and 15 ms
  trailing fades. Three different groans cycle during gameplay; proximity determines
  volume and left/right pan. Hit vocals are limited to one trigger per 0.12 seconds.

CC0 information: https://creativecommons.org/publicdomain/zero/1.0/
These are third-party zombie recordings, not samples taken from Minecraft.

## Original synthesized effects

- `gunshot.wav`: unchanged original arcade gunshot.
- `wave_start.wav`: original low bell/thud cue, 1.25 seconds, played once when each
  wave announcement begins (including wave 1); not on the victory screen.
- Generator: `tools/generate_audio.py` (Python standard library). It regenerates
  only these two effects and leaves imported assets untouched.

## Implementation

`src/game/Audio.h` owns Allegro samples and cleanup. `Game.cpp` triggers effects
from actual shots, bullet impacts and wave transitions. Music uses one looping
sample; zombie groans occur at most once every 3.5 active gameplay seconds.
Missing files are skipped with a console notice. An unavailable audio device
leaves the game playable without sound.
