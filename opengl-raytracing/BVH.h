#pragma once
#include <vector>
#include <memory>

#include "sphere.h"
#include "AABB.h"

struct GPUBVHNode
{
	glm::vec3 min;
	uint32_t left_child;
	glm::vec3 max;
	uint32_t right_child;
	uint32_t sphere_index;
	float _pad[3];
};

static_assert(offsetof(GPUBVHNode, left_child) == 12);
static_assert(offsetof(GPUBVHNode, right_child) == 28);
static_assert(sizeof(GPUBVHNode) == 48);

struct BVHNode
{
	AABB box;
	std::unique_ptr<BVHNode> left_child = nullptr;
	std::unique_ptr<BVHNode> right_child = nullptr;
	uint32_t sphere_index;
};

std::unique_ptr<BVHNode> build(std::vector<Sphere>& spheres, size_t start, size_t end);
size_t count_nodes(const BVHNode& node);
uint32_t flatten(const BVHNode& node, std::vector<GPUBVHNode>& out);