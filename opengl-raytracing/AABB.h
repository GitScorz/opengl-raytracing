#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

struct AABB
{
	glm::vec3 min{ 0.0f };
	glm::vec3 max{ 0.0f };

	AABB() = default;
	AABB(const glm::vec3& min, const glm::vec3& max) : min(min), max(max) {}

	AABB normalized() const;

	static AABB create_surrounding_box(AABB box0, AABB box1);
	static AABB get_sphere(glm::vec3 center, float r);
};
