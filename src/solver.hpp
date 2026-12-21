#ifndef SOLVER_HPP
#define SOLVER_HPP

#include "model.hpp"
#include <Eigen/Dense>

using ComputeMatrix = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic, Eigen::RowMajor>;
using ComputeVector = Eigen::VectorXd;

ComputeMatrix kronecker_prod(ComputeMatrix& K, ComputeMatrix& O);
ComputeMatrix spring_stiffness_matrix(double k);
ComputeMatrix orientation_matrix(const MassPoint& point_i, const MassPoint& point_j);
ComputeMatrix local_stiffness_matrix(const MechanicalModel& model, const Spring& spring);
#endif