#pragma once

#include "Vector2.h"

inline bool circlesOverlap(Vector2 a, float aRadius, Vector2 b, float bRadius) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float reach = aRadius + bRadius;
    return dx * dx + dy * dy < reach * reach;
}
