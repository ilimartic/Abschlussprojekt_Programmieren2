#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include "model.hpp"

int main() {
    MechanicalModel model = create_model(5, 3);

    set_bearing(model, 0, 2, true, true);
    set_bearing(model, 4, 2, false, true);

    set_force(model, 2, 0, 0.0, 1.0);

    std::cout << set_force(model, 5, 0, 0.0, 1.0) << std::endl;

    for (int i = 0; i < model.points.size(); i++) {
        std::cout << i
                << " | fixed_x: " << model.points[i].fixed_x
                << " | fixed_z: " << model.points[i].fixed_z
                << " | fx: " << model.points[i].fx
                << " | fz: " << model.points[i].fz
                << std::endl;
    }

    return 0;
}