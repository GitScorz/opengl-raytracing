#include "AABB.h"

AABB AABB::normalized() const
{
	return AABB(glm::min(min, max), glm::max(min, max));
}

AABB AABB::create_surrounding_box(AABB box0, AABB box1)
{
	return AABB(
		glm::min(box0.min, box1.min),
		glm::max(box0.max, box1.max)
	);
}

AABB AABB::get_sphere(glm::vec3 center, float r)
{
	return AABB(center - r, center + r);
}