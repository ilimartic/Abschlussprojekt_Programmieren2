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
    set_bearing(model, 2, 2, false, true);
    set_bearing(model, 4, 1, true, false);

    set_force(model, 0, 0, 0.0, 10.0);
    set_force(model, 1, 0, 10.0, 0.0);
    set_force(model, 2, 0, 5.0, 5.0);
    set_force(model, 3, 0, 0.0, -10.0);
    set_force(model, 4, 0, -5.0, -5.0);

        optimize_model(model, 10.0);

    while (running()) {
        begin_drawing();

        draw_model(model);

        end_drawing();
    }

    return 0;
}