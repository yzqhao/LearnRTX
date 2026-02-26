#pragma once

#include "Material.h"

class Dielectric : public Material
{
public:
	Dielectric(float refract, float r = 1.0f, float g = 1.0f, float b = 1.0f, float fuzz = 0.0f)
        :refract(refract), albedo(r,g,b), fuzz(glm::min(fuzz, 1.0f)) {}
    Dielectric(float refract, const Vec3& specular, float fuzz = 0.0) :refract(refract), albedo(specular), fuzz(fuzz) {}
	virtual bool scatter(Ray& ray, const HitRecord& rec, Vec3& attenuation, Ray*& scattered) const override
    {
        attenuation = albedo;
        float refraction_ratio = rec.front_face ? (1.0f / refract) : refract;

        Vec3 unit_direction = normalize(ray.direction());
        float cos_theta = fmin(dot(-unit_direction, rec.normal), 1.0f);
        float sin_theta = sqrt(1.0f - cos_theta * cos_theta);

        bool cannot_refract = refraction_ratio * sin_theta > 1.0f || random() < schlick(cos_theta, refraction_ratio);
        Vec3 refracted;
        if (cannot_refract)
            refracted = reflect(unit_direction, rec.normal);
        else
            refracted = glm::refract(unit_direction, rec.normal, refraction_ratio);
        if (fuzz > 0.001f)
            refracted += fuzz * random_in_unit_sphere();

        scattered = new Ray(rec.p, refracted);
        return true;
    }

    float Fuzz() const { return fuzz; }
	protected:
		float fuzz = 0.0;
		float refract = 1.0;
		Vec3 albedo = Vec3(1.0);
};