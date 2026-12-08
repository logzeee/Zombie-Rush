#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <vector>
#include <allegro5/allegro_audio.h>
#include <allegro5/allegro_acodec.h>
#include "game/Presentation.h"
#include "zombies/Zombie.h"

// Small RAII owner for optional audio: a missing device/file never prevents playing.
class GameAudio {
public:
    GameAudio() {
        installed = al_install_audio();
        if (!installed || !al_init_acodec_addon() || !al_reserve_samples(16)) {
            std::fprintf(stderr, "Audio unavailable; continuing silently.\n");
            return;
        }
        ready = true;
        music = load("survival_loop.wav");
        gunshot = load("gunshot.wav");
        growls[0] = load("zombie_growl.wav");
        growls[1] = load("zombie_growl_2.wav");
        growls[2] = load("zombie_growl_3.wav");
        waveCue = load("wave_start.wav");
        hit = load("zombie_hit.wav");
        if (music && !al_play_sample(music, 0.32f, 0, 1, ALLEGRO_PLAYMODE_LOOP, nullptr))
            std::fprintf(stderr, "Could not start background music.\n");
    }

    ~GameAudio() {
        if (!installed) return;
        if (ready) al_stop_samples();
        for (ALLEGRO_SAMPLE* sample : {music, gunshot, hit, waveCue}) {
            if (sample) al_destroy_sample(sample);
        }
        for (ALLEGRO_SAMPLE* sample : growls) {
            if (sample) al_destroy_sample(sample);
        }
        al_uninstall_audio();
    }
    GameAudio(const GameAudio&) = delete;
    GameAudio& operator=(const GameAudio&) = delete;

    void toggleMute() {
        muted = !muted;
        if (ready) al_set_mixer_gain(al_get_default_mixer(), muted ? 0.0f : 1.0f);
    }
    bool isMuted() const { return muted; }

    void shoot() const { play(gunshot, 0.48f); }
    void startWave() const { play(waveCue, 0.45f); }
    void zombieHit() {
        // Several simultaneous bullet hits must not create a wall of sound.
        if (hitCooldown <= 0) {
            play(hit, 0.28f);
            hitCooldown = 0.12f;
        }
    }
    void resetAmbience() { growlTimer = 1.5f; hitCooldown = 0; nextGroan = 0; }

    void update(float dt, const std::vector<Zombie>& zombies, Vector2 player) {
        hitCooldown = std::max(0.0f, hitCooldown - dt);
        growlTimer -= dt;
        if (growlTimer > 0 || zombies.empty()) return;
        growlTimer = 3.5f;
        const Zombie* nearest = nullptr;
        float distance = 1.0e9f;
        for (const Zombie& zombie : zombies) {
            if (zombie.isDead()) continue;
            const Vector2 p = zombie.getPosition();
            const float dx = p.x - player.x;
            const float dy = p.y - player.y;
            const float d = dx * dx + dy * dy;
            if (d < distance) { distance = d; nearest = &zombie; }
        }
        if (nearest) {
            const float pan = std::clamp((nearest->getPosition().x - player.x) / 500.0f, -0.8f, 0.8f);
            const float gain = std::clamp(0.45f - std::sqrt(distance) / 1800.0f, 0.15f, 0.42f);
            play(growls[nextGroan], gain, pan);
            nextGroan = (nextGroan + 1) % growls.size();
        }
    }

private:
    bool installed = false;
    bool ready = false;
    bool muted = false;
    float growlTimer = 1.5f;
    float hitCooldown = 0;
    ALLEGRO_SAMPLE* music = nullptr;
    ALLEGRO_SAMPLE* gunshot = nullptr;
    std::array<ALLEGRO_SAMPLE*, 3> growls{};
    std::size_t nextGroan = 0;
    ALLEGRO_SAMPLE* waveCue = nullptr;
    ALLEGRO_SAMPLE* hit = nullptr;

    ALLEGRO_SAMPLE* load(const char* filename) {
        const std::string relative = std::string("audio/") + filename;
        ALLEGRO_SAMPLE* sample = al_load_sample(Presentation::assetPath(relative.c_str()).c_str());
        if (!sample) sample = al_load_sample(("assets/" + relative).c_str());
        if (!sample) std::fprintf(stderr, "Missing audio asset: %s\n", filename);
        return sample;
    }
    void play(ALLEGRO_SAMPLE* sample, float gain, float pan = 0) const {
        if (ready && !muted && sample) al_play_sample(sample, gain, pan, 1, ALLEGRO_PLAYMODE_ONCE, nullptr);
    }
};
