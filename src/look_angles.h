#ifndef LOOK_ANGLES_H
#define LOOK_ANGLES_H

#include "perturb/perturb.hpp"

struct EnuBasis {
    perturb::Vec3 up;
    perturb::Vec3 east;
    perturb::Vec3 north;
};

struct GroundStation {
    double lat;                     // radians
    double lon;                     // radians
    double alt;                     // km above Earth's mean radius
    perturb::Vec3 position_ecef;    // cached, computed once at construction
    EnuBasis basis;
};



struct LookAngles {
    double azimuth;      // radians, [0, 2*pi)
    double elevation;    // radians, [-pi/2, pi/2]
};

GroundStation make_ground_station(double lat, double lon, double alt);

EnuBasis enu_vectors(double lat, double lon);

LookAngles look_angles_from_range(perturb::Vec3 range_ecef, const EnuBasis& basis);

LookAngles compute_look_angles(perturb::Vec3 sat_position_ecef, const GroundStation& station);

#endif