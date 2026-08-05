#include <cstdio>
#include <cmath>
#include "look_angles.h"

int main() {
    // Test 1: enu_vectors(0,0) sanity check
    EnuBasis basis = enu_vectors(0.0, 0.0);
    printf("up:    (%.6f, %.6f, %.6f)\n", basis.up[0], basis.up[1], basis.up[2]);
    printf("east:  (%.6f, %.6f, %.6f)\n", basis.east[0], basis.east[1], basis.east[2]);
    printf("north: (%.6f, %.6f, %.6f)\n", basis.north[0], basis.north[1], basis.north[2]);

    // Test 2: satellite directly overhead
    GroundStation station = make_ground_station(0.0, 0.0, 0.0);
    perturb::Vec3 sat_overhead{
        station.position_ecef[0] * 2.0,
        station.position_ecef[1] * 2.0,
        station.position_ecef[2] * 2.0
    };
    LookAngles overhead_result = compute_look_angles(sat_overhead, station);
    printf("\nOverhead test: elevation = %.4f deg (expect ~90)\n",
           overhead_result.elevation * 180.0 / M_PI);

 

     // Test 3: satellite due east, on the horizon
    perturb::Vec3 sat_due_east{
        station.position_ecef[0] + basis.east[0] * 1000.0,
        station.position_ecef[1] + basis.east[1] * 1000.0,
        station.position_ecef[2] + basis.east[2] * 1000.0
    };
    LookAngles east_result = compute_look_angles(sat_due_east, station);
    printf("\nDue East test: azimuth = %.4f deg (expect ~90), elevation = %.4f deg (expect ~0)\n",
           east_result.azimuth * 180.0 / M_PI,
           east_result.elevation * 180.0 / M_PI);

    return 0;
}
