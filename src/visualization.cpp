#include "visualization.hpp"
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include <cmath>

void draw_bearing(const MassPoint& point, int screen_x, int screen_z) {
    if (point.fixed_z) {
        if (point.fixed_x) { // fixed x and z
            draw_line(screen_x, screen_z, screen_x - 10, screen_z + 15, 0, 0, 0);
            draw_line(screen_x, screen_z, screen_x + 10, screen_z + 15, 0, 0, 0);
            draw_line(screen_x - 10, screen_z + 15, screen_x + 10, screen_z + 15, 0, 0, 0);
            draw_line(screen_x - 15, screen_z + 17, screen_x + 15, screen_z + 17, 0, 0, 0);
        } else { // fixed z
            draw_line(screen_x, screen_z, screen_x - 10, screen_z + 15, 0, 0, 0);
            draw_line(screen_x, screen_z, screen_x + 10, screen_z + 15, 0, 0, 0);
            draw_line(screen_x - 10, screen_z + 15, screen_x + 10, screen_z + 15, 0, 0, 0);
            draw_circle(screen_x - 5, screen_z + 18, 3, true, 0, 0, 0);
            draw_circle(screen_x + 5, screen_z + 18, 3, true, 0, 0, 0);
            draw_line(screen_x - 15, screen_z + 21, screen_x + 15, screen_z + 21, 0, 0, 0);
        }
    } else if (point.fixed_x) { // fixed x
        draw_line(screen_x, screen_z, screen_x + 15, screen_z + 10, 0, 0, 0);
        draw_line(screen_x, screen_z, screen_x + 15, screen_z - 10, 0, 0, 0);
        draw_line(screen_x + 15, screen_z - 10, screen_x + 15, screen_z + 10, 0, 0, 0);
        draw_circle(screen_x + 18, screen_z - 5, 3, true, 0, 0, 0);
        draw_circle(screen_x + 18, screen_z + 5, 3, true, 0, 0, 0);
        draw_line(screen_x + 21, screen_z - 15, screen_x + 21, screen_z + 15, 0, 0, 0);
    }
}

void draw_force(const MassPoint& point, int screen_x, int screen_z, double force_scale = 25.0) {
    if (point.fx == 0.0 && point.fz == 0.0) {
        return;
    }
    int screen_x_end = screen_x + point.fx * force_scale;
    int screen_z_end = screen_z + point.fz * force_scale;
    draw_line(screen_x, screen_z, screen_x_end, screen_z_end, 255, 0, 0);

    double force_magnitude = std::sqrt(point.fx * point.fx + point.fz * point.fz);
    double nx = point.fx / force_magnitude;
    double nz = point.fz / force_magnitude;
    double x_orthogonal = -nz;
    double z_orthogonal = nx;

    const double head_length = 10.0;
    const double head_width = 5.0;
    int x_head_1 = screen_x_end - head_length * nx + head_width * x_orthogonal;
    int z_head_1 = screen_z_end - head_length * nz + head_width * z_orthogonal;
    int x_head_2 = screen_x_end - head_length * nx - head_width * x_orthogonal;
    int z_head_2 = screen_z_end - head_length * nz - head_width * z_orthogonal;
    draw_line(screen_x_end, screen_z_end, x_head_1, z_head_1, 255, 0, 0);
    draw_line(screen_x_end, screen_z_end, x_head_2, z_head_2, 255, 0, 0);
}

double get_max_energy(const MechanicalModel& model) {
    double max_energy = 0.0;
    for (int i = 0; i < model.points.size(); i++) {
        if (!model.points[i].active) {
            continue;
        }
        if (model.points[i].energy > max_energy) {
            max_energy = model.points[i].energy;
        }
    }
    return max_energy;
}

void draw_model(const MechanicalModel& model, double scale, double offset_x, double offset_z,
                double deformation_scale) {
    double max_energy = get_max_energy(model);

    for (int i = 0; i < model.springs.size(); i++) {
        const Spring& spring = model.springs[i];
        const MassPoint& point_i = model.points[spring.i];
        const MassPoint& point_j = model.points[spring.j];
        if (!point_i.active || !point_j.active) {
            continue;
        }
        int screen_x_i = (point_i.x + point_i.ux * deformation_scale) * scale + offset_x;
        int screen_z_i = (point_i.z + point_i.uz * deformation_scale) * scale + offset_z;
        int screen_x_j = (point_j.x + point_j.ux * deformation_scale) * scale + offset_x;
        int screen_z_j = (point_j.z + point_j.uz * deformation_scale) * scale + offset_z;

        draw_line(screen_x_i, screen_z_i, screen_x_j, screen_z_j, 150, 150, 150);
    }
    for (int i = 0; i < model.points.size(); i++) {
        const MassPoint& point = model.points[i];
        if (!point.active) {
            continue;
        }
        int screen_x = (point.x + point.ux * deformation_scale) * scale + offset_x;
        int screen_z = (point.z + point.uz * deformation_scale) * scale + offset_z;

        double normalized_energy = 0.0;
        if (max_energy > 0.0) {
            normalized_energy = point.energy / max_energy;
        }
        int red = 255 * normalized_energy;
        int green = 0;
        int blue = 255 * (1 - normalized_energy);

        draw_bearing(point, screen_x, screen_z);
        draw_force(point, screen_x, screen_z);
        draw_circle(screen_x, screen_z, 5, false, red, green, blue);
    }
}