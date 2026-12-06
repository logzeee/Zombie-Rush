#include <algorithm>
#include <vector>

#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>

#include "GameConfig.h"
#include "player/Bullet.h"
#include "player/CombatTuning.h"
#include "player/Player.h"

namespace {

constexpr float FrameTime = 1.0f / static_cast<float>(Config::TargetFPS);
constexpr int TestDamage = 10;
constexpr float DummyRadius = 22.0f;

struct DummyTarget {
    Vector2 position{750.0f, 350.0f};
    float flashRemaining = 0.0f;

    void update(float dt) {
        if (flashRemaining > 0.0f) {
            flashRemaining -= dt;
        }
    }

    void onHit() {
        flashRemaining = 0.12f;
    }

    void draw() const {
        ALLEGRO_COLOR color = flashRemaining > 0.0f ? al_map_rgb(255, 255, 255) : al_map_rgb(176, 48, 48);
        al_draw_filled_circle(position.x, position.y, DummyRadius, color);
    }
};

bool circlesOverlap(Vector2 a, float aRadius, Vector2 b, float bRadius) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float reach = aRadius + bRadius;
    return dx * dx + dy * dy < reach * reach;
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

bool damagePressed() {
    ALLEGRO_KEYBOARD_STATE keyboard;
    al_get_keyboard_state(&keyboard);
    return al_key_down(&keyboard, ALLEGRO_KEY_K);
}

}  // namespace

// WASD moves. The mouse aims. Left click shoots. K applies test damage.
extern "C" int main(int, char**) {
    if (!al_init()) {
        return 1;
    }
    if (!al_init_primitives_addon() || !al_install_keyboard() || !al_install_mouse()) {
        return 1;
    }

    ALLEGRO_DISPLAY* display = al_create_display(Config::ScreenWidth, Config::ScreenHeight);
    if (display == nullptr) {
        return 1;
    }
    al_set_window_title(display, "Zombie Rush - Player Test");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / Config::TargetFPS);
    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    if (timer == nullptr || queue == nullptr) {
        al_destroy_timer(timer);
        al_destroy_display(display);
        return 1;
    }

    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_timer_event_source(timer));
    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_mouse_event_source());
    al_start_timer(timer);

    Player player;
    DummyTarget dummy;
    std::vector<Bullet> bullets;
    bool running = true;
    bool redraw = false;

    while (running) {
        ALLEGRO_EVENT event;
        al_wait_for_event(queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        } else if (event.type == ALLEGRO_EVENT_TIMER) {
            InputState input = readInput();
            player.update(FrameTime, input);
            if (player.shotFired()) {
                Vector2 aim = player.getAimDirection();
                Vector2 origin = player.getPosition();
                origin.x += aim.x * (player.getRadius() + Combat::BulletRadius);
                origin.y += aim.y * (player.getRadius() + Combat::BulletRadius);
                bullets.emplace_back(origin, aim);
            }
            if (damagePressed()) {
                player.takeDamage(TestDamage);
            }

            for (Bullet& bullet : bullets) {
                bullet.update(FrameTime);
            }
            for (Bullet& bullet : bullets) {
                if (!bullet.isActive()) {
                    continue;
                }
                if (circlesOverlap(bullet.getPosition(), bullet.getRadius(), dummy.position, DummyRadius)) {
                    bullet.deactivate();
                    dummy.onHit();
                }
            }
            bullets.erase(std::remove_if(bullets.begin(), bullets.end(),
                                         [](const Bullet& bullet) { return !bullet.isActive(); }),
                          bullets.end());
            dummy.update(FrameTime);
            redraw = true;
        }

        if (redraw && al_is_event_queue_empty(queue)) {
            al_clear_to_color(al_map_rgb(24, 28, 32));
            al_draw_rectangle(1.0f, 1.0f, static_cast<float>(Config::ScreenWidth) - 1.0f,
                              static_cast<float>(Config::ScreenHeight) - 1.0f, al_map_rgb(70, 78, 88), 2.0f);
            dummy.draw();
            for (const Bullet& bullet : bullets) {
                bullet.draw();
            }
            player.draw();
            al_flip_display();
            redraw = false;
        }
    }

    al_destroy_event_queue(queue);
    al_destroy_timer(timer);
    al_destroy_display(display);
    return 0;
}
