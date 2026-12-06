#include "game/Game.h"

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
constexpr float TextScale = 4.0f;

enum class SceneState {
    Menu,
    Playing,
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
    input.moveUp = al_key_down(&keyboard, ALLEGRO_KEY_W);
    input.moveDown = al_key_down(&keyboard, ALLEGRO_KEY_S);
    input.moveLeft = al_key_down(&keyboard, ALLEGRO_KEY_A);
    input.moveRight = al_key_down(&keyboard, ALLEGRO_KEY_D);
    input.fire = (mouse.buttons & 1) != 0;
    input.mouse.x = static_cast<float>(mouse.x);
    input.mouse.y = static_cast<float>(mouse.y);
    return input;
}

void drawLabel(ALLEGRO_FONT* font, const char* text, float x, float y, ALLEGRO_COLOR color, int align) {
    ALLEGRO_TRANSFORM transform;
    al_identity_transform(&transform);
    al_scale_transform(&transform, TextScale, TextScale);
    al_use_transform(&transform);
    al_draw_text(font, color, x / TextScale, y / TextScale, align, text);
    al_identity_transform(&transform);
    al_use_transform(&transform);
}

void startRun(Player& player, std::vector<Bullet>& bullets, std::vector<Zombie>& zombies, WaveManager& waves,
              Score& score, SceneState& state) {
    player.reset();
    bullets.clear();
    score.reset();
    waves.reset();
    waves.start();
    zombies = spawnWave(waves.zombieCountForCurrentWave(), waves.speedForCurrentWave());
    state = SceneState::Playing;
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

            if (enter.pressed) {
                startRun(player, bullets, zombies, waves, score, state);
            }

            if (state == SceneState::Playing) {
                InputState input = readInput();
                player.update(FrameTime, input);
                if (player.shotFired()) {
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

                if (player.getHealth() <= 0) {
                    bullets.clear();
                    zombies.clear();
                    state = SceneState::GameOver;
                } else if (zombies.empty() && waves.waveActive() && !waves.allWavesComplete()) {
                    waves.onWaveCleared();
                    if (waves.allWavesComplete()) {
                        state = SceneState::Victory;
                    } else {
                        zombies = spawnWave(waves.zombieCountForCurrentWave(), waves.speedForCurrentWave());
                    }
                }
            }
            redraw = true;
        }

        if (redraw && al_is_event_queue_empty(queue)) {
            al_clear_to_color(al_map_rgb(24, 28, 32));
            ALLEGRO_COLOR text = al_map_rgb(230, 230, 220);
            float centerX = static_cast<float>(Config::ScreenWidth) * 0.5f;

            if (state == SceneState::Menu) {
                drawLabel(font, "Zombie Rush", centerX, 200.0f, text, ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, "WASD to move", centerX, 270.0f, text, ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, "Mouse aims, click shoots", centerX, 322.0f, text, ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, "Enter to start", centerX, 390.0f, text, ALLEGRO_ALIGN_CENTRE);
            } else if (state == SceneState::Playing) {
                al_draw_rectangle(1.0f, 1.0f, static_cast<float>(Config::ScreenWidth) - 1.0f,
                                  static_cast<float>(Config::ScreenHeight) - 1.0f, al_map_rgb(70, 78, 88), 2.0f);
                for (const Zombie& zombie : zombies) {
                    zombie.draw();
                }
                for (const Bullet& bullet : bullets) {
                    bullet.draw();
                }
                player.draw();

                char waveLine[64];
                char scoreLine[64];
                std::snprintf(waveLine, sizeof(waveLine), "Wave %d/%d", waves.currentWave(), Config::WaveCount);
                std::snprintf(scoreLine, sizeof(scoreLine), "Score %d", score.total());
                drawLabel(font, waveLine, 240.0f, 16.0f, text, ALLEGRO_ALIGN_LEFT);
                drawLabel(font, scoreLine, 240.0f, 56.0f, text, ALLEGRO_ALIGN_LEFT);
            } else if (state == SceneState::Victory) {
                char scoreLine[64];
                std::snprintf(scoreLine, sizeof(scoreLine), "Score %d", score.total());
                drawLabel(font, "Victory", centerX, 280.0f, text, ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, scoreLine, centerX, 340.0f, text, ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, "Enter to restart", centerX, 400.0f, text, ALLEGRO_ALIGN_CENTRE);
            } else {
                char scoreLine[64];
                std::snprintf(scoreLine, sizeof(scoreLine), "Score %d", score.total());
                drawLabel(font, "Game Over", centerX, 280.0f, text, ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, scoreLine, centerX, 340.0f, text, ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, "Enter to restart", centerX, 400.0f, text, ALLEGRO_ALIGN_CENTRE);
            }
            al_flip_display();
            redraw = false;
        }
    }
}
