#pragma once

#include "Vector2.h"

struct InputState {
    bool moveUp = false;
    bool moveDown = false;
    bool moveLeft = false;
    bool moveRight = false;
    bool fire = false;
    Vector2 mouse;
};
