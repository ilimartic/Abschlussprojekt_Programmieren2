#include <Eigen/Dense>
#include <iostream>
#define IGNORE_MISSING_TILES_FOLDER
#include "mcigraph.hpp"

int main() {
    Eigen::Matrix2d K;
    K << 1.0, 2.0,
        3.0, 4.0;

    std::cout << K << std::endl;

    while (running()) {
        begin_drawing();
        draw_rect(20, 50, 300, 80, false, 10, 200, 100);
        end_drawing();
    }
    return 0;
}