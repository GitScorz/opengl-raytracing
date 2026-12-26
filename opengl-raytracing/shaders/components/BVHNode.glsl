struct BVHNode
{
	vec3 min;
	uint left_child;
	vec3 max;
	uint right_child;
	uint sphere_index;
};