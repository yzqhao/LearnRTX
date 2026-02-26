#include "GlobalMain.h"
#include "Metal.h"
#include "Lambertian.h"

void init(const Vec2& view)
{
    static bool init = true;
    if (init)
    {
        init = false;
        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(0.0f, 0.0f, -1.0f), 0.5f)));
        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(0.0f, -100.5f, -1.0f), 100.0f)));

        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(-1.1f, 0.0f, -1.0f), 0.5f, std::shared_ptr<Material>(new Metal(0.98f, 0.839f, 0.35f, 0.05f)))));
        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(0.0f, 0.0f, -1.0f), 0.5f, std::shared_ptr<Material>(new Lambertian(0.7f, 0.3f, 0.3f)))));
        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(1.1f, 0.0f, -1.0f), 0.5f, std::shared_ptr<Material>(new Metal(0.8f, 0.8f, 0.8f, 0.35f)))));
        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(0.0f, -100.5f, -1.0f), 100.0f, std::shared_ptr<Material>(new Lambertian(0.0f, 0.8f, 0.8f)))));
        // Camera
        g_camera = new Camera(view);
    }
}