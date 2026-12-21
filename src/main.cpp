#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"
#include "model.hpp"
#include "solver.hpp"


int main() {
    MechanicalModel model = create_model(2, 2);

    for (int i = 0; i < model.springs.size(); i++) {
        Spring spring = model.springs[i];

        ComputeMatrix Ko = local_stiffness_matrix(model, spring);
        
        std::cout << "Spring: " << spring.i << " - " << spring.j << std::endl;
        std::cout << Ko << std::endl << std::endl;
    }
 
 
    return 0;
}