#ifndef OPTIMIZER_HPP
#define OPTIMIZER_HPP

#include "model.hpp"

double calculate_mass(const MechanicalModel& model);
bool is_removable(const MassPoint& point);
std::vector<int> get_removal_candidates(const MechanicalModel& model);
bool try_remove_point(MechanicalModel& model, int index);
bool optimize_step(MechanicalModel& model);
void optimize_model(MechanicalModel& model, double target_mass);

#endif