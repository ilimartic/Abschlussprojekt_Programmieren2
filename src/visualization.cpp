#include "visualization.hpp"
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"

void draw_model(const MechanicalModel& model, double scale, double offset_x, double offset_z) {

    for (int i = 0; i < model.springs.size(); i++) {
        const Spring& spring = model.springs[i];
        const MassPoint& point_i = model.points[spring.i];
        const MassPoint& point_j = model.points[spring.j];
        if (!point_i.active || !point_j.active) {
            continue;
        }
        int screen_x_i = point_i.x * scale + offset_x;
        int screen_z_i = point_i.z * scale + offset_z;
        int screen_x_j = point_j.x * scale + offset_x;
        int screen_z_j = point_j.z * scale + offset_z;

        draw_line(screen_x_i, screen_z_i, screen_x_j, screen_z_j, 150, 150, 150);
    }
    for (int i = 0; i < model.points.size(); i++) {
        const MassPoint& point = model.points[i];
        if (!point.active) {
            continue;
        }
        int screen_x = point.x * scale + offset_x;
        int screen_z = point.z * scale + offset_z;

        draw_circle(screen_x, screen_z, 5, false, 50, 100, 220);
    }
}