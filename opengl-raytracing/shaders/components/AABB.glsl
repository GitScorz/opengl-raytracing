struct AABB
{
	vec3 min;
	vec3 max;
};

bool hit_aabb(Ray r, AABB box, float ray_tmin, float ray_tmax)
{
	// t = (x0 - Ox) / Dx 
	vec3 t0 = (box.min - r.origin) / r.direction;
	vec3 t1 = (box.max - r.origin) / r.direction;

	vec3 entry = min(t0, t1);
	vec3 exit = max(t0, t1);

	float t_enter = max(max(entry.x, entry.y), max(entry.z, ray_tmin));
	float t_exit = min(min(exit.x, exit.y), min(exit.z, ray_tmax));

	return t_enter < t_exit;
}