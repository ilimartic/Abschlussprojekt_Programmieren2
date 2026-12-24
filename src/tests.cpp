#include "tests.hpp"
#include "solver.hpp"
#include "optimizer.hpp"
#include "connectivity.hpp"
#include <iostream>
#include <cassert>
#include <cmath>
#include <limits>

void generate_combinations(const std::vector<int>& candidates, int points_to_remove, int start_index,
                           std::vector<int>& selected, std::vector<std::vector<int>>& combinations) {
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

void test_model() {
    MechanicalModel model = create_model(2, 2);

    assert(model.width == 2);
    assert(model.height == 2);
    assert(model.points.size() == 4);
    assert(model.springs.size() == 6);

    // Check mass points
    for (int i = 0; i < model.points.size(); i++) {
        assert(model.points[i].x == i % model.width);
        assert(model.points[i].z == i / model.width);
        assert(model.points[i].active);
    }

    // Check springs
    int diagonal_count = 0;
    int straight_count = 0;

    for (int i = 0; i < model.springs.size(); i++) {
        const Spring& spring = model.springs[i];

        assert(spring.i >= 0 && spring.i < 4);
        assert(spring.j >= 0 && spring.j < 4);
        assert(spring.i != spring.j);

        double dx = model.points[spring.j].x - model.points[spring.i].x;
        double dz = model.points[spring.j].z - model.points[spring.i].z;

        double length = std::sqrt(dx * dx + dz * dz);

        assert(std::abs(spring.k - 1.0 / length) < 1e-8);

        if (dx != 0.0 && dz != 0.0) {
            diagonal_count++;
        } else {
            straight_count++;
        }
    }

    assert(diagonal_count == 2);
    assert(straight_count == 4);

    // Check bearings and forces
    set_bearing(model, 0, 0, true, true);
    set_force(model, 1, 1, 0.0, 10.0);

    assert(model.points[0].fixed_x);
    assert(model.points[0].fixed_z);
    assert(model.points[3].fx == 0.0);
    assert(model.points[3].fz == 10.0);

    // Check invalid positions
    assert(!is_valid_position(model, -1, 0));
    assert(!is_valid_position(model, 2, 0));
    assert(!is_valid_position(model, 0, 2));

    std::cout << "Model test passed." << std::endl;
}

void test_solver() {
    MechanicalModel model = create_model(2, 2);
    const double tolerance = 1e-4;

    // Check unstable model
    assert(!solve_model(model));

    set_bearing(model, 0, 0, true, true);
    set_bearing(model, 1, 0, false, true);
    set_force(model, 1, 1, 0.0, 10.0);

    assert(solve_model(model));

    // Check displacements
    assert(std::abs(model.points[0].ux) < tolerance);
    assert(std::abs(model.points[0].uz) < tolerance);

    assert(std::abs(model.points[1].ux + 1.03553) < tolerance);
    assert(std::abs(model.points[1].uz) < tolerance);

    assert(std::abs(model.points[2].ux + 5.0) < tolerance);
    assert(std::abs(model.points[2].uz + 1.03553) < tolerance);

    assert(std::abs(model.points[3].ux + 6.03553) < tolerance);
    assert(std::abs(model.points[3].uz - 8.96447) < tolerance);

    // Check point energies
    assert(std::abs(model.points[0].energy - 1.29442) < tolerance);
    assert(std::abs(model.points[1].energy - 21.1167) < tolerance);
    assert(std::abs(model.points[2].energy - 1.29442) < tolerance);
    assert(std::abs(model.points[3].energy - 21.1167) < tolerance);

    // Check total energy
    double total_energy = 0.0;

    for (int i = 0; i < model.points.size(); i++) {
        total_energy += model.points[i].energy;
    }

    assert(std::abs(2.0 * total_energy - calculate_compliance(model)) < tolerance);

    // Check inactive mass points
    model.points[2].active = false;

    assert(solve_model(model));

    assert(std::abs(model.points[2].ux) < tolerance);
    assert(std::abs(model.points[2].uz) < tolerance);
    assert(std::abs(model.points[2].energy) < tolerance);

    assert(std::abs(model.points[3].ux + 10.0) < tolerance);
    assert(std::abs(model.points[3].uz - 10.0) < tolerance);

    assert(std::abs(model.points[1].energy - 25.0) < tolerance);
    assert(std::abs(model.points[3].energy - 25.0) < tolerance);

    // Check inactive springs
    for (int i = 0; i < model.springs.size(); i++) {
        const Spring& spring = model.springs[i];

        if (spring.i == 2 || spring.j == 2) {
            assert(std::abs(spring.energy) < tolerance);
        }
    }

    std::cout << "Solver test passed." << std::endl;
}

void test_connectivity() {
    MechanicalModel model = create_model(3, 3);

    // Complete structure
    assert(is_connected(model));

    // Remove center point
    model.points[4].active = false;
    assert(is_connected(model));

    // Separate left and right sides
    model.points[1].active = false;
    model.points[7].active = false;
    assert(!is_connected(model));

    // Remove all points
    for (int i = 0; i < model.points.size(); i++) {
        model.points[i].active = false;
    }

    assert(!is_connected(model));

    std::cout << "Connectivity test passed." << std::endl;
}

void test_stability() {
    MechanicalModel model = create_model(2, 2);

    // No bearings
    assert(!is_mechanically_stable(model));

    // One fixed bearing
    set_bearing(model, 0, 0, true, true);
    assert(!is_mechanically_stable(model));

    // Add movable bearing
    set_bearing(model, 1, 0, false, true);
    assert(is_mechanically_stable(model));

    // Remove one mass point
    model.points[2].active = false;
    assert(is_mechanically_stable(model));

    // Remove movable bearing
    set_bearing(model, 1, 0, false, false);
    assert(!is_mechanically_stable(model));

    std::cout << "Stability test passed." << std::endl;
}

void run_tests() {
    std::cout << "\nRunning basic tests..." << std::endl;

    test_model();
    test_solver();
    test_connectivity();
    test_stability();

    std::cout << "All basic tests passed.\n" << std::endl;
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
    std::cout << "Initial compliance: " << initial_compliance << " J" << std::endl;

    std::vector<int> candidates = get_removal_candidates(model);
    int points_to_remove = calculate_mass(model) - target_mass;
    std::cout << "Removal candidates: " << candidates.size() << std::endl;
    std::cout << "Points to remove: " << points_to_remove << std::endl;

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

    std::cout << "Best compliance: " << best_compliance << " J" << std::endl;

    std::cout << "Best removal combination: ";
    for (int i = 0; i < best_combination.size(); i++) {
        std::cout << best_combination[i] << " ";
    }
    std::cout << std::endl;

    // Compare with greedy optimization
    MechanicalModel greedy_model = model;
    optimize_model(greedy_model, target_mass);

    double greedy_compliance = calculate_compliance(greedy_model);

    std::cout << "Greedy compliance: " << greedy_compliance << " J" << std::endl;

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
    std::cout << "Initial mass: " << initial_mass << " kg" << std::endl;
    std::cout << "Final mass: " << final_mass << " kg" << std::endl;
    std::cout << "Initial compliance: " << initial_compliance << " J" << std::endl;
    std::cout << "Final compliance: " << final_compliance << " J" << std::endl;
    std::cout << "Relative stiffness: " << initial_compliance / final_compliance * 100.0 << " %" << std::endl;

    std::cout << std::boolalpha;
    std::cout << "Connected: " << is_connected(model) << std::endl;
    std::cout << "Stable: " << is_mechanically_stable(model) << std::endl;

    return model;
}