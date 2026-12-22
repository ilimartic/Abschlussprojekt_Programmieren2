#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include "model.hpp"
#include "solver.hpp"
#include "connectivity.hpp"


int main() {
    MechanicalModel model = create_model(3, 3);

    std::cout << "all points active\t" << is_connected(model) << std::endl;

    model.points[4].active = false;
    std::cout << "deactivated center\t" << is_connected(model) << std::endl;

    model.points[1].active = false;
    model.points[7].active = false;
    std::cout << "deactivate mid col\t" << is_connected(model) << std::endl;

    return 0;
}