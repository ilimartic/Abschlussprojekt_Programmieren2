#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include "model.hpp"
#include "solver.hpp"
#include "connectivity.hpp"
#include "optimizer.hpp"
#include "visualization.hpp"

int main() {
    MechanicalModel model = create_model(5, 3);

    set_bearing(model, 0, 2, true, true);
    set_bearing(model, 4, 2, false, true);
    set_force(model, 2, 0, 0.0, 10.0);

    solve_model(model);
    std::cout << "ux: " << model.points[2].ux << std::endl;
    std::cout << "uz: " << model.points[2].uz << std::endl;

    while (running()) {
        begin_drawing();

        draw_model(model, 200, 200, 200, 0.05);

        end_drawing();
    }

    return 0;
}