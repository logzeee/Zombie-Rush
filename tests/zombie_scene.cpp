#include <cmath>
#include <cstdio>
#include <vector>

#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_primitives.h>

#include "GameConfig.h"
#include "progression/Score.h"
#include "progression/WaveManager.h"
#include "progression/WaveTuning.h"
#include "zombies/Zombie.h"
#include "zombies/ZombieTuning.h"

namespace {

constexpr float FrameTime = 1.0f / static_cast<float>(Config::TargetFPS);
constexpr float DummySpeed = 240.0f;
constexpr float DummyRadius = 14.0f;
constexpr float TextScale = 3.0f;

enum class SceneState {
    Menu,
    Playing,
    Victory,
    GameOver,
};

struct Dummy {
    Vector2 position{static_cast<float>(Config::ScreenWidth) * 0.5f,
                     static_cast<float>(Config::ScreenHeight) * 0.5f};

    void move(float dt, bool up, bool down, bool left, bool right) {
        float x = 0.0f;
        float y = 0.0f;
        if (left) {
            x -= 1.0f;
        }
        if (right) {
            x += 1.0f;
        }
        if (up) {
            y -= 1.0f;
        }
        if (down) {
            y += 1.0f;
        }
        float length = std::sqrt(x * x + y * y);
        if (length > 0.0f) {
            x /= length;
            y /= length;
            position.x += x * DummySpeed * dt;
            position.y += y * DummySpeed * dt;
        }

        const float minX = DummyRadius;
        const float maxX = static_cast<float>(Config::ScreenWidth) - DummyRadius;
        const float minY = DummyRadius;
        const float maxY = static_cast<float>(Config::ScreenHeight) - DummyRadius;
        if (position.x < minX) {
            position.x = minX;
        } else if (position.x > maxX) {
            position.x = maxX;
        }
        if (position.y < minY) {
            position.y = minY;
        } else if (position.y > maxY) {
            position.y = maxY;
        }
    }

    void draw() const {
        al_draw_filled_circle(position.x, position.y, DummyRadius, al_map_rgb(240, 200, 60));
    }
};

struct KeyEdge {
    bool down = false;
    bool pressed = false;
};

void updateEdge(KeyEdge& key, bool down) {
    key.pressed = down && !key.down;
    key.down = down;
}

bool circlesOverlap(Vector2 a, float aRadius, Vector2 b, float bRadius) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float reach = aRadius + bRadius;
    return dx * dx + dy * dy < reach * reach;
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

void resetRun(std::vector<Zombie>& zombies, WaveManager& waves, Score& score, SceneState& state) {
    zombies.clear();
    waves.reset();
    score.reset();
    state = SceneState::Menu;
}

void startRun(std::vector<Zombie>& zombies, WaveManager& waves, Score& score, SceneState& state) {
    score.reset();
    waves.start();
    zombies = spawnWave(waves.zombieCountForCurrentWave(), waves.speedForCurrentWave(), waves.currentWave());
    state = SceneState::Playing;
}

}  // namespace

