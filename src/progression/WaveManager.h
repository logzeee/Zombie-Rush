#pragma once

class WaveManager {
public:
    int currentWave() const;
    bool allWavesComplete() const;
    bool waveActive() const;
    int zombieCountForCurrentWave() const;
    float speedForCurrentWave() const;

    void start();
    void onWaveCleared();
    void reset();

private:
    int wave = 0;
    bool active = false;
    bool complete = false;
};
