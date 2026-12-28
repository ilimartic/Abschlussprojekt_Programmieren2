#include "gui.hpp"
#include "solver.hpp"
#include "optimizer.hpp"
#include "visualization.hpp"
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include <algorithm>
#include <cmath>

static const int PANEL_WIDTH = 280;
static const int MIN_GRID_SIZE = 2;
static const int MAX_GRID_WIDTH = 35;
static const int MAX_GRID_HEIGHT = 15;

static bool is_mouse_over(const Button& btn, Vector2 mouse) {
    return mouse.x >= btn.x && mouse.x <= btn.x + btn.width && mouse.y >= btn.y && mouse.y <= btn.y + btn.height;
}

static bool draw_button(const Button& btn, Vector2 mouse, bool clicked, bool active = false) {
    bool hovered = is_mouse_over(btn, mouse);

    int r = 220;
    int g = 220;
    int b = 220;

    if (active) {
        r = 70;
        g = 130;
        b = 200;
    } else if (hovered) {
        r = 195;
        g = 195;
        b = 195;
    }

    draw_rect(btn.x, btn.y, btn.width, btn.height, false, r, g, b);
    draw_rect(btn.x, btn.y, btn.width, btn.height, true, 80, 80, 80);

    int text_r = active ? 255 : 20;
    int text_g = active ? 255 : 20;
    int text_b = active ? 255 : 20;
    draw_text(btn.label, btn.x + 8, btn.y + (btn.height - 16) / 2, 16, text_r, text_g, text_b);

    return hovered && clicked;
}

static void rebuild_empty_model(GuiState& state) {
    state.model = create_model(state.width, state.height);
    state.initial_model = state.model;
    state.status_text = "Leeres Modell erstellt";
}

static void load_mbb_preset(GuiState& state) {
    state.width = 31;
    state.height = 8;
    state.target_mass_percent = 50;
    state.model = create_model(state.width, state.height);
    set_bearing(state.model, 0, state.height - 1, false, true);
    set_bearing(state.model, state.width - 1, state.height - 1, true, true);
    set_force(state.model, state.width / 2, 0, 0.0, 1.0);
    solve_model(state.model);
    state.initial_model = state.model;
    state.status_text = "MBB-Balken geladen";
}

GuiState init_gui_state() {
    GuiState state;
    rebuild_empty_model(state);
    return state;
}

ViewTransform compute_view_transform(const MechanicalModel& model, int area_x, int area_y, int area_w, int area_h) {
    ViewTransform vt;
    const double padding = 70.0;

    double usable_w = area_w - 2.0 * padding;
    double usable_h = area_h - 2.0 * padding;

    int span_x = std::max(1, model.width - 1);
    int span_z = std::max(1, model.height - 1);

    double scale_x = usable_w / span_x;
    double scale_z = usable_h / span_z;
    vt.scale = std::min(scale_x, scale_z);

    double model_px_w = span_x * vt.scale;
    double model_px_h = span_z * vt.scale;
    vt.offset_x = area_x + (area_w - model_px_w) * 0.5;
    vt.offset_z = area_y + (area_h - model_px_h) * 0.5;

    return vt;
}

void run_gui() {
    GuiState state = init_gui_state();

    while (running()) {
        Vector2 mouse = GetMousePosition();
        bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

        begin_drawing();

        int screen_w = get_screen_width();
        int screen_h = get_screen_height();

        // Sidebar und Zeichenflaeche
        draw_rect(0, 0, PANEL_WIDTH, screen_h, false, 232, 232, 232);
        draw_rect(PANEL_WIDTH, 0, screen_w - PANEL_WIDTH, screen_h, false, 248, 248, 248);
        draw_line(PANEL_WIDTH, 0, PANEL_WIDTH, screen_h, 150, 150, 150);

        draw_line(16, 46, PANEL_WIDTH - 16, 46, 170, 170, 170);

        // Bauraum: Breite & Hoehe
        draw_text("Bauraum (Massepunkte)", 16, 60, 16, 40, 40, 40);

        draw_text("Breite: " + std::to_string(state.width), 16, 92, 16, 20, 20, 20);
        if (draw_button({160, 86, 45, 28, "-"}, mouse, clicked) && state.width > MIN_GRID_SIZE) {
            state.width--;
            rebuild_empty_model(state);
        }
        if (draw_button({215, 86, 45, 28, "+"}, mouse, clicked) && state.width < MAX_GRID_WIDTH) {
            state.width++;
            rebuild_empty_model(state);
        }

        draw_text("Hoehe: " + std::to_string(state.height), 16, 130, 16, 20, 20, 20);
        if (draw_button({160, 124, 45, 28, "-"}, mouse, clicked) && state.height > MIN_GRID_SIZE) {
            state.height--;
            rebuild_empty_model(state);
        }
        if (draw_button({215, 124, 45, 28, "+"}, mouse, clicked) && state.height < MAX_GRID_HEIGHT) {
            state.height++;
            rebuild_empty_model(state);
        }

        // Zielmasse
        double current_mass = calculate_mass(state.model);
        double initial_mass = calculate_mass(state.initial_model);
        int target_kg = static_cast<int>(std::round(initial_mass * state.target_mass_percent / 100.0));

        draw_line(16, 168, PANEL_WIDTH - 16, 168, 170, 170, 170);
        draw_text("Zielmasse", 16, 180, 16, 40, 40, 40);
        draw_text(std::to_string(state.target_mass_percent) + "% (" + std::to_string(target_kg) + " kg)", 16, 212, 16,
                  20, 20, 20);

        if (draw_button({160, 206, 45, 28, "-5"}, mouse, clicked) && state.target_mass_percent > 10) {
            state.target_mass_percent -= 5;
        }
        if (draw_button({215, 206, 45, 28, "+5"}, mouse, clicked) && state.target_mass_percent < 95) {
            state.target_mass_percent += 5;
        }

        // Vorlagen
        draw_line(16, 250, PANEL_WIDTH - 16, 250, 170, 170, 170);
        draw_text("Vorlagen", 16, 262, 16, 40, 40, 40);

        if (draw_button({16, 288, 118, 32, "MBB-Balken"}, mouse, clicked)) {
            load_mbb_preset(state);
        }
        if (draw_button({146, 288, 118, 32, "Neu (Leer)"}, mouse, clicked)) {
            rebuild_empty_model(state);
        }

        // Statusbereich unten links
        draw_line(16, screen_h - 90, PANEL_WIDTH - 16, screen_h - 90, 170, 170, 170);
        draw_text("Masse: " + std::to_string(static_cast<int>(current_mass)) + " / " +
                      std::to_string(static_cast<int>(initial_mass)) + " kg",
                  16, screen_h - 76, 16, 20, 20, 20);
        draw_text(state.status_text, 16, screen_h - 46, 15, 60, 60, 60);

        // Modell auf der Zeichenflaeche zeichnen
        ViewTransform vt = compute_view_transform(state.model, PANEL_WIDTH, 0, screen_w - PANEL_WIDTH, screen_h);
        draw_model(state.model, vt.scale, vt.offset_x, vt.offset_z, 0.0);

        end_drawing();
    }
}