#include <cmath>
#include <cstdio>
#include <cstdlib>
#include "game/PlaytestRules.h"
#include "progression/WaveTuning.h"
#include "zombies/Zombie.h"

namespace {
    void require(bool condition, const char* message) {
        if (!condition) { std::fprintf(stderr, "FAIL: %s\n", message); std::exit(1); }
    }
}

extern "C" int main(int, char**) {
    constexpr float dt = 1.0f / 60.0f;
    Player player;
    InputState fire;
    fire.fire = true;
    fire.mouse = {900, 350};
    int shots = 0;
    for (int frame = 0; frame < 300 && !player.isOverheated(); ++frame) {
        player.update(dt, fire);
        if (player.shotFired()) ++shots;
    }
    require(shots == 8 && player.isOverheated(), "eight continuous shots overheat");
    fire.moveRight = true;
    const float x = player.getPosition().x;
    player.update(dt, fire);
    require(!player.shotFired(), "overheated gun blocks shooting");
    require(player.getPosition().x > x, "movement works while overheated");
    InputState idle;
    for (int frame = 0; frame < 125; ++frame) player.update(dt, idle);
    require(!player.isOverheated() && player.getHeatFraction() == 0, "gun fully cools in two seconds");
    player.update(dt, fire);
    require(player.shotFired(), "gun can fire after cooling");
    player.reset();
    require(player.getHeatFraction() == 0 && !player.isOverheated(), "restart clears heat");
    player.update(dt, fire);
    for (int frame = 0; frame < 20; ++frame) player.update(dt, idle);
    require(std::fabs(player.getHeatFraction() - 0.125f) < 0.001f, "cooling delay preserves heat briefly");
    for (int frame = 0; frame < 60; ++frame) player.update(dt, idle);
    require(player.getHeatFraction() == 0, "short bursts cool when released");

    Playtest::Medkit kit{player.getPosition(), true};
    require(!kit.tryCollect(player) && kit.active, "full-health player leaves medkit");
    player.takeDamage(10);
    require(kit.tryCollect(player) && !kit.active && player.getHealth() == 100, "kit heals and caps at 100");
    require(!kit.tryCollect(player), "kit cannot heal twice");
    player.reset(); player.takeDamage(40);
    kit = {player.getPosition(), true};
    require(kit.tryCollect(player) && player.getHealth() == 80, "kit restores exactly 20");
    kit = {{0, 0}, true};
    require(!kit.tryCollect(player), "distant kit is not collected");
    player.reset(); player.takeDamage(100);
    kit = {player.getPosition(), true};
    require(!kit.tryCollect(player) && player.getHealth() == 0, "medkit never revives dead player");

    kit = {};
    for (int wave = 1; wave <= 5; ++wave) {
        Playtest::MedkitSchedule drops;
        for (int i = 0; i < WaveTuning::Counts[wave]; ++i) {
            drops.onKill(wave, WaveTuning::Counts[wave], {100,100}, kit);
            if (wave == 3 && i < 3) require(!kit.active, "wave 3 kit waits for fourth kill");
        }
        require(kit.active == (wave >= 3), "kits start at wave 3 and carry forward");
    }
    Playtest::MedkitSchedule fifthWave;
    kit = {{100,100}, true};
    for (int i=0; i<15; ++i) fifthWave.onKill(5,15,{300,300},kit);
    require(kit.position.x == 100, "existing kit prevents stacking or replacement");
    kit = {};
    fifthWave.onKill(5,15,{300,300},kit);
    require(!kit.active, "blocked opportunity cannot generate a later extra kit");
    Playtest::MedkitSchedule newFifthWave;
    for (int i=0; i<7; ++i) newFifthWave.onKill(5,15,{300,300},kit);
    require(!kit.active, "wave 5 kit waits for eighth kill");
    newFifthWave.onKill(5,15,{300,300},kit);
    require(kit.active, "wave 5 eighth kill drops kit");

    player.reset(); player.update(dt, fire);
    const float heat = player.getHeatFraction();
    const Vector2 position = player.getPosition();
    Playtest::WavePause pause;
    require(pause.opacity() == 1, "wave banner starts fully visible");
    require(!pause.update(1.5f), "wave announcement remains paused during fade");
    require(pause.opacity() > 0 && pause.opacity() < 1, "wave text fades");
    require(player.getHeatFraction() == heat && player.getPosition().x == position.x,
            "banner clock does not update player or cooling");
    require(pause.update(0.5f), "wave resumes at two seconds");
    require(pause.opacity() == 0, "wave banner fully fades");
    pause.reset(); require(pause.remaining == Playtest::WavePauseSeconds, "next wave resets banner");
    for (int wave=1; wave<=5; ++wave) {
        auto zombies = spawnWave(WaveTuning::Counts[wave], WaveTuning::Speeds[wave], wave);
        int counts[4] = {};
        for (auto zombie : zombies) {
            int hits = 0;
            while (!zombie.isDead() && hits < 4) { zombie.takeDamage(Combat::BulletDamage); ++hits; }
            require(hits >= 1 && hits <= 3, "zombies retain one/two/three-hit health");
            ++counts[hits];
        }
        require(counts[3] == (wave==5?3:(wave==4?1:0)), "brute counts preserved");
        require(counts[2] == (wave==5?4:(wave==4?3:(wave==3?2:0))), "walker counts preserved");
    }
    std::puts("PASS: overheating, recovery, medkits, drop limits, wave timer and zombie health.");
    return 0;
}
