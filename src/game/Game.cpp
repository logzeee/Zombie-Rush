#include "game/Game.h"
#include "game/Audio.h"
#include "game/Presentation.h"
#include "game/PlaytestRules.h"

#include <algorithm>
#include <cstdio>
#include <vector>

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

#include "Collision.h"
#include "GameConfig.h"
#include "player/Bullet.h"
#include "player/CombatTuning.h"
#include "player/Player.h"
#include "progression/Score.h"
#include "progression/WaveManager.h"
#include "progression/WaveTuning.h"
#include "zombies/Zombie.h"
#include "zombies/ZombieTuning.h"

namespace {

constexpr float FrameTime = 1.0f / static_cast<float>(Config::TargetFPS);

enum class SceneState {
    Menu,
    Playing,
    WaveIntro,
    Victory,
    GameOver,
};

struct KeyEdge {
    bool down = false;
    bool pressed = false;
};

void updateEdge(KeyEdge& key, bool down) {
    key.pressed = down && !key.down;
    key.down = down;
}

InputState readInput() {
    ALLEGRO_KEYBOARD_STATE keyboard;
    ALLEGRO_MOUSE_STATE mouse;
    al_get_keyboard_state(&keyboard);
    al_get_mouse_state(&mouse);

    InputState input;
    input.moveUp = al_key_down(&keyboard, ALLEGRO_KEY_W) ||
                    al_key_down(&keyboard, ALLEGRO_KEY_UP);
    input.moveDown = al_key_down(&keyboard, ALLEGRO_KEY_S) ||
                    al_key_down(&keyboard, ALLEGRO_KEY_DOWN);
    input.moveLeft = al_key_down(&keyboard, ALLEGRO_KEY_A) ||
                    al_key_down(&keyboard, ALLEGRO_KEY_LEFT);
    input.moveRight = al_key_down(&keyboard, ALLEGRO_KEY_D) ||
                    al_key_down(&keyboard, ALLEGRO_KEY_RIGHT);
    input.fire = (mouse.buttons & 1) != 0;
    input.mouse.x = static_cast<float>(mouse.x);
    input.mouse.y = static_cast<float>(mouse.y);
    return input;
}

void startRun(Player& player, std::vector<Bullet>& bullets, std::vector<Zombie>& zombies, WaveManager& waves,
              Score& score, SceneState& state) {
    player.reset();
    bullets.clear();
    score.reset();
    waves.reset();
    waves.start();
    zombies.clear();
    state = SceneState::WaveIntro;
}

}  // namespace

