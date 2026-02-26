#pragma once

#include "Defines.h"

class Material;

class HitRecord
{
public:
	HitRecord() = default;

	void setFaceNormal(const Ray& Light, const Vec3& OutwardNormal)
    {
		// 设置 HitRecord 法向量
		// 注意：参数‘OutwardNormal’已经假设拥有单位长度
		front_face = dot(Light.direction(), OutwardNormal) < 0;
		normal = front_face ? OutwardNormal : -OutwardNormal;
	}

public:
	Vec3 p;
    Vec3 normal;
    float t;
    bool front_face;
	std::shared_ptr<Material> material;
};

class Hitable
{
public:
	virtual ~Hitable() = default;
	virtual bool hit(const Ray& Light, float t_min, float t_max, HitRecord& Record) const = 0;
};
