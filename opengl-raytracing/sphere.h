#pragma once
#include <glm/glm.hpp>

struct Sphere
{
	glm::vec3 center;
	float radius;
	uint32_t material_index;
	float _pad[3];
};

static_assert(offsetof(Sphere, radius) == 12);
static_assert(offsetof(Sphere, material_index) == 16);
static_assert(sizeof(Sphere) == 32);