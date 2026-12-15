#pragma once

#include <string>
#include "vec3.h"

// Simple struct to store information about a celestial body
struct Body {
    std::string name;
    double mass;
    Vec3 pos;
    Vec3 vel;
    Vec3 acc = Vec3{0.0, 0.0, 0.0};
};