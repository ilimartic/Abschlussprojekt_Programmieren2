#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include "model.hpp"
#include "solver.hpp"


int main() {
    MechanicalModel model = create_model(2, 2);

    set_bearing(model, 0, 0, true, true);
    set_bearing(model, 1, 0, false, true);

    set_force(model, 1, 1, 0.0, 10.0);

    solve_model(model);

    model.points[2].active = false;

    solve_model(model);

    for (int i = 0; i < model.points.size(); i++) {
        const MassPoint& point = model.points[i];

        std::cout << i << ": " << point.ux << ", " << point.uz << " | " << point.energy << " J" << std::endl;
    }

    return 0;
}