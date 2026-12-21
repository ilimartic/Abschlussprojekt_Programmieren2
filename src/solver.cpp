#include "solver.hpp"

ComputeMatrix kronecker_prod(ComputeMatrix& K, ComputeMatrix& O) {
    ComputeMatrix result(2 * K.rows(), 2 * K.cols());

    for (Eigen::Index i = 0; i < K.rows(); ++i) {
        for (Eigen::Index j = 0; j < K.cols(); ++j) {
            result.block<2, 2>(2 * i, 2 * j) = K(i, j) * O;
        }
    }

    return result;
}

ComputeMatrix spring_stiffness_matrix(double k) {
    ComputeMatrix K(2,2);
    K << k, -k,
        -k, k;

    return K;
}


ComputeMatrix orientation_matrix(const MassPoint& point_i, const MassPoint& point_j) {
    double dx = point_j.x - point_i.x;
    double dz = point_j.z - point_i.z;
    double l = std::sqrt(dx * dx + dz * dz);
    double nx = dx / l;
    double nz = dz / l;
    ComputeMatrix O(2,2);
    O << nx * nx, nx * nz,
        nx * nz, nz * nz;
    
    return O;
}


ComputeMatrix local_stiffness_matrix(const MechanicalModel& model, const Spring& spring) {
    ComputeMatrix K = spring_stiffness_matrix(spring.k);
    ComputeMatrix O = orientation_matrix(model.points[spring.i], model.points[spring.j]);
    ComputeMatrix Ko = kronecker_prod(K, O);

    return Ko;
}