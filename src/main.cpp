#include <allegro5/allegro.h>

#include "GameConfig.h"

extern "C" int main(int, char**) {
    if (!al_init()) {
        return 1;
    }

    ALLEGRO_DISPLAY* display = al_create_display(Config::ScreenWidth, Config::ScreenHeight);
    if (display == nullptr) {
        return 1;
    }
    al_set_window_title(display, "Zombie Rush");

    ALLEGRO_TIMER* timer = al_create_timer(1.0 / Config::TargetFPS);
    ALLEGRO_EVENT_QUEUE* queue = al_create_event_queue();
    if (timer == nullptr || queue == nullptr) {
        al_destroy_timer(timer);
        al_destroy_display(display);
        return 1;
    }

    al_register_event_source(queue, al_get_display_event_source(display));
    al_register_event_source(queue, al_get_timer_event_source(timer));
    al_start_timer(timer);

    bool running = true;
    while (running) {
        ALLEGRO_EVENT event;
        al_wait_for_event(queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            running = false;
        } else if (event.type == ALLEGRO_EVENT_TIMER) {
            al_clear_to_color(al_map_rgb(24, 28, 32));
            al_flip_display();
        }
    }

    al_destroy_event_queue(queue);
    al_destroy_timer(timer);
    al_destroy_display(display);
    return 0;
}
