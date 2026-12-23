#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include "model.hpp"
#include "solver.hpp"
#include "connectivity.hpp"


int main() {
    MechanicalModel model = create_model(2, 2);

    std::cout << std::boolalpha;

    std::cout << "no bearings : " << is_mechanically_stable(model) << std::endl;

    set_bearing(model, 0, 0, true, true);
    set_bearing(model, 1, 0, false, true);
    std::cout << "two bearings (should be stable) : " << is_mechanically_stable(model) << std::endl;

    set_bearing(model, 1, 0, false, false);
    model.points[2].active = false;
    std::cout << "one bearing : " << is_mechanically_stable(model) << std::endl;

    return 0;
}