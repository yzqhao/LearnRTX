#pragma once

#include "Hitable.h"
#include "Ray.h"

class HittableList : public Hitable
{
public:
	HittableList() {}
	HittableList(std::shared_ptr<Hitable> object) { add(object); }

	void clear() { objects.clear(); }
	void add(std::shared_ptr<Hitable> object) { objects.push_back(object); }

	virtual bool hit(const Ray& ray, float t_min, float t_max, HitRecord& rec) const override
	{
		HitRecord temp_rec;
		bool hit_anything = false;
		auto closest_so_far = t_max;

		for (const auto& object : objects)
		{
			if (object->hit(ray, t_min, closest_so_far, temp_rec))
			{
				hit_anything = true;
				closest_so_far = temp_rec.t;
				rec = temp_rec;
			}
		}
		return hit_anything;
	}
public:
	std::vector<std::shared_ptr<Hitable>> objects;
};