// Arrow keys move the dummy. Space damages an overlapping zombie.
// Enter starts or restarts. L shows game over.
extern "C" int main(int, char**) {
    if (!al_init()) {
        return 1;
    }
    if (!al_init_primitives_addon() || !al_init_font_addon() || !al_install_keyboard()) {
        return 1;
    }

    ALLEGRO_DISPLAY* display = al_create_display(Config::ScreenWidth, Config::ScreenHeight);
    if (display == nullptr) {
        return 1;
    }
    al_set_window_title(display, "Zombie Rush - Zombie Test");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / Config::TargetFPS);
    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    ALLEGRO_FONT* font = al_create_builtin_font();
    if (timer == nullptr || queue == nullptr || font == nullptr) {
        al_destroy_font(font);
        al_destroy_event_queue(queue);
        al_destroy_timer(timer);
        al_destroy_display(display);
        return 1;
    }

    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_timer_event_source(timer));
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_start_timer(timer);

    Dummy dummy;
    std::vector<Zombie> zombies;
    WaveManager waves;
    Score score;
    SceneState state = SceneState::Menu;
    KeyEdge space;
    KeyEdge enter;
    KeyEdge lose;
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
            updateEdge(space, al_key_down(&keyboard, ALLEGRO_KEY_SPACE));
            updateEdge(enter, al_key_down(&keyboard, ALLEGRO_KEY_ENTER));
            updateEdge(lose, al_key_down(&keyboard, ALLEGRO_KEY_L));

            if (enter.pressed && state == SceneState::Menu) {
                startRun(zombies, waves, score, state);
            } else if (enter.pressed && (state == SceneState::Victory || state == SceneState::GameOver)) {
                resetRun(zombies, waves, score, state);
            }

            if (state == SceneState::Playing) {
                dummy.move(FrameTime, al_key_down(&keyboard, ALLEGRO_KEY_UP),
                           al_key_down(&keyboard, ALLEGRO_KEY_DOWN), al_key_down(&keyboard, ALLEGRO_KEY_LEFT),
                           al_key_down(&keyboard, ALLEGRO_KEY_RIGHT));

                for (Zombie& zombie : zombies) {
                    zombie.update(FrameTime, dummy.position);
                }
                if (space.pressed) {
                    for (Zombie& zombie : zombies) {
                        if (circlesOverlap(dummy.position, DummyRadius, zombie.getPosition(), zombie.getRadius())) {
                            zombie.takeDamage(ZombieTuning::HitDamage);
                        }
                    }
                }
                for (size_t i = 0; i < zombies.size();) {
                    if (zombies[i].isDead()) {
                        score.add(WaveTuning::PointsPerKill);
                        zombies.erase(zombies.begin() + static_cast<std::ptrdiff_t>(i));
                    } else {
                        ++i;
                    }
                }
                if (zombies.empty() && waves.waveActive() && !waves.allWavesComplete()) {
                    waves.onWaveCleared();
                    if (waves.allWavesComplete()) {
                        state = SceneState::Victory;
                    } else {
                        zombies = spawnWave(waves.zombieCountForCurrentWave(), waves.speedForCurrentWave(), waves.currentWave());
                    }
                }
                if (lose.pressed) {
                    state = SceneState::GameOver;
                    zombies.clear();
                }
            }
            redraw = true;
        }

        if (redraw && al_is_event_queue_empty(queue)) {
            al_clear_to_color(al_map_rgb(24, 28, 32));
            ALLEGRO_COLOR text = al_map_rgb(230, 230, 220);
            if (state == SceneState::Menu) {
                drawLabel(font, "Zombie Rush", static_cast<float>(Config::ScreenWidth) * 0.5f, 280.0f, text,
                          ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, "Enter to start", static_cast<float>(Config::ScreenWidth) * 0.5f, 340.0f, text,
                          ALLEGRO_ALIGN_CENTRE);
            } else if (state == SceneState::Playing) {
                al_draw_rectangle(1.0f, 1.0f, static_cast<float>(Config::ScreenWidth) - 1.0f,
                                  static_cast<float>(Config::ScreenHeight) - 1.0f, al_map_rgb(70, 78, 88), 2.0f);
                for (const Zombie& zombie : zombies) {
                    zombie.draw();
                }
                dummy.draw();
                char waveLine[64];
                char scoreLine[64];
                std::snprintf(waveLine, sizeof(waveLine), "Wave %d/%d", waves.currentWave(), Config::WaveCount);
                std::snprintf(scoreLine, sizeof(scoreLine), "Score %d", score.total());
                drawLabel(font, waveLine, 16.0f, 16.0f, text, ALLEGRO_ALIGN_LEFT);
                drawLabel(font, scoreLine, 16.0f, 48.0f, text, ALLEGRO_ALIGN_LEFT);
            } else if (state == SceneState::Victory) {
                char scoreLine[64];
                std::snprintf(scoreLine, sizeof(scoreLine), "Score %d", score.total());
                drawLabel(font, "Victory", static_cast<float>(Config::ScreenWidth) * 0.5f, 280.0f, text,
                          ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, scoreLine, static_cast<float>(Config::ScreenWidth) * 0.5f, 340.0f, text,
                          ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, "Enter to return", static_cast<float>(Config::ScreenWidth) * 0.5f, 400.0f, text,
                          ALLEGRO_ALIGN_CENTRE);
            } else {
                char scoreLine[64];
                std::snprintf(scoreLine, sizeof(scoreLine), "Score %d", score.total());
                drawLabel(font, "Game Over", static_cast<float>(Config::ScreenWidth) * 0.5f, 280.0f, text,
                          ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, scoreLine, static_cast<float>(Config::ScreenWidth) * 0.5f, 340.0f, text,
                          ALLEGRO_ALIGN_CENTRE);
                drawLabel(font, "Enter to return", static_cast<float>(Config::ScreenWidth) * 0.5f, 400.0f, text,
                          ALLEGRO_ALIGN_CENTRE);
            }
            al_flip_display();
            redraw = false;
        }
    }

    al_destroy_font(font);
    al_destroy_event_queue(queue);
    al_destroy_timer(timer);
    al_destroy_display(display);
    return 0;
}
