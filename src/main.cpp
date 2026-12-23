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
    /*
    MechanicalModel model = create_model(5, 3);

    set_bearing(model, 0, 2, true, true);
    set_bearing(model, 4, 2, false, true);
    set_force(model, 2, 0, 0.0, 10.0);

    solve_model(model);
    double initial_compliance = calculate_compliance(model);

    optimize_model(model, 10.0);
    double final_compliance = calculate_compliance(model);

    std::cout << "Initial compliance: " << initial_compliance << std::endl;
    std::cout << "Final compliance: " << final_compliance << std::endl;
    
    while (running()) {
        begin_drawing();

        draw_model(model, 200, 200, 200, 0.0);

        end_drawing();
    }
    */

    test_optimizer();

    return 0;
}