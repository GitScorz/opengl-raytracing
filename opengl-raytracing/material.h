#pragma once

enum MaterialType
{
	LAMBERTIAN,
	METAL,
	DIELECTRIC,
};

struct Material
{
	glm::vec3 albedo;
	float fuzz;
	float refraction_index;
	MaterialType type;
	float _pad[2];
};

static_assert(offsetof(Material, fuzz) == 12);
static_assert(offsetof(Material, refraction_index) == 16);
static_assert(offsetof(Material, type) == 20);
static_assert(sizeof(Material) == 32);

Material create_material_lambertian(glm::vec3 albedo)
{
	return Material(
		albedo,
		0.0,
		0.0,
		MaterialType::LAMBERTIAN);
}

Material create_material_metal(glm::vec3 albedo, float fuzz)
{
	return Material(
		albedo,
		fuzz,
		0.0,
		MaterialType::METAL);
}

Material create_material_dielectric(float refraction_index)
{
	return Material(
		glm::vec3(1.0),
		0.0,
		refraction_index,
		MaterialType::DIELECTRIC);
}

uint32_t add_material(std::vector<Material>& mats, const Material& m)
{
	mats.emplace_back(m);
	return mats.size() - 1;
}