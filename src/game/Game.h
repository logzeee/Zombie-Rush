#pragma once

struct ALLEGRO_EVENT_QUEUE;
struct ALLEGRO_FONT;

class Game {
public:
    void run(ALLEGRO_EVENT_QUEUE* queue, ALLEGRO_FONT* font);
};
