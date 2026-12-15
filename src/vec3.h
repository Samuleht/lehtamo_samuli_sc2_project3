#pragma once

#include <cmath>

// 3D vector struct with basic operations
struct Vec3 {
    double x=0.0;
    double y=0.0;
    double z=0.0;
    
    Vec3& operator+=(const Vec3& v){
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
    Vec3& operator-=(const Vec3& v){
        x -= v.x;
        y -= v.y;
        z -= v.z;
        return *this;
    }
    Vec3& operator*=(double s){
        x *= s;
        y *= s;
        z *= s;
        return *this;
    }
    
    double magnitude() const {
        return std::sqrt(x*x + y*y + z*z);
    }
};