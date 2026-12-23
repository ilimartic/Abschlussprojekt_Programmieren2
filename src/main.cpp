#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include "model.hpp"
#include "solver.hpp"
#include "connectivity.hpp"
#include "optimizer.hpp"
#include "visualization.hpp"
#include "tests.hpp"

int main() {
    MechanicalModel initial_model;
    MechanicalModel model = test_mbb(initial_model);

    run_tests();

    
    while (running()) {
        begin_drawing();

        draw_model(initial_model, 25.0, 265.0, 30.0, 0.0);
        draw_model(model, 25.0, 265.0, 260.0, 0.0);
        draw_model(model, 25.0, 265.0, 490.0, 0.01);

        end_drawing();
    }
    
    return 0;
}