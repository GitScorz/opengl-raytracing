#pragma once
#include <cmath>
#include <cstdint>
#include <vector>

#include <glm/glm.hpp>

#include "material.h"
#include "sphere.h"

// =====================================================================
// Scene: "Phyllotaxis"
//
// A golden-angle spiral (the pattern of sunflower seeds) of small spheres
// growing outwards from a big hollow glass ball, with a copper mirror and
// a matte sphere sitting inside the spiral.
//
// This scene is AI generated, just to have something cool to render.
//
// It only fills the sphere and material vectors, so it goes through the
// BVH like any other scene.
// =====================================================================
namespace phyllotaxis
{
	constexpr float GOLDEN_ANGLE = 2.39996323f;   // PI * (3 - sqrt(5)) radians
	constexpr float TWO_PI = 6.28318530718f;

	constexpr int   SPIRAL_FIRST = 10;            // skip the centre (the glass ball lives there)
	constexpr int   SPIRAL_COUNT = 70;
	constexpr float SPIRAL_SCALE = 0.42f;         // distance between rings

	// same hash as pcg_hash in utils.glsl
	inline uint32_t pcg_hash(uint32_t inp)
	{
		uint32_t state = inp * 747796405u + 2891336453u;
		uint32_t word = ((state >> ((state >> 28u) + 4u)) ^ state) * 277803737u;
		return (word >> 22u) ^ word;
	}

	// fixed random number per index, so the scene is the same on every run
	inline float scene_hash(int i, uint32_t salt)
	{
		return static_cast<float>(pcg_hash(static_cast<uint32_t>(i) * 1664525u + salt)) / 4294967295.0f;
	}

	// cosine palette (Inigo Quilez): smooth gradient teal -> violet -> coral
	inline glm::vec3 scene_palette(float t)
	{
		const glm::vec3 a(0.55f, 0.45f, 0.50f);
		const glm::vec3 b(0.45f, 0.40f, 0.40f);
		const glm::vec3 d(0.00f, 0.15f, 0.35f);
		return a + b * glm::cos(TWO_PI * (glm::vec3(t) + d));
	}

	inline Material spiral_material(int i, float t)
	{
		const glm::vec3 color = scene_palette(t) * 0.85f;
		const float pick = scene_hash(i, 0x9E3779B9u);

		if (pick < 0.12f)
			return create_material_dielectric(1.5f);
		if (pick < 0.35f)
			return create_material_metal(glm::mix(color, glm::vec3(0.9f), 0.4f), 0.3f * scene_hash(i, 0x85EBCA6Bu));
		return create_material_lambertian(color);
	}

	inline void add_scene(std::vector<Sphere>& spheres, std::vector<Material>& materials)
	{
		// ground: dark warm grey so the colours pop
		spheres.push_back({ glm::vec3(0.0f, -1000.0f, 0.0f), 1000.0f,
			add_material(materials, create_material_lambertian(glm::vec3(0.42f, 0.40f, 0.38f))) });

		const std::vector<Sphere> heroes = {
			// hollow glass ball (glass + air bubble almost the same size = thin shell)
			{ glm::vec3(0.0f, 1.0f, 0.0f), 1.0f, add_material(materials, create_material_dielectric(1.5f)) },
			{ glm::vec3(0.0f, 1.0f, 0.0f), 0.92f, add_material(materials, create_material_dielectric(1.0f / 1.5f)) },
			// polished copper
			{ glm::vec3(-2.3f, 0.8f, -1.4f), 0.8f, add_material(materials, create_material_metal(glm::vec3(0.95f, 0.64f, 0.54f), 0.02f)) },
			// matte deep blue
			{ glm::vec3(2.1f, 0.7f, -1.7f), 0.7f, add_material(materials, create_material_lambertian(glm::vec3(0.10f, 0.15f, 0.45f))) },
		};
		spheres.insert(spheres.end(), heroes.begin(), heroes.end());

		for (int i = SPIRAL_FIRST; i < SPIRAL_FIRST + SPIRAL_COUNT; i++)
		{
			const float t = static_cast<float>(i - SPIRAL_FIRST) / SPIRAL_COUNT;   // 0 at the centre, 1 at the edge
			const float ring = SPIRAL_SCALE * std::sqrt(static_cast<float>(i));
			const float angle = i * GOLDEN_ANGLE;
			const float radius = glm::mix(0.12f, 0.30f, t);                        // spheres grow outwards
			const glm::vec3 center(ring * std::cos(angle), radius, ring * std::sin(angle));

			// skip spiral spheres that would be inside a hero sphere
			bool overlaps = false;
			for (const Sphere& hero : heroes)
			{
				const float dx = center.x - hero.center.x;
				const float dz = center.z - hero.center.z;
				const float min_dist = radius + hero.radius + 0.05f;
				overlaps = overlaps || (dx * dx + dz * dz < min_dist * min_dist);
			}

			if (!overlaps)
				spheres.push_back({ center, radius, add_material(materials, spiral_material(i, t)) });
		}
	}
}
