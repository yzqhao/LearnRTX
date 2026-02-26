#pragma once

#include "Material.h"

class Metal : public Material
{
public:
	Metal(float r, float g, float b, float fuzz = 0.0f) :albedo(r,g,b), fuzz(std::min(fuzz, 1.0f)) {}
	Metal(const Vec3 & specular, float fuzz = 0.0f) :albedo(specular), fuzz(fuzz) {}
	virtual bool scatter(Ray& ray, const HitRecord& rec, Vec3& attenuation, Ray*& scattered) const override
	{
		Vec3 reflected = reflect(normalize(ray.direction()), rec.normal);

		if (fuzz > 0.001f)
			reflected += fuzz * random_in_unit_sphere();

		scattered = new Ray(rec.p, reflected);
		attenuation = albedo;
		return (dot(scattered->direction(), rec.normal) > 0);
	}

	float Fuzz() const { return fuzz; }
protected:
	float fuzz = 0.0f;
	Vec3 albedo;
};