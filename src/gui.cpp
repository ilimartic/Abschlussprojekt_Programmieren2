#include "gui.hpp"
#include "connectivity.hpp"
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
static const double MIN_FORCE = -5.0;
static const double MAX_FORCE = 5.0;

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

static void clear_solution(MechanicalModel& model) {
    for (int i = 0; i < model.points.size(); i++) {
        model.points[i].ux = 0.0;
        model.points[i].uz = 0.0;
        model.points[i].energy = 0.0;
    }
    for (int i = 0; i < model.springs.size(); i++) {
        model.springs[i].energy = 0.0;
    }
}

static void update_model_preview(GuiState& state) {
    if (is_connected(state.model) && solve_model(state.model)) {
        state.status_text = "Modell stabil (geloest)";
    } else {
        clear_solution(state.model);
        state.status_text = "Instabil (Lager pruefen)";
    }
    state.initial_model = state.model;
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
    update_model_preview(state);
    state.status_text = "MBB-Balken geladen";
}

static void apply_tool_at_point(GuiState& state, int point_index, bool right_click) {
    int px = static_cast<int>(state.model.points[point_index].x);
    int pz = static_cast<int>(state.model.points[point_index].z);

    if (right_click || state.active_tool == Tool::ERASE) {
        set_bearing(state.model, px, pz, false, false);
        set_force(state.model, px, pz, 0.0, 0.0);
    } else {
        switch (state.active_tool) {
        case Tool::FIXED_BEARING:
            set_bearing(state.model, px, pz, true, true);
            break;
        case Tool::ROLLER_Z:
            set_bearing(state.model, px, pz, false, true);
            break;
        case Tool::ROLLER_X:
            set_bearing(state.model, px, pz, true, false);
            break;
        case Tool::FORCE:
            set_force(state.model, px, pz, state.force_x, state.force_z);
            break;
        case Tool::ERASE:
            break;
        }
    }

    update_model_preview(state);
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

int find_hovered_point(const MechanicalModel& model, const ViewTransform& vt, double mouse_x, double mouse_y) {
    double max_dist = std::max(8.0, std::min(18.0, vt.scale * 0.45));
    double best_dist = max_dist;
    int best_index = -1;

    for (int i = 0; i < model.points.size(); i++) {
        const MassPoint& point = model.points[i];
        if (!point.active) {
            continue;
        }
        double sx = point.x * vt.scale + vt.offset_x;
        double sz = point.z * vt.scale + vt.offset_z;
        double dist = std::hypot(mouse_x - sx, mouse_y - sz);
        if (dist <= best_dist) {
            best_dist = dist;
            best_index = i;
        }
    }

    return best_index;
}

void run_gui() {
    GuiState state = init_gui_state();

    while (running()) {
        Vector2 mouse = GetMousePosition();
        bool clicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT);
        bool right_clicked = IsMouseButtonPressed(MOUSE_BUTTON_RIGHT);

        begin_drawing();

        int screen_w = get_screen_width();
        int screen_h = get_screen_height();

        // Sidebar und Zeichenflaeche
        draw_rect(0, 0, PANEL_WIDTH, screen_h, false, 232, 232, 232);
        draw_rect(PANEL_WIDTH, 0, screen_w - PANEL_WIDTH, screen_h, false, 248, 248, 248);
        draw_line(PANEL_WIDTH, 0, PANEL_WIDTH, screen_h, 150, 150, 150);

        // Bauraum: Breite & Hoehe
        draw_text("Bauraum (Massepunkte)", 16, 54, 16, 40, 40, 40);

        draw_text("Breite: " + std::to_string(state.width), 16, 80, 16, 20, 20, 20);
        if (draw_button({160, 74, 45, 28, "-"}, mouse, clicked) && state.width > MIN_GRID_SIZE) {
            state.width--;
            rebuild_empty_model(state);
        }
        if (draw_button({215, 74, 45, 28, "+"}, mouse, clicked) && state.width < MAX_GRID_WIDTH) {
            state.width++;
            rebuild_empty_model(state);
        }

        draw_text("Hoehe: " + std::to_string(state.height), 16, 114, 16, 20, 20, 20);
        if (draw_button({160, 108, 45, 28, "-"}, mouse, clicked) && state.height > MIN_GRID_SIZE) {
            state.height--;
            rebuild_empty_model(state);
        }
        if (draw_button({215, 108, 45, 28, "+"}, mouse, clicked) && state.height < MAX_GRID_HEIGHT) {
            state.height++;
            rebuild_empty_model(state);
        }

        // Zielmasse
        double current_mass = calculate_mass(state.model);
        double initial_mass = calculate_mass(state.initial_model);
        int target_kg = static_cast<int>(std::round(initial_mass * state.target_mass_percent / 100.0));

        draw_line(16, 146, PANEL_WIDTH - 16, 146, 170, 170, 170);
        draw_text("Zielmasse", 16, 156, 16, 40, 40, 40);
        draw_text(std::to_string(state.target_mass_percent) + "% (" + std::to_string(target_kg) + " kg)", 16, 184, 16,
                  20, 20, 20);

        if (draw_button({160, 178, 45, 28, "-5"}, mouse, clicked) && state.target_mass_percent > 10) {
            state.target_mass_percent -= 5;
        }
        if (draw_button({215, 178, 45, 28, "+5"}, mouse, clicked) && state.target_mass_percent < 95) {
            state.target_mass_percent += 5;
        }

        // Vorlagen
        draw_line(16, 216, PANEL_WIDTH - 16, 216, 170, 170, 170);
        draw_text("Vorlagen", 16, 226, 16, 40, 40, 40);

        if (draw_button({16, 250, 118, 30, "MBB-Balken"}, mouse, clicked)) {
            load_mbb_preset(state);
        }
        if (draw_button({146, 250, 118, 30, "Neu (Leer)"}, mouse, clicked)) {
            rebuild_empty_model(state);
        }

        // Werkzeuge fuer Lager und Kraefte
        draw_line(16, 290, PANEL_WIDTH - 16, 290, 170, 170, 170);
        draw_text("Werkzeug (Klick auf Punkt)", 16, 300, 16, 40, 40, 40);

        if (draw_button({16, 324, 118, 30, "Festlager"}, mouse, clicked, state.active_tool == Tool::FIXED_BEARING)) {
            state.active_tool = Tool::FIXED_BEARING;
        }
        if (draw_button({146, 324, 118, 30, "Loslager Z"}, mouse, clicked, state.active_tool == Tool::ROLLER_Z)) {
            state.active_tool = Tool::ROLLER_Z;
        }
        if (draw_button({16, 360, 118, 30, "Loslager X"}, mouse, clicked, state.active_tool == Tool::ROLLER_X)) {
            state.active_tool = Tool::ROLLER_X;
        }
        if (draw_button({146, 360, 118, 30, "Kraft"}, mouse, clicked, state.active_tool == Tool::FORCE)) {
            state.active_tool = Tool::FORCE;
        }
        if (draw_button({16, 396, 248, 30, "Loeschen (Rechtsklick)"}, mouse, clicked,
                        state.active_tool == Tool::ERASE)) {
            state.active_tool = Tool::ERASE;
        }

        // Kraftkomponenten Fx und Fz
        draw_text("Kraft-Werte (N)", 16, 438, 16, 40, 40, 40);

        draw_text("Fx: " + std::to_string(static_cast<int>(state.force_x)) + " N", 16, 466, 16, 20, 20, 20);
        if (draw_button({160, 460, 45, 28, "-"}, mouse, clicked) && state.force_x > MIN_FORCE) {
            state.force_x -= 1.0;
        }
        if (draw_button({215, 460, 45, 28, "+"}, mouse, clicked) && state.force_x < MAX_FORCE) {
            state.force_x += 1.0;
        }

        draw_text("Fz: " + std::to_string(static_cast<int>(state.force_z)) + " N", 16, 500, 16, 20, 20, 20);
        if (draw_button({160, 494, 45, 28, "-"}, mouse, clicked) && state.force_z > MIN_FORCE) {
            state.force_z -= 1.0;
        }
        if (draw_button({215, 494, 45, 28, "+"}, mouse, clicked) && state.force_z < MAX_FORCE) {
            state.force_z += 1.0;
        }

        // Zeichenflaeche: Punkt unter der Maus bestimmen und Klick anwenden
        ViewTransform vt = compute_view_transform(state.model, PANEL_WIDTH, 0, screen_w - PANEL_WIDTH, screen_h);
        int hovered_index = -1;
        if (mouse.x > PANEL_WIDTH) {
            hovered_index = find_hovered_point(state.model, vt, mouse.x, mouse.y);
            if (hovered_index != -1 && (clicked || right_clicked)) {
                apply_tool_at_point(state, hovered_index, right_clicked);
            }
        }

        draw_model(state.model, vt.scale, vt.offset_x, vt.offset_z, 0.0);

        // Hover-Ring und Koordinatenanzeige auf der Zeichenflaeche
        if (hovered_index != -1) {
            const MassPoint& pt = state.model.points[hovered_index];
            int sx = static_cast<int>(pt.x * vt.scale + vt.offset_x);
            int sz = static_cast<int>(pt.z * vt.scale + vt.offset_z);
            draw_circle(sx, sz, 9, true, 0, 160, 0);
            draw_text("Punkt (" + std::to_string(static_cast<int>(pt.x)) + ", " +
                          std::to_string(static_cast<int>(pt.z)) + ")",
                      PANEL_WIDTH + 16, 16, 16, 40, 40, 40);
        }

        // Statusbereich unten links
        draw_line(16, screen_h - 90, PANEL_WIDTH - 16, screen_h - 90, 170, 170, 170);
        draw_text("Masse: " + std::to_string(static_cast<int>(current_mass)) + " / " +
                      std::to_string(static_cast<int>(initial_mass)) + " kg",
                  16, screen_h - 76, 16, 20, 20, 20);
        draw_text(state.status_text, 16, screen_h - 46, 15, 60, 60, 60);

        end_drawing();
    }
}