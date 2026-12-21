#ifndef MODEL_HPP
#define MODEL_HPP
#include <vector>

struct MassPoint {
    double x = 0.0;
    double z = 0.0;
    double ux = 0.0;
    double uz = 0.0;
    double fx = 0.0;
    double fz = 0.0;
    bool fixed_x = false;
    bool fixed_z = false;
    bool active = true;
    double energy = 0.0;
};

struct Spring {
    int i = 0;
    int j = 1;
    double k = 0.0;
    double energy = 0.0;
};

struct MechanicalModel {
    int width = 0;
    int height = 0;
    std::vector<MassPoint> points;
    std::vector<Spring> springs;

};

MechanicalModel create_model (int width, int height);
int set_bearing(MechanicalModel& model, int x, int z, bool fixed_x, bool fixed_z);
int set_force(MechanicalModel& model, int x, int z, double fx, double fz);
bool is_valid_position(const MechanicalModel& model, int x, int z);
#endif