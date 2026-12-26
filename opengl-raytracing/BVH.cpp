#include "BVH.h"
#include <algorithm>

std::unique_ptr<BVHNode> build(std::vector<Sphere>& spheres, size_t start, size_t end)
{
	auto node = std::make_unique<BVHNode>();
	auto start_sphere = AABB::get_sphere(spheres[start].center, spheres[start].radius);

	node->box = start_sphere;

	if (end - start == 1)
	{
		node->sphere_index = start;
		return node;
	}

	for (auto i = start; i < end; i++)
	{
		AABB i_box = AABB::get_sphere(spheres[i].center, spheres[i].radius);
		node->box = AABB::create_surrounding_box(node->box, i_box);
	}

	auto size = node->box.max - node->box.min;
	int axis = 0;

	// find the better axis for sorting
	for (int i = 0; i < 3; i++)
	{
		if (size[i] > size[axis])
		{
			axis = i;
		}
	}

	// sort each sphere
	std::sort(
		spheres.begin() + start,
		spheres.begin() + end,
		[axis](const Sphere& a, const Sphere& b)
		{
			return a.center[axis] < b.center[axis];
		});

	size_t mid = start + (end - start) / 2;
	node->left_child = build(spheres, start, mid);
	node->right_child = build(spheres, mid, end);

	return node;
}

size_t count_nodes(const BVHNode& node)
{
	if (node.left_child == nullptr)
		return 1;

	return 1 + count_nodes(*node.left_child) + count_nodes(*node.right_child);
}

uint32_t flatten(const BVHNode& node, std::vector<GPUBVHNode>& out)
{
	uint32_t index = out.size();
	out.push_back({});

	out[index].min = node.box.min;
	out[index].max = node.box.max;

	if (node.left_child == nullptr)
	{
		out[index].sphere_index = node.sphere_index;
		return index;
	}

	out[index].left_child = flatten(*node.left_child, out);
	out[index].right_child = flatten(*node.right_child, out);

	return index;
}