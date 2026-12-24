#ifndef SOLVER_HPP
#define SOLVER_HPP

#include "model.hpp"
#include <Eigen/Dense>

using ComputeMatrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
using ComputeVector = Eigen::VectorXd;

ComputeMatrix kronecker_prod(const ComputeMatrix& K, const ComputeMatrix& O);
ComputeMatrix spring_stiffness_matrix(double k);
ComputeMatrix orientation_matrix(const MassPoint& point_i, const MassPoint& point_j);
ComputeMatrix local_stiffness_matrix(const MechanicalModel& model, const Spring& spring);
ComputeMatrix global_stiffness_matrix(const MechanicalModel& model);
ComputeVector global_force_vector(const MechanicalModel& model);
void apply_boundary_conditions(const MechanicalModel& model, ComputeMatrix& Kg, ComputeVector& F);
ComputeVector solve_displacements(const ComputeMatrix& Kg, const ComputeVector& F);
void update_displacements(MechanicalModel& model, const ComputeVector& U);
void calculate_spring_energies(MechanicalModel& model);
void calculate_point_energies(MechanicalModel& model);
bool solve_model(MechanicalModel& model);

bool is_mechanically_stable(const MechanicalModel& model);

double calculate_compliance(const MechanicalModel& model);
#endif