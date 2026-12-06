#include "progression/WaveManager.h"

#include "GameConfig.h"
#include "progression/WaveTuning.h"

int WaveManager::currentWave() const {
    return wave;
}

bool WaveManager::allWavesComplete() const {
    return complete;
}

bool WaveManager::waveActive() const {
    return active;
}

int WaveManager::zombieCountForCurrentWave() const {
    if (wave < 1 || wave > Config::WaveCount) {
        return 0;
    }
    return WaveTuning::Counts[wave];
}

float WaveManager::speedForCurrentWave() const {
    if (wave < 1 || wave > Config::WaveCount) {
        return 0.0f;
    }
    return WaveTuning::Speeds[wave];
}

void WaveManager::start() {
    wave = 1;
    active = true;
    complete = false;
}

void WaveManager::onWaveCleared() {
    if (!active || complete) {
        return;
    }
    if (wave >= Config::WaveCount) {
        complete = true;
        active = false;
        return;
    }
    wave += 1;
}

void WaveManager::reset() {
    wave = 0;
    active = false;
    complete = false;
}
