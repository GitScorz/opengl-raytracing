#include "./constants.glsl"

// https://www.reedbeta.com/blog/hash-functions-for-gpu-rendering/
uint pcg_hash(uint inp)
{
    uint state = inp * 747796405u + 2891336453u;
    uint word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
    return (word >> 22u) ^ word;
}

float random_float()
{
	seed = pcg_hash(seed);
	return seed / MAX_UINT;
}

float random_float(float min, float max)
{
	return min + (max-min) * random_float();
}

// 9
// Listing 47
vec3 random_vector() 
{
    return vec3(random_float(), random_float(), random_float());
}

vec3 random_vector(float min, float max) 
{
    return vec3(random_float(min, max), random_float(min, max), random_float(min, max));
}

vec3 sample_square()
{
	return vec3(
		random_float() - 0.5, 
		random_float() - 0.5, 
		0.0);
}

float length_squared(vec3 v3)
{
	return dot(v3, v3);
}

vec3 random_unit_vector()
{
	while (true)
	{
		vec3 p = random_vector(-1.0, 1.0);
		float lensq = length_squared(p);
		if (1e-8 < lensq && lensq <= 1)
		{
			return p / sqrt(lensq);
		}
	}
}

vec3 random_on_hemisphere(const vec3 normal)
{
	vec3 on_unit_sphere = random_unit_vector();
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

bool near_zero(vec3 v3)
{
	float s = 1e-8;
	return abs(v3.x) < s && abs(v3.y) < s && abs(v3.z) < s;
}

float fresnel_schlick(float cos_theta, float ri) {
	float R0 = (1 - ri) / (1 + ri);
	R0 *= R0;

    return R0 + (1.0 - R0) * pow(clamp(1.0 - cos_theta, 0.0, 1.0), 5.0);
}

vec3 random_in_unit_disk()
{
	while (true) 
	{
		vec3 p = vec3(random_float(-1, 1), random_float(-1, 1), 0.0);
		if (length_squared(p) < 1)
			return p;
	}
}

float degrees_to_radians(float d)
{
	return d * (PI / 180.0);
}