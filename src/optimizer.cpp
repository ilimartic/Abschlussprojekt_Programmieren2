#include "optimizer.hpp"
#include "solver.hpp"
#include "connectivity.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>

double calculate_mass(const MechanicalModel& model) {
    double mass = 0.0;
    for (int i = 0; i < model.points.size(); i++) {
        if (model.points[i].active) {
            mass += 1.0;
        }
    }

    return mass;
}

bool is_removable(const MassPoint& point) {
    return point.active && !point.fixed_x && !point.fixed_z && point.fx == 0.0 && point.fz == 0.0;
}

std::vector<int> get_removal_candidates(const MechanicalModel& model) {
    std::vector<int> candidates;
    for (int i = 0; i < model.points.size(); i++) {
        if (is_removable(model.points[i])) {
            candidates.push_back(i);
        }
    }
    std::sort(candidates.begin(), candidates.end(),
              [&model](int a, int b) { return model.points[a].energy < model.points[b].energy; });
    return candidates;
}

bool try_remove_point(MechanicalModel& model, int index) {
    if (index < 0 || index >= model.points.size() || !is_removable(model.points[index])) {
        return false;
    }
    model.points[index].active = false;
    if (!is_connected(model) || !is_mechanically_stable(model)) {
        model.points[index].active = true;
        return false;
    }

    return true;
}

void optimize_model(MechanicalModel& model, double target_mass) {
    if (!std::isfinite(target_mass) || target_mass < 0.0 || !is_connected(model) || !is_mechanically_stable(model)) {
        return;
    }

    double mass = calculate_mass(model);
    std::cout << "Initial mass: " << mass << "kg" << std::endl;
    std::cout << "Target mass: " << target_mass << "kg" << std::endl;

    while (mass > target_mass) {
        solve_model(model);
        std::vector<int> candidates = get_removal_candidates(model);
        bool removed = false;

        for (int i = 0; i < candidates.size(); i++) {
            if (try_remove_point(model, candidates[i])) {
                removed = true;
                std::cout << "Removed point: " << candidates[i] << std::endl;
                mass = calculate_mass(model);
                std::cout << "Current mass: " << mass << "kg" << std::endl;
                break;
            }
        }
        if (!removed) {
            std::cout << "No further remove possible" << std::endl;
            break;
        }
    }
    solve_model(model);
    std::cout << "Final mass: " << mass << "kg" << std::endl;
}