#pragma once

#include <glm/glm.hpp>
#include <random>
#include <memory>

typedef glm::vec2 Vec2;
typedef glm::vec3 Vec3;

inline float random()
{
    static std::uniform_real_distribution<float> distribution(0.0, 1.0);
    static std::mt19937 generator;
    return (float)distribution(generator);
}

inline float random(float min, float max)
{
    return min + (max - min) * random();
}

inline Vec3 randomVec3()
{
    return Vec3(random(), random(), random());
}

inline Vec3 randomVec3(float min, float max)
{
    return Vec3(random(min, max), random(min, max), random(min, max));
}

inline float length_2(const Vec3& pos)
{
    return pos.x * pos.x + pos.y * pos.y + pos.z * pos.z;
}

inline Vec3 random_in_unit_sphere()
{
    while (true)
    {
        Vec3 p = randomVec3(-1.0f, 1.0f);
        p = glm::normalize(p);
        if (length_2(p) < 0.0001f)
            continue;
        return p;
    }
}

inline Vec3 random_in_hemisphere(const Vec3& normal)
{
    Vec3 in_unit_sphere = random_in_unit_sphere();
    if (dot(in_unit_sphere, normal) > 0.0) // In the same hemisphere as the normal
        return in_unit_sphere;
    else
        return -in_unit_sphere;
}

inline Vec3 random_in_unit_disk()
{
    while (true)
    {
        Vec3 p = Vec3(random(-1.0f, 1.0f), random(-1.0f, 1.0f), 0.0f);
        if (length_2(p) > 1.0f) continue;
        return p;
    }
}


inline bool near_zero(const Vec3& e)
{
    return (fabs(e[0]) < FLT_EPSILON) && (fabs(e[1]) < FLT_EPSILON) && (fabs(e[2]) < FLT_EPSILON);
}

inline Vec3 reflect(const Vec3& v, const Vec3& n)
{
    return v - 2 * dot(v, n) * n;
}

inline Vec3 refract(const Vec3& uv, const Vec3& n, float refraction_ratio)
{
    float cos_theta = std::min(dot(-uv, n), 1.0f);
    Vec3 r_out_perp = refraction_ratio * (uv + cos_theta * n);
    float length_squared = length_2(r_out_perp);
    Vec3 r_out_parallel = -sqrt(fabs(1.0f - length_squared)) * n;
    return r_out_perp + r_out_parallel;
}

inline float schlick(float cosine, float ref_idx)
{
    float r0 = (1.0f - ref_idx) / (1.0f + ref_idx);
    r0 = r0 * r0;
    return r0 + (1.0f - r0) * (float)pow((1.0f - cosine), 5);
}