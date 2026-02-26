#pragma once

#include "Material.h"

//¿ ≤Æ∑¥…‰
class Lambertian : public Material
{
public:
	Lambertian(float r, float g, float b, float fuzz = 0.0f) :albedo(r,g,b), fuzz(std::min(fuzz, 1.0f)) {}
	Lambertian(const Vec3 & specular, float fuzz = 0.0f) :albedo(specular), fuzz(fuzz) {}
	virtual bool scatter(Ray& ray, const HitRecord& rec, Vec3& attenuation, Ray*& scattered) const override
	{
        Vec3 scatter_direction = rec.normal + random_in_unit_sphere();
        // Catch degenerate scatter direction
        if (near_zero(scatter_direction))
            scatter_direction = rec.normal;

        scattered = new Ray(rec.p, scatter_direction);
        attenuation = albedo;

		return true;
	}

	float Fuzz() const { return fuzz; }
protected:
	float fuzz = 0.0f;
	Vec3 albedo;
};