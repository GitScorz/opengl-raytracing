#include "./constants.glsl"

// https://www.reedbeta.com/blog/hash-functions-for-gpu-rendering/
uint pcg_hash(uint inp)
{
    uint state = inp * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

float random_float(inout uint seed)
{
	seed = pcg_hash(seed);
	return seed / MAX_UINT;
}

float random_float(inout uint seed, float min, float max)
{
	return min + (max-min) * random_float(seed);
}

// 9
// Listing 47
vec3 random_vector(inout uint seed) 
{
    return vec3(random_float(seed), random_float(seed), random_float(seed));
}

vec3 random_vector(inout uint seed, float min, float max) 
{
    return vec3(random_float(seed, min, max), random_float(seed, min, max), random_float(seed, min, max));
}

float length_squared(vec3 e)
{
	return dot(e, e);
}

vec3 random_unit_vector(inout uint seed)
{
	while (true)
	{
		vec3 p = random_vector(seed, -1.0, 1.0);
		float lensq = length_squared(p);
		if (1e-8 < lensq && lensq <= 1)
		{
			return p / sqrt(lensq);
		}
	}
}

vec3 random_on_hemisphere(inout uint seed, const vec3 normal)
{
	vec3 on_unit_sphere = random_unit_vector(seed);
	if (dot(on_unit_sphere, normal) > 0.0)
	{
		return on_unit_sphere;
	}
	else {
		return -on_unit_sphere;
	}
}

vec3 linear_to_gamma(vec3 linear_component)
{
	return sqrt(max(linear_component, 0.0));
}