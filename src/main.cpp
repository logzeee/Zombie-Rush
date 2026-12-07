#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>

#include "GameConfig.h"
#include "game/Game.h"

extern "C" int main(int, char**) {
    if (!al_init()) {
        return 1;
    }
    if (!al_init_primitives_addon() || !al_init_font_addon() || !al_init_image_addon() || !al_init_ttf_addon() || !al_install_keyboard() || !al_install_mouse()) {
        return 1;
    }

    ALLEGRO_DISPLAY* display = al_create_display(Config::ScreenWidth, Config::ScreenHeight);
    if (display == nullptr) {
        return 1;
    }
    al_set_window_title(display, "Zombie Rush");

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
    al_register_event_source(queue, al_get_mouse_event_source());
    al_start_timer(timer);

    Game game;
    game.run(queue, font);

    al_destroy_font(font);
    al_destroy_event_queue(queue);
    al_destroy_timer(timer);
    al_destroy_display(display);
    return 0;
}
