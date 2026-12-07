#pragma once

#include <algorithm>
#include <allegro5/allegro_primitives.h>
#include "Collision.h"
#include "player/Player.h"

namespace Playtest {
    constexpr float WavePauseSeconds = 2.0f;
    constexpr int MedkitHealing = 20;
    constexpr float MedkitRadius = 12.0f;

    // Each scheduled wave gets one opportunity; an uncollected kit blocks another.
    struct Medkit {
        Vector2 position{};
        bool active = false;

        bool tryCollect(Player& player) {
            if (!active || !circlesOverlap(position, MedkitRadius,
                                           player.getPosition(), player.getRadius())) return false;
            if (!player.heal(MedkitHealing)) return false;
            active = false;
            return true;
        }

        void draw() const {
            if (!active) return;
            const float x = position.x;
            const float y = position.y;
            al_draw_filled_ellipse(x, y + 11, 15, 5, al_map_rgb(29, 34, 30));
            al_draw_rounded_rectangle(x - 5, y - 14, x + 5, y - 7, 2, 2, al_map_rgb(228, 235, 216), 2);
            al_draw_filled_rounded_rectangle(x - 13, y - 9, x + 13, y + 11, 3, 3, al_map_rgb(234, 238, 221));
            al_draw_rounded_rectangle(x - 13, y - 9, x + 13, y + 11, 3, 3, al_map_rgb(35, 49, 34), 2);
            al_draw_filled_rectangle(x - 3, y - 6, x + 3, y + 8, al_map_rgb(85, 160, 63));
            al_draw_filled_rectangle(x - 7, y - 2, x + 7, y + 4, al_map_rgb(85, 160, 63));
        }
    };

    struct MedkitSchedule {
        int kills = 0;
        bool opportunityUsed = false;

        void onKill(int wave, int total, Vector2 position, Medkit& kit) {
            ++kills;
            if (opportunityUsed || (wave != 3 && wave != 5) || kills < (total + 1) / 2) return;
            opportunityUsed = true;
            if (!kit.active) {
                kit.position = position;
                kit.active = true;
            }
        }
    };

    struct WavePause {
        float remaining = WavePauseSeconds;
        void reset() { remaining = WavePauseSeconds; }
        bool update(float dt) {
            remaining = std::max(0.0f, remaining - dt);
            return remaining <= 0.0f;
        }
        float opacity() const {
            return std::clamp(remaining / 0.7f, 0.0f, 1.0f);
        }
    };
}
