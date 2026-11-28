// =====================================================================
// Scene: "Phyllotaxis"
//
// A golden-angle spiral (the pattern of sunflower seeds) of small spheres
// growing outwards from a big hollow glass ball, with a copper mirror and
// a matte sphere sitting inside the spiral.
//
// =====================================================================

const float GOLDEN_ANGLE = 2.39996323;   // PI * (3 - sqrt(5)) radians

const int   SPIRAL_FIRST = 10;           // skip the centre (the glass ball lives there)
const int   SPIRAL_COUNT = 70;
const float SPIRAL_SCALE = 0.42;         // distance between rings

const int   HERO_COUNT = 5;

// fixed random number per index: does NOT touch the global seed,
// so the scene is the same in every pixel and every frame
float scene_hash(int i, uint salt)
{
	return float(pcg_hash(uint(i) * 1664525u + salt)) / MAX_UINT;
}

// cosine palette (Inigo Quilez): smooth gradient teal -> violet -> coral
vec3 scene_palette(float t)
{
	vec3 a = vec3(0.55, 0.45, 0.50);
	vec3 b = vec3(0.45, 0.40, 0.40);
	vec3 c = vec3(1.00, 1.00, 1.00);
	vec3 d = vec3(0.00, 0.15, 0.35);
	return a + b * cos(2.0 * PI * (c * t + d));
}

Sphere hero_sphere(int i)
{
	switch (i)
	{
		// ground: dark warm grey so the colours pop
		case 0: return Sphere(vec3(0.0, -1000.0, 0.0), 1000.0,
		                      create_material_lambertian(vec3(0.42, 0.40, 0.38)));
		// hollow glass ball (glass + air bubble almost the same size = thin shell)
		case 1: return Sphere(vec3(0.0, 1.0, 0.0), 1.0,  create_material_dielectric(1.5));
		case 2: return Sphere(vec3(0.0, 1.0, 0.0), 0.92, create_material_dielectric(1.0 / 1.5));
		// polished copper
		case 3: return Sphere(vec3(-2.3, 0.8, -1.4), 0.8,
		                      create_material_metal(vec3(0.95, 0.64, 0.54), 0.02));
		// matte deep blue
		default: return Sphere(vec3(2.1, 0.7, -1.7), 0.7,
		                       create_material_lambertian(vec3(0.10, 0.15, 0.45)));
	}
}

Sphere spiral_sphere(int i)
{
	float t = float(i - SPIRAL_FIRST) / float(SPIRAL_COUNT);   // 0 at the centre, 1 at the edge

	float ring  = SPIRAL_SCALE * sqrt(float(i));
	float angle = float(i) * GOLDEN_ANGLE;
	float radius = mix(0.12, 0.30, t);                           // spheres grow outwards

	vec3 center = vec3(ring * cos(angle), radius, ring * sin(angle));
	vec3 color = scene_palette(t) * 0.85;

	float pick = scene_hash(i, 0x9E3779B9u);
	Material mat;
	if (pick < 0.12)
		mat = create_material_dielectric(1.5);
	else if (pick < 0.35)
		mat = create_material_metal(mix(color, vec3(0.9), 0.4), 0.3 * scene_hash(i, 0x85EBCA6Bu));
	else
		mat = create_material_lambertian(color);

	return Sphere(center, radius, mat);
}

// spiral spheres that would be inside a hero sphere are skipped
bool spiral_overlaps_heroes(Sphere s)
{
	for (int h = 1; h < HERO_COUNT; h++)
	{
		Sphere hero = hero_sphere(h);
		vec2 d = s.center.xz - hero.center.xz;
		float min_dist = s.radius + hero.radius + 0.05;
		if (dot(d, d) < min_dist * min_dist)
			return true;
	}
	return false;
}

// cheap test: does the ray come anywhere near the spiral at all?
bool hits_bounds(Ray r, vec3 center, float radius, float tmax)
{
	vec3 oc = center - r.origin;
	float a = dot(r.direction, r.direction);
	float h = dot(r.direction, oc);
	float c = dot(oc, oc) - radius * radius;
	float disc = h * h - a * c;
	return disc >= 0.0 && (h + sqrt(disc)) / a > 0.0 && (h - sqrt(disc)) / a < tmax;
}

bool hit_world(Ray r, float ray_tmin, float ray_tmax, out Hit_record rec)
{
	bool hit_anything = false;
	float closest_so_far = ray_tmax;

	for (int i = 0; i < HERO_COUNT; i++)
	{
		Hit_record temp;
		if (hit_sphere(hero_sphere(i), r, ray_tmin, closest_so_far, temp))
		{
			hit_anything = true;
			closest_so_far = temp.t;
			rec = temp;
		}
	}

	float outer_ring = SPIRAL_SCALE * sqrt(float(SPIRAL_FIRST + SPIRAL_COUNT)) + 0.35;
	if (!hits_bounds(r, vec3(0.0), outer_ring, closest_so_far))
		return hit_anything;

	for (int i = SPIRAL_FIRST; i < SPIRAL_FIRST + SPIRAL_COUNT; i++)
	{
		Sphere s = spiral_sphere(i);
		if (spiral_overlaps_heroes(s))
			continue;

		Hit_record temp;
		if (hit_sphere(s, r, ray_tmin, closest_so_far, temp))
		{
			hit_anything = true;
			closest_so_far = temp.t;
			rec = temp;
		}
	}

	return hit_anything;
}
