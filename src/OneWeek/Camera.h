#pragma once

#include "Defines.h"

class Camera
{
public:
    Camera() {}
    Camera(const Vec2& view)
    {
        auto aspect_ratio = 1.0 * view.x / view.y;
        auto viewport_height = 2.0f;
        auto viewport_width = aspect_ratio * viewport_height;
        auto focal_length = 1.0f;

        origin = Vec3(0.0f);
        horizontal = Vec3(viewport_width, 0.0f, 0.0f);
        vertical = Vec3(0.0f, viewport_height, 0.0f);
        lower_left_corner = origin - horizontal / 2.0f - vertical / 2.0f - Vec3(0.0f, 0.0f, focal_length);
    }

    Camera(const Vec3& lookfrom, const Vec3& lookat, const Vec3& vup,
        float vfov, float aspect_ratio)
    {
        float theta = degrees_to_radians(vfov);
        float h = tan(theta / 2.0f);
        float viewport_height = 2.0f * h;
        float viewport_width = aspect_ratio * viewport_height;

        auto w = normalize(lookfrom - lookat);
        auto u = normalize(cross(vup, w));
        auto v = cross(w, u);

        origin = lookfrom;
        horizontal = viewport_width * u;
        vertical = viewport_height * v;
        lower_left_corner = origin - horizontal / 2.0f - vertical / 2.0f - w;
    }

    virtual Ray GenRay(float u, float v) const
    {
        return Ray(origin, lower_left_corner + u * horizontal + v * vertical - origin);
    }

protected:

    inline float degrees_to_radians(float vfov)
    {
        const float pi = float(3.141592653589793);
        return vfov * pi / (float)180.0f;
    }

    Vec3 origin;
    Vec3 lower_left_corner;
    Vec3 horizontal;
    Vec3 vertical;
};

class LensCamera : public Camera
{
public:

    LensCamera(const Vec3& lookfrom, const Vec3& lookat, const Vec3& vup,
        float vfov, float aspect_ratio, float aperture, float focus_dist) : Camera()
    {
        float theta = degrees_to_radians(vfov);
        float h = tan(theta / 2.0f);
        float viewport_height = 2.0f * h;
        float viewport_width = aspect_ratio * viewport_height;

        w = normalize(lookfrom - lookat);
        u = normalize(cross(vup, w));
        v = cross(w, u);

        origin = lookfrom;
        horizontal = focus_dist * viewport_width * u;
        vertical = focus_dist * viewport_height * v;
        lower_left_corner = origin - horizontal / 2.0f - vertical / 2.0f - focus_dist * w;
        lens_radius = aperture / 2.0f;
    }

    virtual Ray GenRay(float s, float t) const
    {
        Vec3 rd = lens_radius * random_in_unit_disk();
        Vec3 offset = u * rd.x + v * rd.y;
        return Ray(origin + offset, lower_left_corner + s * horizontal + t * vertical - origin - offset);
    }

protected:

    Vec3 u, v, w;
    float lens_radius;
};
