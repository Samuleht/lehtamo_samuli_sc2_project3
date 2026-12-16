#pragma once

#include <string>
#include "vec3.h"

// Simple struct to store an object's properties
struct Body {
    std::string name;
    double mass;
    Vec3 pos;
    Vec3 vel;
    Vec3 acc = Vec3{0.0, 0.0, 0.0};
    Vec3 prev_acc = Vec3{0.0, 0.0, 0.0};
};