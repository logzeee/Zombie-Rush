"""Generate the original gunshot and wave cue using the Python standard library.
Run from any directory: python3 tools/generate_audio.py
Imported CC0 music and zombie recordings are not overwritten by this script.
"""
from pathlib import Path
import math
import random
import struct
import wave

RATE = 22050
OUT = Path(__file__).resolve().parents[1] / 'assets' / 'audio'
OUT.mkdir(parents=True, exist_ok=True)


def write(name, samples, peak=0.85):
    maximum = max(abs(s) for s in samples) or 1.0
    gain = peak / maximum
    with wave.open(str(OUT / name), 'wb') as wav:
        wav.setparams((1, 2, RATE, 0, 'NONE', 'not compressed'))
        wav.writeframes(b''.join(struct.pack('<h', round(max(-1.0, min(1.0, s * gain)) * 32767)) for s in samples))


def shot():
    rng = random.Random(71)
    samples = []
    for i in range(round(RATE * 0.18)):
        t = i / RATE
        attack = min(1, t / 0.001)
        snap = rng.uniform(-1, 1) * math.exp(-t * 48)
        body = math.sin(2 * math.pi * (120 * t + 2.5 * (1 - math.exp(-t * 45)))) * math.exp(-t * 32)
        samples.append(attack * (0.65 * snap + 0.50 * body))
    write('gunshot.wav', samples)


def wave_start():
    samples = []
    for i in range(round(RATE * 1.25)):
        t = i / RATE
        thud = 0.4 * math.sin(2 * math.pi * 52 * t) * math.exp(-t * 9)
        bell = 0.0
        for delay, frequency in [(0.0, 220.0), (0.24, 164.814)]:
            u = t - delay
            if u >= 0:
                envelope = min(1, u / 0.006) * math.exp(-u * 4.5)
                bell += envelope * (0.45 * math.sin(2 * math.pi * frequency * u)
                    + 0.12 * math.sin(2 * math.pi * frequency * 2.76 * u))
        fade = min(1, (1.25 - t) / 0.06)
        samples.append((thud + bell) * max(0, fade))
    write('wave_start.wav', samples, 0.70)


if __name__ == '__main__':
    shot()
    wave_start()
    print('Generated original gunshot and wave cue in', OUT)
    print('Music and zombie recordings are imported assets; see assets/audio/README.md.')
