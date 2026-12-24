#ifndef MODEL_HPP
#define MODEL_HPP
#include <vector>

struct MassPoint {
    double x = 0.0;  // position [m]
    double z = 0.0;  // position [m]
    double ux = 0.0; // displacement [m]
    double uz = 0.0; // displacement [m]
    double fx = 0.0; // force [N]
    double fz = 0.0; // force [N]
    bool fixed_x = false;
    bool fixed_z = false;
    bool active = true;
    double energy = 0.0; // strain energy [J]
};

struct Spring {
    int i = 0;           // first mass point index
    int j = 1;           // second mass point index
    double k = 0.0;      // spring stiffness [N/m]
    double energy = 0.0; // strain energy [J]
};

struct MechanicalModel {
    int width = 0;  // number of mass points in x-directions
    int height = 0; // number of mass points in z-directions
    std::vector<MassPoint> points;
    std::vector<Spring> springs;
};

MechanicalModel create_model(int width, int height);
int set_bearing(MechanicalModel& model, int x, int z, bool fixed_x, bool fixed_z);
int set_force(MechanicalModel& model, int x, int z, double fx, double fz);
bool is_valid_position(const MechanicalModel& model, int x, int z);
#endif