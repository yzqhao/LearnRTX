#pragma once

#include "Canvas.h"
#include "Ray.h"
#include "Sphere.h"
#include "HitableList.h"
#include "Camera.h"


HittableList g_world;     //World
Camera* g_camera = nullptr;

void init(const Vec2& view);

Vec3 rayColor(Ray ray, HittableList& world, int depth = 30)
{
    if (depth <= 0)
        return Vec3(0.0f);

    HitRecord rec;
    if (world.hit(ray, 0.001f, std::numeric_limits<double>::infinity(), rec))
    {
        Ray* scattered = nullptr;
        Vec3 attenuation;
        if (rec.material->scatter(ray, rec, attenuation, scattered))
            return attenuation * rayColor(*scattered, world, depth - 1);
        return Vec3(0.0f);
    }

    auto t = 0.5f * (normalize(ray.direction()).y + 1.0f);
    Vec3 white = Vec3(1.0f, 1.0f, 1.0f);
    Vec3 blue = Vec3(0.5f, 0.7f, 1.0f);
    return (1.0f - t) * white + t * blue;
}

void updatebuff(Canvas& canvas)
{
    static Vec2 part = 1.0f / Vec2(canvas.width(), canvas.height());
    init(Vec2(canvas.width(), canvas.height()));

    for (int i = 0; i < canvas.height(); i++)
    {
        for (int j = 0; j < canvas.width(); j++)
        {
            Vec3 color = Vec3(0.0f);
            for (int s = 0; s < canvas.getSampleCount(); ++s)
            {
                float u = (j + random()) * part.x;
                float v = (i + random()) * part.y;
                color += rayColor(g_camera->GenRay(u, v), g_world, canvas.getMaxDepth());
            }
            color /= canvas.getSampleCount();

            auto ptr = &canvas.renderBuff[(i * canvas.width() + j) * 4];
            ptr[0] = color.r;
            ptr[1] = color.g;
            ptr[2] = color.b;
        }
    }
}