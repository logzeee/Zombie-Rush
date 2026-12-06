#include "progression/Score.h"

void Score::add(int amount) {
    if (amount > 0) {
        points += amount;
    }
}

int Score::total() const {
    return points;
}

void Score::reset() {
    points = 0;
}