void Game::run(ALLEGRO_EVENT_QUEUE* queue, ALLEGRO_FONT* font) {
    Player player;
    std::vector<Bullet> bullets;
    std::vector<Zombie> zombies;
    WaveManager waves;
    Score score;
    SceneState state = SceneState::Menu;
    KeyEdge enter;
    KeyEdge mute;
    GameAudio audio;
    Presentation::Assets assets;
    Playtest::Medkit medkit;
    Playtest::MedkitSchedule drops;
    Playtest::WavePause pause;
    float menuTime = 0.0f;
    bool running = true;
    bool redraw = false;

    while (running) {
        ALLEGRO_EVENT event;
        al_wait_for_event(queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        } else if (event.type == ALLEGRO_EVENT_TIMER) {
            ALLEGRO_KEYBOARD_STATE keyboard;
            al_get_keyboard_state(&keyboard);
            updateEdge(enter, al_key_down(&keyboard, ALLEGRO_KEY_ENTER));
            updateEdge(mute, al_key_down(&keyboard, ALLEGRO_KEY_M));
            if (mute.pressed) audio.toggleMute();

            if (state == SceneState::Menu) menuTime += FrameTime;
            if (enter.pressed && (state == SceneState::Menu || state == SceneState::Victory ||
                                  state == SceneState::GameOver)) {
                startRun(player, bullets, zombies, waves, score, state);
                audio.resetAmbience();
                audio.startWave();
                medkit = {};
                drops = {};
                pause.reset();
            }

            if (state == SceneState::WaveIntro) {
                // Only the banner clock advances. No player, heat, bullet or pickup updates.
                if (pause.update(FrameTime)) {
                    zombies = spawnWave(waves.zombieCountForCurrentWave(), waves.speedForCurrentWave(),
                                        waves.currentWave());
                    state = SceneState::Playing;
                }
            } else if (state == SceneState::Playing) {
                audio.update(FrameTime, zombies, player.getPosition());
                InputState input = readInput();
                player.update(FrameTime, input);
                if (player.shotFired()) {
                    audio.shoot();
                    Vector2 aim = player.getAimDirection();
                    Vector2 origin = player.getPosition();
                    origin.x += aim.x * (player.getRadius() + Combat::BulletRadius);
                    origin.y += aim.y * (player.getRadius() + Combat::BulletRadius);
                    bullets.emplace_back(origin, aim);
                }

                for (Bullet& bullet : bullets) {
                    bullet.update(FrameTime);
                }
                for (Zombie& zombie : zombies) {
                    zombie.update(FrameTime, player.getPosition());
                }

                for (Bullet& bullet : bullets) {
                    if (!bullet.isActive()) {
                        continue;
                    }
                    for (Zombie& zombie : zombies) {
                        if (zombie.isDead()) {
                            continue;
                        }
                        if (circlesOverlap(bullet.getPosition(), bullet.getRadius(), zombie.getPosition(),
                                           zombie.getRadius())) {
                            zombie.takeDamage(bullet.getDamage());
                            audio.zombieHit();
                            bullet.deactivate();
                            break;
                        }
                    }
                }

                bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
                                             [](const Bullet& bullet) { return !bullet.isActive(); }),
                              bullets.end());

                for (size_t i = 0; i < zombies.size();) {
                    if (zombies[i].isDead()) {
                        score.add(WaveTuning::PointsPerKill);
                        drops.onKill(waves.currentWave(), waves.zombieCountForCurrentWave(),
                                     zombies[i].getPosition(), medkit);
                        zombies.erase(zombies.begin() + static_cast<std::ptrdiff_t>(i));
                    } else {
                        ++i;
                    }
                }

                for (const Zombie& zombie : zombies) {
                    if (circlesOverlap(player.getPosition(), player.getRadius(), zombie.getPosition(),
                                       zombie.getRadius())) {
                        player.takeDamage(ZombieTuning::HitDamage);
                    }
                }

                // A kit never revives a dead player or gets consumed at full health.
                medkit.tryCollect(player);

                if (player.getHealth() <= 0) {
                    bullets.clear();
                    zombies.clear();
                    state = SceneState::GameOver;
                } else if (zombies.empty() && waves.waveActive() && !waves.allWavesComplete()) {
                    waves.onWaveCleared();
                    if (waves.allWavesComplete()) {
                        state = SceneState::Victory;
                    } else {
                        bullets.clear();
                        drops = {};
                        pause.reset();
                        audio.startWave();
                        state = SceneState::WaveIntro;
                    }
                }
            }
            redraw = true;
        }

        if (redraw && al_is_event_queue_empty(queue)) {
            const ALLEGRO_COLOR text = al_map_rgb(231, 236, 219);
            ALLEGRO_FONT* arcade = assets.arcade ? assets.arcade : font;
            if (state == SceneState::Menu) {
                Presentation::menu(assets, font, menuTime);
            } else {
                Presentation::pavement();
                medkit.draw();
                for (const Zombie& zombie : zombies) zombie.draw();
                for (const Bullet& bullet : bullets) bullet.draw();
                // A HUD backdrop keeps pavement details out of the small labels.
                al_draw_filled_rounded_rectangle(8, 7, 224, 86, 6, 6,
                                                 Presentation::tint(0.06f, 0.08f, 0.08f, 0.88f));
                player.draw();
                Presentation::label(font, "HEALTH", 16, 13, 13, text);
                Presentation::label(font, player.isOverheated() ? "OVERHEATED" : "HEAT", 16, 50, 12,
                    player.isOverheated() ? al_map_rgb(255, 126, 94) : text);
                char waveLine[64];
                char scoreLine[64];
                std::snprintf(waveLine, sizeof(waveLine), "WAVE %d / %d", waves.currentWave(), Config::WaveCount);
                std::snprintf(scoreLine, sizeof(scoreLine), "SCORE %d", score.total());
                Presentation::label(arcade, waveLine, 500, 17, 24, text, ALLEGRO_ALIGN_CENTRE);
                Presentation::label(arcade, scoreLine, 980, 17, 24, text, ALLEGRO_ALIGN_RIGHT);

                if (state == SceneState::WaveIntro) {
                    const float alpha = pause.opacity();
                    al_draw_filled_rectangle(0, 0, Config::ScreenWidth, Config::ScreenHeight,
                        Presentation::tint(0, 0, 0, 0.50f * alpha));
                    char banner[32];
                    std::snprintf(banner, sizeof(banner), "WAVE %d", waves.currentWave());
                    Presentation::headline(arcade, banner, 500, 275, 100, alpha);
                    const char* hint = waves.currentWave() == 3 ? "WALKERS INCOMING" :
                                       (waves.currentWave() == 4 ? "BRUTES INCOMING" : "GET READY");
                    Presentation::label(arcade, hint, 500, 392, 22,
                        Presentation::tint(0.90f, 0.94f, 0.83f, alpha), ALLEGRO_ALIGN_CENTRE);
                } else if (state == SceneState::Victory || state == SceneState::GameOver) {
                    al_draw_filled_rectangle(0, 0, Config::ScreenWidth, Config::ScreenHeight,
                        Presentation::tint(0, 0, 0, 0.65f));
                    Presentation::headline(arcade, state == SceneState::Victory ? "VICTORY" : "GAME OVER",
                                           500, 240, 82);
                    Presentation::label(arcade, scoreLine, 500, 345, 28, text, ALLEGRO_ALIGN_CENTRE);
                    Presentation::label(arcade, "ENTER TO RESTART", 500, 414, 24, text, ALLEGRO_ALIGN_CENTRE);
                }
            }
            al_draw_filled_rounded_rectangle(820, 675, 995, 697, 3, 3,
                Presentation::tint(0.03f, 0.05f, 0.04f, 0.8f));
            Presentation::label(font, audio.isMuted() ? "M: UNMUTE" : "M: MUTE AUDIO",
                                986, 680, 12, text, ALLEGRO_ALIGN_RIGHT);
            al_flip_display();
            redraw = false;
        }
    }
}
