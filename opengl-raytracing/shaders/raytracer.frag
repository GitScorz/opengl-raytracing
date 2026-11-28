#version 460 core

uint seed;

#include "./utils.glsl"

#include "./components/Material.glsl"
#include "./components/Sphere.glsl"

out vec4 FragColor;

uniform vec2 uResolution;
uniform mat4 uInvView;
uniform mat4 uInvProjection;

uniform float uFocusDist;
uniform float uDefocusAngle;

Material material_ground = create_material_lambertian(vec3(0.8, 0.8, 0.0));
Material material_center = create_material_lambertian(vec3(0.1, 0.2, 0.5));

// index of refraction of air / index of refraction of water
Material material_left = create_material_dielectric(1.5);
Material material_bubble = create_material_dielectric(1.0 / 1.5);

Material material_right = create_material_metal(vec3(0.8, 0.6, 0.2), 1.0);

struct Ray
{
	vec3 origin;
	vec3 direction;
};

struct Hit_record
{
	vec3 point;
	vec3 normal;
	float t;
	bool front_face;
	Material mat;
};

void set_face_normal(inout Hit_record rec, const Ray r)
{
	rec.front_face = dot(r.direction, rec.normal) < 0;
	rec.normal = rec.front_face ? rec.normal : -rec.normal;
}

vec3 ray_at(Ray r, float t)
{
	return r.origin + t * r.direction;
}

vec3 defocus_disk_sample(vec3 center, vec3 disk_u, vec3 disk_v)
{
	vec3 p = random_in_unit_disk();
	return center + (p.x * disk_u) + (p.y * disk_v);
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
//	rec.front_face = dot(r.direction, rec.normal) < 0;
	set_face_normal(rec, r);
	rec.mat = s.mat;

	return true;
}


#include "./scenes/phyllotaxis.glsl"

bool scatter(in const Ray r_in, in Hit_record rec, inout vec3 attenuation, inout Ray scattered)
{
	Material material = rec.mat;

	attenuation = material.albedo;

	if (material.type == MAT_LAMBERTIAN)
	{
		vec3 scatter_dir = rec.normal + random_unit_vector();
		if (near_zero(scatter_dir)) 
			scatter_dir = rec.normal;
		
		scattered = Ray(rec.point, scatter_dir);
		return true;
	} 
	else if (material.type == MAT_METAL) 
	{
		vec3 reflected = reflect(r_in.direction, rec.normal);
		reflected = normalize(reflected) + (material.fuzz * random_unit_vector());

		scattered = Ray(rec.point, reflected);
		return dot(scattered.direction, rec.normal) > 0;
	}
	else if (material.type == MAT_DIELECTRIC)
	{
		float ri = rec.front_face ? (1.0 / material.refraction_index) : material.refraction_index;
		vec3 unit_dir = normalize(r_in.direction);
		
		float cos_theta = min(dot(-unit_dir, rec.normal), 1.0);
		float sin_theta = sqrt(1.0 - cos_theta * cos_theta);
		
		bool cannot_refract = ri * sin_theta > 1.0;
		vec3 direction;
		if (cannot_refract || fresnel_schlick(cos_theta, ri) > random_float())
		{
			direction = reflect(unit_dir, rec.normal);
		}
		else {
			direction = refract(unit_dir, rec.normal, ri);
		}

		scattered = Ray(rec.point, direction);
		return true;
	}
	
	return false;
}

vec3 ray_color(Ray r)
{
	Sphere spheres[5] = {
		Sphere(vec3(0.0, 0.0, -1.2), 0.5, material_center),
		Sphere(vec3(-1.0, 0.0, -1.0), 0.5, material_left),
		Sphere(vec3(-1.0, 0.0, -1.0), 0.4, material_bubble),
		Sphere(vec3(1.0, 0.0, -1.0), 0.5, material_right),
		Sphere(vec3(0.0, -100.5, -1.0), 100.0, material_ground),
	};

	vec3 attenuation = vec3(1.0);

	for (int bounce = 0; bounce < MAX_DEPTH; bounce++)
	{
		bool hitted_anything = false;
		float closest_so_far = 1e30;
		Hit_record rec;

		hitted_anything = hit_world(r, 0.001, closest_so_far, rec);

//		for (int i = 0; i < spheres.length(); i++)
//		{
//			Hit_record temp;
//			bool hit = hit_sphere(spheres[i], r, 0.001, closest_so_far, temp);
//
//			if (hit)
//			{
//				hitted_anything = true;
//				closest_so_far = temp.t;
//				rec = temp;
//			}
//		}

		if (hitted_anything)
		{
			Ray scattered;
			vec3 bounce_att;
			if (!scatter(r, rec, bounce_att, scattered))
				return vec3(0.0);

			attenuation *= bounce_att;
			r = scattered;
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

Ray get_ray(vec2 frag_coord)
{
	vec3 offset = sample_square();
	vec2 pixel_sample = frag_coord.xy + offset.xy;

	vec2 uv = pixel_sample.xy / uResolution;
	vec2 p = uv * 2.0 - 1.0;

//	p.x *= uResolution.x / uResolution.y;

	vec3 camera_center = uInvView[3].xyz;

	vec4 ray_direction = uInvProjection * vec4(p, -1, 1);
	ray_direction = ray_direction / ray_direction.w;
	ray_direction = uInvView * vec4(ray_direction.xyz, 0);
	ray_direction = normalize(ray_direction);

	Ray pinhole_ray = Ray(camera_center, ray_direction.xyz);
	vec3 focus_point = ray_at(pinhole_ray, uFocusDist / dot(ray_direction.xyz, -uInvView[2].xyz));
	float defocus_radius = uFocusDist * tan(degrees_to_radians(uDefocusAngle / 2.0));

	vec3 disk_u = uInvView[0].xyz * defocus_radius;
	vec3 disk_v = uInvView[1].xyz * defocus_radius;

	vec3 ray_origin = (uDefocusAngle <= 0.0) 
		? camera_center 
		: defocus_disk_sample(camera_center, disk_u, disk_v);

	return Ray(ray_origin, focus_point - ray_origin);
}


void main()
{
	seed = uint(gl_FragCoord.y) * uint(uResolution.x) + uint(gl_FragCoord.x);

	vec3 colors_increase = vec3(0.0);

	// ANTI-ALIASING
	for (int i = 0; i < SAMPLES_PER_PIXEL; i++)
	{
		Ray r = get_ray(gl_FragCoord.xy);
		colors_increase += ray_color(r);
	}

	colors_increase = colors_increase / float(SAMPLES_PER_PIXEL);

	FragColor = vec4(linear_to_gamma(colors_increase), 1.0);
}