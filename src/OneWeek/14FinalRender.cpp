
#include "GlobalMain.h"
#include "Metal.h"
#include "Lambertian.h"
#include "Dielectric.h"


HittableList creatWorld()
{
    HittableList world;
    for (int a = -11; a < 11; a++)
    {
        for (int b = -11; b < 11; b++)
        {
            auto choose_mat = random();
            Vec3 center(a + 0.9f * random(), 0.2f, b + 0.9f * random());

            if ((center - Vec3(4.0f, 0.2f, 0.0f)).length() > 0.9f)
            {
                if (choose_mat < 0.55f) {
                    // diffuse
                    auto diffuse = std::shared_ptr<Material>(new Lambertian(randomVec3(0.0f, 1.0f)));
                    world.add(std::shared_ptr<Sphere>(new Sphere(center, 0.2f, diffuse)));
                }
                else if (choose_mat < 0.9f) {
                    // metal
                    auto metal = std::shared_ptr<Material>(new Metal((Vec3(1.0f) + random_in_unit_sphere()) * 0.5f, random() * 0.5f));
                    world.add(std::shared_ptr<Sphere>(new Sphere(center, 0.2f, metal)));
                }
                else {
                    // glass
                    auto  glass = std::shared_ptr<Material>(new Dielectric(1.5f + random(-1.0f, 1.0f), (Vec3(1.0f) + random_in_unit_sphere()) * 0.5f));
                    world.add(std::shared_ptr<Sphere>(new Sphere(center, 0.2f, glass)));
                }
            }
        }
    }
    world.add(std::shared_ptr<Sphere>(new Sphere(Vec3(6.0f, 1.0f, 0.0f), 1.0f, std::shared_ptr<Material>(new Metal(0.7f, 0.6f, 0.5f)))));
    world.add(std::shared_ptr<Sphere>(new Sphere(Vec3(2.0f, 1.0f, 0.0f), 1.0f, std::shared_ptr<Material>(new Dielectric(1.5f, 0.98f, 0.98f, 0.98f)))));
    world.add(std::shared_ptr<Sphere>(new Sphere(Vec3(2.0f, 1.0f, 0.0f), -0.96f, std::shared_ptr<Material>(new Dielectric(1.5f, 0.98f, 0.98f, 0.98f, 0.02f)))));
    world.add(std::shared_ptr<Sphere>(new Sphere(Vec3(-2.0f, 1.0f, 0.0f), 1.0f, std::shared_ptr<Material>(new Lambertian(0.4f, 0.2f, 0.1f)))));
    world.add(std::shared_ptr<Sphere>(new Sphere(Vec3(-6.0f, 1.0f, 0.0f), 1.0f, std::shared_ptr<Material>(new Dielectric(2.5f, 0.0f, 0.98f, 0.98f)))));
    world.add(std::shared_ptr<Sphere>(new Sphere(Vec3(0.0f, -300.5f, 0.0f), 300.0f, std::shared_ptr<Material>(new Lambertian(0.5f, 0.5f, 0.5f)))));

    return world;
}

void init(const Vec2& view)
{
    static bool init = true;
    if (init)
    {
        init = false;

        Vec3 lookfrom(13.0f, 2.0f, 3.0f);
        Vec3 lookat(0.0f, 0.0f, 0.0f);
        Vec3 vup(0.0f, 1.0f, 0.0f);
        float aspect_ratio = 1.0f * view.x / view.y;
        auto dist_to_focus = length(lookfrom - lookat);
        auto aperture = 0.1f;
        g_camera = new LensCamera(lookfrom, lookat,
            vup, 20.0f, aspect_ratio, aperture, dist_to_focus);

        g_world = std::move(creatWorld());
    }
}