
#include "Canvas.h"
#include "Ray.h"


float hit_sphere(const Vec3& center, float radius, Ray ray)
{
    Vec3 oc = ray.origin() - center;
    auto dir = ray.direction();
    auto a = dot(dir, dir);
	auto half_b = dot(oc, dir);
	auto c = dot(oc, oc) - radius * radius;
	auto discriminant = half_b * half_b - a * c;
	return discriminant < 0 ? -1.0f : (-half_b - sqrt(discriminant)) / a;
}

Vec3 rayColor(Ray ray)
{
    float t = hit_sphere(Vec3(0.0f, 0.0f, -1.0f), 0.5f, ray);
	if (t > 0.0f)
		return 0.5f * (ray.at(t) + Vec3(0.0f, 0.0f, 1.0f) + 1.0f);

    t = 0.5f * (normalize(ray.direction()).y + 1.0f);
    Vec3 white(1.0f, 1.0f, 1.0f);
    Vec3 blue(0.5f, 0.7f, 1.0f);
    return (1.0f - t) * white + t * blue;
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

    for (int i = 0; i < canvas.height(); i++)
    {
        for (int j = 0; j < canvas.width(); j++)
        {
            float u = (j + random()) * part.x;
            float v = (i + random()) * part.y;
            Vec3 color = rayColor( Ray(origin, lower_left_corner + u * horizontal + v * vertical - origin));
            auto ptr = &canvas.renderBuff[(i * canvas.width() + j) * 4];
            ptr[0] = color.r;
            ptr[1] = color.g;
            ptr[2] = color.b;
        }
    }
}