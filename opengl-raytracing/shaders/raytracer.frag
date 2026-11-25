#version 460 core

#include "./utils.glsl"
#include "./constants.glsl"

out vec4 FragColor;

uniform vec2 uResolution;
//uniform vec3 uCamPos;
uniform mat4 uInvView;
uniform mat4 uInvProjection;


struct Ray
{
	vec3 origin;
	vec3 direction;
};

struct Material
{
	
};

struct Hit_record
{
	vec3 point;
	vec3 normal;
	float t;
	bool front_face;
	Material mat;
};

struct Sphere
{
	vec3 center;
	float radius;
};

vec3 ray_at(Ray r, float t)
{
	return r.origin + t * r.direction;
}

bool hit_sphere(Sphere s, Ray r, float ray_tmin, float ray_tmax, out Hit_record rec)
{
	vec3 oc = s.center - r.origin;
	float a = dot(r.direction, r.direction);
	float h = dot(r.direction, oc);
	float c = dot(oc, oc) - s.radius * s.radius;

	float discriminant = h * h - a * c;
	if (discriminant < 0)
		return false;

	float sqrtd = sqrt(discriminant);

	// find the nearest root that lies in the acceptable range
	float root = (h - sqrtd) / a;
	if (root <= ray_tmin || ray_tmax <= root)
	{
		root = (h + sqrtd) / a;
		if (root <= ray_tmin || ray_tmax <= root)
			return false;
	}

	rec.t = root;
	rec.point = ray_at(r, rec.t);
	rec.normal = (rec.point - s.center) / s.radius;
	rec.front_face = dot(r.direction, rec.normal) < 0;

	return true;
}

vec3 ray_color(inout uint seed, Ray r)
{
	Sphere spheres[2] = {
		Sphere(vec3(0.0, 0.0, -1.0), 0.5),
		Sphere(vec3(0.0, -100.5, -1.0), 100.0),
	};

	vec3 attenuation = vec3(1.0);

	for (int bounce = 0; bounce < MAX_DEPTH; bounce++)
	{
		bool hitted_anything = false;
		float closest_so_far = 1e30;
		Hit_record rec;

		for (int i = 0; i < spheres.length(); i++)
		{
			Hit_record temp;
			bool hit = hit_sphere(spheres[i], r, 0.001, closest_so_far, temp);

			if (hit)
			{
				hitted_anything = true;
				closest_so_far = temp.t;
				rec = temp;
			}
		}

		if (hitted_anything)
		{
			vec3 direction = rec.normal + random_unit_vector(seed);
			attenuation = 0.5 * attenuation;
			r = Ray(rec.point, direction);
		}
		else {
			vec3 unit_direction = normalize(r.direction);
			float a = 0.5 * (unit_direction.y + 1.0);
			return mix(vec3(1.0), vec3(0.5, 0.7, 1.0), a) * attenuation;
		}
	}

	// bounced too many times
	return vec3(0.0);
}

vec3 sample_square(inout uint frag_seed)
{
	return vec3(
		random_float(frag_seed) - 0.5, 
		random_float(frag_seed) - 0.5, 
		0.0);
}

Ray get_ray(inout uint frag_seed, vec2 frag_coord)
{
	vec3 offset = sample_square(frag_seed);
	vec2 pixel_sample = frag_coord.xy + offset.xy;

	vec2 uv = pixel_sample.xy / uResolution;
	vec2 p = uv * 2.0 - 1.0;

//	p.x *= uResolution.x / uResolution.y;

	vec3 ray_origin = uInvView[3].xyz;

	vec4 ray_direction = uInvProjection * vec4(p, -1, 1);
	ray_direction = ray_direction / ray_direction.w;
	ray_direction = uInvView * vec4(ray_direction.xyz, 0);
	ray_direction = normalize(ray_direction);

	return Ray(ray_origin, ray_direction.xyz);
}

// próximo: cap 10

void main()
{
	uint seed = uint(gl_FragCoord.y) * uint(uResolution.x) + uint(gl_FragCoord.x);

	vec3 colors_increase = vec3(0.0);

	// ANTI-ALIASING
	for (int i = 0; i < SAMPLES_PER_PIXEL; i++)
	{
		Ray r = get_ray(seed, gl_FragCoord.xy);
		colors_increase += ray_color(seed, r);
	}

	colors_increase = colors_increase / float(SAMPLES_PER_PIXEL);

	FragColor = vec4(linear_to_gamma(colors_increase), 1.0);
}