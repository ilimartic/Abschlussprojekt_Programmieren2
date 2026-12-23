#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include "model.hpp"
#include "solver.hpp"
#include "connectivity.hpp"
#include "optimizer.hpp"

int main() {
    std::cout << "Fall 1:" << std::endl << "-----------------------------------------" << std::endl;
    MechanicalModel model = create_model(5, 3);
    set_bearing(model, 0, 2, true, true);
    set_bearing(model, 4, 2, false, true);
    set_force(model, 2, 0, 0.0, 10.0);

    optimize_model(model, 10.0);

    std::cout << std::boolalpha;
    std::cout << "Connected: " << is_connected(model) << std::endl;
    std::cout << "Stable: " << is_mechanically_stable(model) << std::endl << std::endl;

    std::cout << "Fall 2:" << std::endl << "-----------------------------------------" << std::endl;
    model = create_model(5, 3);
    set_bearing(model, 0, 2, true, true);
    set_bearing(model, 4, 2, false, true);
    set_force(model, 2, 0, 0.0, 10.0);

    optimize_model(model, 1.0);
    std::cout << "Connected: " << is_connected(model) << std::endl;
    std::cout << "Stable: " << is_mechanically_stable(model) << std::endl;


    return 0;
}