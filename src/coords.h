#ifndef COORDS_H
#define COORDS_H
#include "perturb/perturb.hpp"

double theta_gst(perturb::JulianDate jd);

perturb::Vec3 teme_to_ecef(perturb::Vec3 position_teme, double theta_gst);







#endif