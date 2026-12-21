#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include "model.hpp"

int main() {
    MechanicalModel model = create_model(4, 3);

    std::cout << "Mass points: " << model.points.size() << std::endl;
    std::cout << "Springs: " << model.springs.size() << std::endl;
}