const int MAT_LAMBERTIAN = 0;
const int MAT_METAL = 1;
const int MAT_DIELECTRIC = 2;

struct Material
{
	int type;
	vec3 albedo;
	float fuzz;
	float refraction_index;
};

Material create_material_lambertian(vec3 albedo)
{
	return Material(
		MAT_LAMBERTIAN,
		albedo,
		0.0,
		0.0);
}

Material create_material_metal(vec3 albedo, float fuzz)
{
	return Material(
		MAT_METAL,
		albedo,
		fuzz,
		0.0);
}

Material create_material_dielectric(float refraction_index)
{
	return Material(
		MAT_DIELECTRIC,
		vec3(1.0),
		0.0,
		refraction_index);
}
