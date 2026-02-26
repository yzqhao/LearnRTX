
#include "GlobalMain.h"
#include "Metal.h"
#include "Lambertian.h"
#include "Dielectric.h"

void init(const Vec2& view)
{
    static bool init = true;
    if (init)
    {
        init = false;

        Vec3 lookfrom(3.0f, 3.0f, 2.0f);
        Vec3 lookat(0.0f, 0.0f, -1.0f);
        Vec3 vup(0.0f, 1.0f, 0.0f);
        float aspect_ratio = 1.0f * view.x / view.y;
        auto dist_to_focus = length(lookfrom - lookat);
        auto aperture = 2.0f;

        g_camera = new LensCamera(lookfrom, lookat, vup,
            20.0f, aspect_ratio, aperture, dist_to_focus);

        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(-1.1f, 0.0f, -1.0f), 0.5f, std::shared_ptr<Material>(new Metal(0.98f, 0.839f, 0.35f, 0.05f)))));
        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(0.0f, 0.0f, -1.0f), 0.5f, std::shared_ptr<Material>(new Lambertian(0.1f, 0.2f, 0.5f)))));
        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(1.1f, 0.0f, -1.0f), 0.5f, std::shared_ptr<Material>(new Dielectric(1.5f)))));
        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(1.1f, 0.0f, -1.0f), -0.495f, std::shared_ptr<Material>(new Dielectric(1.5f)))));
        g_world.add(std::shared_ptr<Hitable>(new Sphere(Vec3(0.0f, -100.5f, -1.0f), 100.0f, std::shared_ptr<Material>(new Lambertian(0.8f, 0.8f, 0.0f)))));
    }
}