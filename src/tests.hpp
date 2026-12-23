#ifndef TESTS_HPP
#define TESTS_HPP

#include "model.hpp"

void test_model();
void test_solver();
void test_connectivity();
void test_stability();

void test_optimizer();
MechanicalModel test_mbb(MechanicalModel& initial_model);

void run_tests();

#endif