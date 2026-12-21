#include "model.hpp"
#include <cmath>

MechanicalModel create_model(int width, int height) {
    MechanicalModel model;
    model.width = width;
    model.height = height;

    // Generate mass points
    for (int z = 0; z < height; z++) {
        for (int x = 0; x < width; x++) {
            MassPoint point;
            point.x = x;
            point.z = z;

            model.points.push_back(point);
        }
    }


    // Generate springs
    for (int z = 0; z < height; z++) {
        for (int x = 0; x < width; x++) {
            Spring spring;
            spring.i = z * width + x;
            // nach rechts
            if (x < width - 1) {
                spring.j = spring.i + 1;
                spring.k = 1.0;
                model.springs.push_back(spring);
            }
            // nach unten
            if (z < height - 1) {
                spring.j = spring.i + width;
                spring.k = 1.0;
                model.springs.push_back(spring);
            }
            // nach unten links
            if (x > 0 && z < height - 1) {
                spring.j = spring.i + width - 1;
                spring.k = 1.0 / std::sqrt(2.0);
                model.springs.push_back(spring);
            }
            // nach unten rechts
            if (x < width - 1 && z < height - 1) {
                spring.j = spring.i + width + 1;
                spring.k = 1.0 / std::sqrt(2.0);
                model.springs.push_back(spring);
            }
        }
    }
    return model;
}