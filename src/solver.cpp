#include "solver.hpp"
#include <cmath>

ComputeMatrix kronecker_prod(const ComputeMatrix& K, const ComputeMatrix& O) {
    ComputeMatrix result(2 * K.rows(), 2 * K.cols());

    for (Eigen::Index i = 0; i < K.rows(); ++i) {
        for (Eigen::Index j = 0; j < K.cols(); ++j) {
            result.block<2, 2>(2 * i, 2 * j) = K(i, j) * O;
        }
    }

    return result;
}

ComputeMatrix spring_stiffness_matrix(double k) {
    ComputeMatrix K(2, 2);
    K << k, -k, -k, k;

    return K;
}

ComputeMatrix orientation_matrix(const MassPoint& point_i, const MassPoint& point_j) {
    double dx = point_j.x - point_i.x;
    double dz = point_j.z - point_i.z;
    double l = std::sqrt(dx * dx + dz * dz);
    double nx = dx / l;
    double nz = dz / l;
    ComputeMatrix O(2, 2);
    O << nx * nx, nx * nz, nx * nz, nz * nz;

    return O;
}

ComputeMatrix local_stiffness_matrix(const MechanicalModel& model, const Spring& spring) {
    ComputeMatrix K = spring_stiffness_matrix(spring.k);
    ComputeMatrix O = orientation_matrix(model.points[spring.i], model.points[spring.j]);
    ComputeMatrix Ko = kronecker_prod(K, O);

    return Ko;
}

ComputeMatrix global_stiffness_matrix(const MechanicalModel& model) {
    int n = model.points.size();
    int dof = 2 * n;
    ComputeMatrix Kg = ComputeMatrix::Zero(dof, dof);

    for (int i = 0; i < model.springs.size(); i++) {
        const Spring& spring = model.springs[i];
        if (!model.points[spring.i].active || !model.points[spring.j].active) {
            continue;
        }
        ComputeMatrix Ko = local_stiffness_matrix(model, spring);

        int indices[4] = {2 * spring.i, 2 * spring.i + 1, 2 * spring.j, 2 * spring.j + 1};

        for (int row = 0; row < 4; row++) {
            for (int col = 0; col < 4; col++) {
                Kg(indices[row], indices[col]) += Ko(row, col);
            }
        }
    }

    return Kg;
}

ComputeVector global_force_vector(const MechanicalModel& model) {
    int n = model.points.size();
    int dof = 2 * n;
    ComputeVector F = ComputeVector::Zero(dof);

    for (int i = 0; i < n; i++) {
        if (!model.points[i].active) {
            continue;
        }
        F[2 * i] = model.points[i].fx;
        F[2 * i + 1] = model.points[i].fz;
    }

    return F;
}

void apply_boundary_conditions(const MechanicalModel& model, ComputeMatrix& Kg, ComputeVector& F) {
    for (int i = 0; i < model.points.size(); i++) {
        if (model.points[i].fixed_x || !model.points[i].active) {
            Kg.row(2 * i).setZero();
            Kg.col(2 * i).setZero();
            Kg(2 * i, 2 * i) = 1.0;
            F[2 * i] = 0;
        }
        if (model.points[i].fixed_z || !model.points[i].active) {
            Kg.row(2 * i + 1).setZero();
            Kg.col(2 * i + 1).setZero();
            Kg(2 * i + 1, 2 * i + 1) = 1.0;
            F[2 * i + 1] = 0;
        }
    }
}

ComputeVector solve_displacements(const ComputeMatrix& Kg, const ComputeVector& F) {
    ComputeVector u = Kg.ldlt().solve(F);

    return u;
}

void update_displacements(MechanicalModel& model, const ComputeVector& U) {
    for (int i = 0; i < model.points.size(); i++) {
        model.points[i].ux = U[2 * i];
        model.points[i].uz = U[2 * i + 1];
    }
}

void calculate_spring_energies(MechanicalModel& model) {
    for (int i = 0; i < model.springs.size(); i++) {
        Spring& spring = model.springs[i];

        if (!model.points[spring.i].active || !model.points[spring.j].active) {
            spring.energy = 0.0;
            continue;
        }
        const MassPoint& point_i = model.points[spring.i];
        const MassPoint& point_j = model.points[spring.j];

        ComputeVector u(4);
        u << point_i.ux, point_i.uz, point_j.ux, point_j.uz;

        ComputeMatrix Ko = local_stiffness_matrix(model, spring);

        spring.energy = (0.5 * u.transpose() * Ko * u)(0, 0);
    }
}

void calculate_point_energies(MechanicalModel& model) {
    for (int i = 0; i < model.points.size(); i++) {
        model.points[i].energy = 0.0;
    }
    for (int i = 0; i < model.springs.size(); i++) {
        const Spring& spring = model.springs[i];

        MassPoint& point_i = model.points[spring.i];
        MassPoint& point_j = model.points[spring.j];

        if (!point_i.active || !point_j.active) {
            continue;
        }

        point_i.energy += 0.5 * spring.energy;
        point_j.energy += 0.5 * spring.energy;
    }
}

bool solve_model(MechanicalModel& model) {
    if (!is_mechanically_stable(model)) {
        return false;
    }
    ComputeMatrix Kg = global_stiffness_matrix(model);
    ComputeVector F = global_force_vector(model);

    apply_boundary_conditions(model, Kg, F);

    ComputeVector U = solve_displacements(Kg, F);

    if (!U.allFinite()) {
        return false;
    }
    update_displacements(model, U);

    calculate_spring_energies(model);
    calculate_point_energies(model);

    return true;
}

bool is_mechanically_stable(const MechanicalModel& model) {
    ComputeMatrix Kg = global_stiffness_matrix(model);
    ComputeVector F = global_force_vector(model);
    apply_boundary_conditions(model, Kg, F);

    Eigen::LDLT<ComputeMatrix> ldlt(Kg);
    if (ldlt.info() != Eigen::Success || !ldlt.isPositive()) {
        return false;
    }
    ComputeVector D = ldlt.vectorD();

    const double tolerance = 1e-8;
    for (int i = 0; i < D.size(); i++) {
        if (!std::isfinite(D[i]) || D[i] <= tolerance) {
            return false;
        }
    }
    return true;
}

double calculate_compliance(const MechanicalModel& model) {
    double compliance = 0.0;
    for (int i = 0; i < model.points.size(); i++) {
        if (!model.points[i].active) {
            continue;
        }
        compliance += model.points[i].fx * model.points[i].ux + model.points[i].fz * model.points[i].uz;
    }

    return compliance;
}