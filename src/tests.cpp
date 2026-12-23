#include "tests.hpp"
#include "model.hpp"
#include "solver.hpp"
#include "optimizer.hpp"
#include "connectivity.hpp"
#include <iostream>

void generate_combinations(const std::vector<int>& candidates, int points_to_remove, int start_index, std::vector<int>& selected, std::vector<std::vector<int>>& combinations) {
    if (selected.size() == points_to_remove) {
        combinations.push_back(selected);
        return;
    }

    for (int i = start_index; i < candidates.size(); i++) {
        selected.push_back(candidates[i]);
        generate_combinations(candidates, points_to_remove, i + 1, selected, combinations);
        selected.pop_back();
    }
}

void test_optimizer() {
    MechanicalModel model = create_model(5, 3);
    std::vector<std::vector<int>> combinations;

    set_bearing(model, 0, 2, true, true);
    set_bearing(model, 4, 2, false, true);
    set_force(model, 2, 0, 0.0, 10.0);
    
    solve_model(model);
    const double target_mass = 10.0;
    double initial_compliance = calculate_compliance(model);
    std::cout << "Initial compliance: " << initial_compliance << std::endl;

    std::vector<int> candidates = get_removal_candidates(model);
    int points_to_remove = calculate_mass(model) - target_mass;
    std::cout << "Removal candidates: " << candidates.size() << std::endl;
    std::cout << "Points to remove " << points_to_remove << std::endl;

    std::vector<int> selected;
    generate_combinations(candidates, points_to_remove, 0, selected, combinations);
    std::cout << "Total combinations: " << combinations.size() << std::endl;


    double best_compliance = std::numeric_limits<double>::infinity();
    std::vector<int> best_combination;
    int valid_count = 0;

    for (int i = 0; i < combinations.size(); i++) {
        MechanicalModel test_model = model;

        for (int j = 0; j < combinations[i].size(); j++) {
            test_model.points[combinations[i][j]].active = false;
        }

        if (!is_connected(test_model) || !is_mechanically_stable(test_model)) {
            continue;
        }

        solve_model(test_model);
        double compliance = calculate_compliance(test_model);

        if (!std::isfinite(compliance)) {
            continue;
        }

        valid_count++;

        if (compliance < best_compliance) {
            best_compliance = compliance;
            best_combination = combinations[i];
        }
    }

    std::cout << "Valid combinations: " << valid_count << std::endl;

    if (valid_count == 0) {
        std::cout << "No valid combination found." << std::endl;
        return;
    }

    std::cout << "Best compliance: " << best_compliance << std::endl;

    std::cout << "Best removal combination: ";
    for (int i = 0; i < best_combination.size(); i++) {
        std::cout << best_combination[i] << " ";
    }
    std::cout << std::endl;

    // Compare with greedy optimization
    MechanicalModel greedy_model = model;
    optimize_model(greedy_model, target_mass);

    double greedy_compliance = calculate_compliance(greedy_model);

    std::cout << "Greedy compliance: " << greedy_compliance << std::endl;

    if (calculate_mass(greedy_model) == target_mass && best_compliance > 0.0) {
        double deviation = (greedy_compliance / best_compliance - 1.0) * 100.0;
        std::cout << "Deviation from optimum: " << deviation << " %" << std::endl;
    } else {
        std::cout << "Direct comparison not possible." << std::endl;
    }
}



MechanicalModel test_mbb(MechanicalModel& initial_model) {
    const int width = 31;
    const int height = 8;

    MechanicalModel model = create_model(width, height);

    set_bearing(model, width - 1, height - 1, true, true);
    set_bearing(model, 0, height - 1, false, true);
    set_force(model, width / 2, 0, 0.0, 1.0);

    solve_model(model);
    initial_model = model;
    double initial_mass = calculate_mass(model);
    double initial_compliance = calculate_compliance(model);
    double target_mass = initial_mass * 0.5;

    optimize_model(model, target_mass);

    double final_mass = calculate_mass(model);
    double final_compliance = calculate_compliance(model);

    std::cout << "\nMBB benchmark results:" << std::endl;
    std::cout << "Initial mass: " << initial_mass << "kg" << std::endl;
    std::cout << "Final mass: " << final_mass << "kg" << std::endl;
    std::cout << "Initial compliance: " << initial_compliance << std::endl;
    std::cout << "Final compliance: " << final_compliance << std::endl;
    std::cout << "Relative stiffness: " << initial_compliance / final_compliance * 100.0 << "%" << std::endl;

    std::cout << std::boolalpha;
    std::cout << "Connected: " << is_connected(model) << std::endl;
    std::cout << "Stable: " << is_mechanically_stable(model) << std::endl;

    return model;
}
