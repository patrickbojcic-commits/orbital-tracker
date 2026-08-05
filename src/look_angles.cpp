#include "look_angles.h"
#include "constants.h"

perturb::Vec3 normalize(perturb::Vec3 v) {
    double magnitude = sqrt(v[0]*v[0] + v[1]*v[1] + v[2]*v[2]);
    return perturb::Vec3{v[0]/magnitude, v[1]/magnitude, v[2]/magnitude};
}

EnuBasis enu_vectors(double lat, double lon) {
    // Compute the ENU basis vectors based on latitude and longitude
    double sin_lat = sin(lat);
    double cos_lat = cos(lat);
    double sin_lon = sin(lon);
    double cos_lon = cos(lon);

    perturb::Vec3 up{cos_lat * cos_lon, cos_lat * sin_lon, sin_lat};
    perturb::Vec3 z{0.0, 0.0, 1.0};
    perturb::Vec3 eastunnormalized{
        -up[1], up[0], 0.0
    };
    perturb::Vec3 east = normalize(eastunnormalized);
    perturb::Vec3 north{
        up[1]*east[2] - up[2]*east[1],
        up[2]*east[0] - up[0]*east[2],
        up[0]*east[1] - up[1]*east[0]
    };

    return EnuBasis{up, east, north};
}

GroundStation make_ground_station(double lat, double lon, double alt) {
    // Compute the ECEF position of the ground station
    EnuBasis basis = enu_vectors(lat, lon);

    double radius = EARTH_RADIUS_KM + alt;

    perturb::Vec3 position_ecef{
        radius * basis.up[0],
        radius * basis.up[1],
        radius * basis.up[2]
    };

    return GroundStation{lat, lon, alt, position_ecef, basis};
}

LookAngles compute_look_angles(perturb::Vec3 sat_position_ecef, const GroundStation& station) {
    // Compute the range vector from the ground station to the satellite
    perturb::Vec3 range_ecef{
        sat_position_ecef[0] - station.position_ecef[0],
        sat_position_ecef[1] - station.position_ecef[1],
        sat_position_ecef[2] - station.position_ecef[2]
    };

    return look_angles_from_range(range_ecef, station.basis);
}

LookAngles look_angles_from_range(perturb::Vec3 range_ecef, const EnuBasis& basis) {
    // Project the range vector onto the ENU basis
    double range_east = range_ecef[0] * basis.east[0] + range_ecef[1] * basis.east[1] + range_ecef[2] * basis.east[2];
    double range_north = range_ecef[0] * basis.north[0] + range_ecef[1] * basis.north[1] + range_ecef[2] * basis.north[2];
    double range_up = range_ecef[0] * basis.up[0] + range_ecef[1] * basis.up[1] + range_ecef[2] * basis.up[2];

    double horizontal_distance = sqrt(range_east * range_east + range_north * range_north);
    double elevation = atan2(range_up, horizontal_distance);
    double azimuth = atan2(range_east, range_north);
    if (azimuth < 0) {
        azimuth += 2 * M_PI; // Ensure azimuth is in [0, 2*pi)
    }

    return LookAngles{azimuth, elevation};
}