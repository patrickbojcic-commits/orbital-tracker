#include "coords.h"

double theta_gst(perturb::JulianDate jd) {
    // Implementation for calculating theta_gst
    jd.normalize();
    return perturb::sgp4::gstime_SGP4(jd.jd + jd.jd_frac);
}



perturb::Vec3 teme_to_ecef(perturb::Vec3 position_teme, double theta) {
    // Implementation for converting TEME to ECEF
    //to do

    double x = position_teme[0];
    double y = position_teme[1];
    double z = position_teme[2];

    double new_x = 0.0;
    double new_y = 0.0;
    double new_z = z;

    theta = -theta; // Negate theta for the rotation

    new_x = x * cos(theta) - y * sin(theta);
    new_y = x * sin(theta) + y * cos(theta);

    return perturb::Vec3{new_x, new_y, new_z};
}