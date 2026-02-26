
#include "Canvas.h"
#include "Ray.h"
#include "Sphere.h"
#include "HitableList.h"
#include "Camera.h"

HittableList world;     //World
Camera* camera = nullptr;

static const int g_sampleCount = 16;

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
        // Camera
        camera = new Camera(Vec2(width, height));
    }
}
void updatebuff(Canvas& canvas)
{
    static Vec2 part = 1.0f / Vec2(canvas.width(), canvas.height());
    init(canvas.width(), canvas.height());

    for (int i = 0; i < canvas.height(); i++)
    {
        for (int j = 0; j < canvas.width(); j++)
        {
            Vec3 color = Vec3(0.0f);
            for (int s = 0; s < g_sampleCount; ++s)
            {
                float u = (j + random()) * part.x;
                float v = (i + random()) * part.y;
                color += rayColor(camera->GenRay(u, v), world);
            }
            color /= g_sampleCount;

            auto ptr = &canvas.renderBuff[(i * canvas.width() + j) * 4];
            ptr[0] = color.r;
            ptr[1] = color.g;
            ptr[2] = color.b;
        }
    }
}