#ifndef VISUALIZATION_HPP
#define VISUALIZATION_HPP

#include "model.hpp"

void draw_model(const MechanicalModel& model, double scale = 200.0, double offset_x = 200.0, double offset_z = 200.0,
                double deformation_scale = 0.0);

#endif