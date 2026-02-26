#pragma once

#include "Material.h"
#include "Hitable.h"

class Sphere : public Hitable
{
public:
    Sphere(const Vec3& center, float radius, std::shared_ptr<Material> material = nullptr) 
        : center(center), radius(radius), material(material) {}
    virtual bool hit(const Ray& ray, float t_min, float t_max, HitRecord& rec) const override
    {
        Vec3 oc = ray.origin() - center;
        auto dir = ray.direction();
        auto a = dot(dir, dir);
        auto half_b = dot(oc, dir);
        auto c = dot(oc, oc) - radius * radius;
        auto discriminant = half_b * half_b - a * c;

        if (discriminant < 0) return false;
        auto sqrtd = sqrt(discriminant);
        // Find the nearest root that lies in the acceptable range.
        auto root = (-half_b - sqrtd) / a;
        if (root < t_min || t_max < root) {
            root = (-half_b + sqrtd) / a;
            if (root < t_min || t_max < root)
                return false;
        }

        rec.t = root;
        rec.p = ray.at(rec.t);
        auto outward_normal = (rec.p - center) / radius;
        rec.setFaceNormal(ray, outward_normal);
        rec.material = material;

        return true;
    }

    Vec3& Center() { return center; }
    const Vec3& Center() const { return center; }
    float Radius() { return radius; }
protected:
    Vec3 center = Vec3(0.0f);
    float radius = 1.0f;
    std::shared_ptr<Material> material = nullptr;
};