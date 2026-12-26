const int MAT_TYPE_LAMBERTIAN = 0;
const int MAT_TYPE_METAL = 1;
const int MAT_TYPE_DIELECTRIC = 2;

struct Material
{
	vec3 albedo;
	float fuzz;
	float refraction_index;
	int type;
};

Material create_material_lambertian(vec3 albedo)
{
	return Material(
		albedo,
		0.0,
		0.0,
		MAT_TYPE_LAMBERTIAN);
}

Material create_material_metal(vec3 albedo, float fuzz)
{
	return Material(
		albedo,
		fuzz,
		0.0,
		MAT_TYPE_METAL);
}

Material create_material_dielectric(float refraction_index)
{
	return Material(
		vec3(1.0),
		0.0,
		refraction_index,
		MAT_TYPE_DIELECTRIC);
}
