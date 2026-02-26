#pragma once

#include "Defines.h"

class Ray
{
public:
    Ray(const Vec3& origin, const Vec3& dir) : orig(origin), dir(dir) {}

    inline Vec3 origin() const { return orig; }
    inline Vec3 direction() const { return dir; }
    inline Vec3 at(float t) const { return orig + t * dir; }
private:
    Vec3 orig;
    Vec3 dir;
};