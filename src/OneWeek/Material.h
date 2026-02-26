#pragma once

#include "Hitable.h"

class Material
{
public:
    HitRecord r;
    virtual bool scatter(Ray& ray, const HitRecord& rec, Vec3& attenuation, Ray*& scattered) const = 0;
};