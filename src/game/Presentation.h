#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include "GameConfig.h"

namespace Presentation {
    // Static decorative floor: no walls, obstacles or changes to collision/spawning.
    inline void pavement() {
        al_clear_to_color(al_map_rgb(57, 63, 66));
        for (int row = 0; row < 5; ++row) {
            for (int col = 0; col < 7; ++col) {
                const float x = col * 160.0f - (row % 2) * 70.0f;
                const float y = row * 160.0f;
                const int shade = (row * 7 + col * 3) % 5;
                al_draw_filled_rectangle(x + 1, y + 1, x + 159, y + 159,
                                         al_map_rgb(55 + shade, 61 + shade, 64 + shade));
                al_draw_line(x, y, x + 160, y, al_map_rgb(44, 50, 52), 1);
                al_draw_line(x, y, x, y + 160, al_map_rgb(44, 50, 52), 1);
                const float cx = x + 35 + (col * 19 + row * 13) % 65;
                const float cy = y + 40 + (col * 17) % 50;
                const ALLEGRO_COLOR crack = al_map_rgb(40, 47, 48);
                al_draw_line(cx, cy, cx + 9, cy + 14, crack, 1);
                al_draw_line(cx + 9, cy + 14, cx + 5, cy + 31, crack, 1);
                al_draw_line(cx + 5, cy + 31, cx + 22, cy + 48, crack, 1);
                al_draw_line(cx + 9, cy + 14, cx + 23, cy + 17, crack, 1);
            }
        }
        for (int i = 0; i < 7; ++i) {
            float x = 65.0f + (i * 173) % 870;
            float y = 130.0f + (i * 113) % 520;
            al_draw_filled_ellipse(x, y, 19, 5, al_map_rgb(61, 77, 54));
            al_draw_filled_ellipse(x + 16, y - 5, 8, 3, al_map_rgb(61, 77, 54));
            al_draw_filled_circle(x - 24, y + 4, 2, al_map_rgb(66, 79, 57));
        }
    }

    inline std::string assetPath(const char* filename) {
        ALLEGRO_PATH* path = al_get_standard_path(ALLEGRO_EXENAME_PATH);
        if (path == nullptr) return std::string("assets/") + filename;
        al_set_path_filename(path, "");
        std::string base = al_path_cstr(path, ALLEGRO_NATIVE_PATH_SEP);
        al_destroy_path(path);
        return base + "assets/" + filename;
    }

    struct Assets {
        ALLEGRO_BITMAP* menu = nullptr;
        ALLEGRO_FONT* arcade = nullptr;
        Assets() {
            menu = al_load_bitmap(assetPath("menu_background.png").c_str());
            arcade = al_load_ttf_font(assetPath("fonts/Bungee-Regular.ttf").c_str(), 64, 0);
            // Also support launching a manually compiled binary from the repository root.
            if (!menu) menu = al_load_bitmap("assets/menu_background.png");
            if (!arcade) arcade = al_load_ttf_font("assets/fonts/Bungee-Regular.ttf", 64, 0);
            if (!menu || !arcade) std::fprintf(stderr, "Some menu/font assets are missing; using visual fallbacks. Reconfigure and rebuild with CMake.\n");
        }
        ~Assets() { if (menu) al_destroy_bitmap(menu); if (arcade) al_destroy_font(arcade); }
        Assets(const Assets&) = delete;
        Assets& operator=(const Assets&) = delete;
    };

    inline ALLEGRO_COLOR tint(float r, float g, float b, float alpha = 1.0f) {
        return al_map_rgba_f(r * alpha, g * alpha, b * alpha, alpha);
    }

    inline void label(ALLEGRO_FONT* font, const char* text, float x, float y, float height,
                      ALLEGRO_COLOR color, int align = ALLEGRO_ALIGN_LEFT) {
        const float scale = height / static_cast<float>(al_get_font_line_height(font));
        ALLEGRO_TRANSFORM saved = *al_get_current_transform();
        ALLEGRO_TRANSFORM transform;
        al_identity_transform(&transform);
        al_scale_transform(&transform, scale, scale);
        al_compose_transform(&transform, &saved);
        al_use_transform(&transform);
        al_draw_text(font, color, x / scale, y / scale, align, text);
        al_use_transform(&saved);
    }

    inline void headline(ALLEGRO_FONT* font, const char* text, float x, float y, float height,
                         float opacity = 1.0f) {
        const ALLEGRO_COLOR outline = tint(0.04f, 0.07f, 0.04f, opacity);
        for (int dx : {-3, 0, 3}) for (int dy : {-3, 0, 3}) {
            if (dx || dy) label(font, text, x + dx, y + dy, height, outline, ALLEGRO_ALIGN_CENTRE);
        }
        label(font, text, x, y, height, tint(0.75f, 0.91f, 0.43f, opacity), ALLEGRO_ALIGN_CENTRE);
    }

    inline void menu(const Assets& assets, ALLEGRO_FONT* fallback, float elapsed) {
        if (assets.menu) {
            // This artwork already includes its title and instructions.
            // Fit the entire image without cropping or stretching the characters.
            const float imageWidth = static_cast<float>(al_get_bitmap_width(assets.menu));
            const float imageHeight = static_cast<float>(al_get_bitmap_height(assets.menu));
            const float scale = std::min(Config::ScreenWidth / imageWidth,
                                         Config::ScreenHeight / imageHeight);
            const float width = imageWidth * scale;
            const float height = imageHeight * scale;
            al_clear_to_color(al_map_rgb(16, 20, 22));
            al_draw_scaled_bitmap(assets.menu, 0, 0, imageWidth, imageHeight,
                                  (Config::ScreenWidth - width) * 0.5f,
                                  (Config::ScreenHeight - height) * 0.5f, width, height, 0);
            return;
        }
        pavement();
        ALLEGRO_FONT* titleFont = assets.arcade ? assets.arcade : fallback;
        // Text fallback if the menu image could not be loaded.
        al_draw_filled_rounded_rectangle(215, 60, 785, 421, 18, 18, tint(0.02f, 0.04f, 0.04f, 0.60f));
        headline(titleFont, "ZOMBIE", 500, 72, 100);
        headline(titleFont, "RUSH", 500, 165, 100);
        const float pulse = 0.82f + 0.18f * std::sin(elapsed * 3.0f);
        label(titleFont, "PRESS ENTER TO START", 500, 292, 25,
              tint(0.95f, 0.95f, 0.83f, pulse), ALLEGRO_ALIGN_CENTRE);
        label(fallback, "WASD / ARROWS TO MOVE", 500, 340, 17,
              al_map_rgb(225, 232, 213), ALLEGRO_ALIGN_CENTRE);
        label(fallback, "MOUSE TO AIM - HOLD CLICK TO SHOOT", 500, 366, 15,
              al_map_rgb(225, 232, 213), ALLEGRO_ALIGN_CENTRE);
        label(fallback, "FIRE IN BURSTS. DON'T OVERHEAT.", 500, 391, 14,
              al_map_rgb(186, 205, 166), ALLEGRO_ALIGN_CENTRE);
    }
}
