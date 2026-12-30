#ifndef GUI_HPP
#define GUI_HPP

#include "model.hpp"
#include <string>

enum class Tool {
    FIXED_BEARING,
    ROLLER_Z,
    ROLLER_X,
    FORCE,
    ERASE
};

struct Button {
    int x = 0;
    int y = 0;
    int width = 0;
    int height = 0;
    std::string label;
};

struct ViewTransform {
    double scale = 1.0;
    double offset_x = 0.0;
    double offset_z = 0.0;
};

struct GuiState {
    int width = 12;
    int height = 6;
    int target_mass_percent = 50;
    Tool active_tool = Tool::FIXED_BEARING;
    double force_x = 0.0;
    double force_z = 1.0;
    MechanicalModel model;
    MechanicalModel initial_model;
    std::string status_text = "Bauraum anpassen oder Vorlage laden";
};

GuiState init_gui_state();
ViewTransform compute_view_transform(const MechanicalModel& model, int area_x, int area_y, int area_w, int area_h);
int find_hovered_point(const MechanicalModel& model, const ViewTransform& vt, double mouse_x, double mouse_y);
void run_gui();

#endif