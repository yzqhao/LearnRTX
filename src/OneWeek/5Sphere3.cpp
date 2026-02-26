
#include "Canvas.h"
#include "Ray.h"
#include "Sphere.h"
#include "HitableList.h"

HittableList world;     //World

Vec3 rayColor(Ray ray, HittableList& world)
{
    HitRecord rec;
    if (world.hit(ray, 0.001f, std::numeric_limits<double>::infinity(), rec))
        return 0.5f * (rec.normal + Vec3(1.0f));

    auto t = 0.5f * (normalize(ray.direction()).y + 1.0f);
    Vec3 white = Vec3(1.0f, 1.0f, 1.0f);
    Vec3 blue = Vec3(0.5f, 0.7f, 1.0f);
    return (1.0f - t) * white + t * blue;
}

void init(int width, int height)
{
    static bool init = true;
    if (init)
    {
        init = false;
        world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(0.0f, 0.0f, -1.0f), 0.5f)));
        world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(0.0f, -100.5f, -1.0f), 100.0f)));
    }
}

void updatebuff(Canvas& canvas)
{
    // Camera
    const auto aspect_ratio = 1.0f * canvas.width() / canvas.height();
    auto viewport_height = 2.0f;
    auto viewport_width = aspect_ratio * viewport_height;
    auto focal_length = 1.0f;

    auto origin = Vec3(0.0f, 0.0f, 0.0f);
    auto horizontal = Vec3(viewport_width, 0.0f, 0.0f);
    auto vertical = Vec3(0, viewport_height, 0.0f);
    auto lower_left_corner = origin - horizontal / 2.0f - vertical / 2.0f - Vec3(0.0f, 0.0f, focal_length);

    static Vec2 part = 1.0f / Vec2(canvas.width(), canvas.height());
    init(canvas.width(), canvas.height());
    
    for (int i = 0; i < canvas.height(); i++)
    {
        for (int j = 0; j < canvas.width(); j++)
        {
            float u = (j + random()) * part.x;
            float v = (i + random()) * part.y;
            Vec3 color = rayColor(Ray(origin, lower_left_corner + u * horizontal + v * vertical - origin), world);
            auto ptr = &canvas.renderBuff[(i * canvas.width() + j) * 4];
            ptr[0] = color.r;
            ptr[1] = color.g;
            ptr[2] = color.b;
        }
    }
}