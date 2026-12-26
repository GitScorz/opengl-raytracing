#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <stdexcept>
#include <print>
#include <vector>
#include <cstddef>

#include "camera.h"
#include "shader.h"
#include "material.h"
#include "sphere.h"

#include "BVH.h"
#include "phyllotaxis.h"

// true: phyllotaxis scene, false: the default scene from the book
constexpr bool USE_PHYLLOTAXIS = true;

bool first_mouse = true;
double last_mouse_x, last_mouse_y;

static float calc_aspect_ratio(int width, int height)
{
	return static_cast<float>(width) / static_cast<float>(height);
}

static void framebuffer_size_callback(GLFWwindow* window, int width, int height) 
{
	glViewport(0, 0, width, height);

	if (height == 0) return;

	camera* cam = static_cast<camera*>(glfwGetWindowUserPointer(window));
	if (cam == nullptr) return;

	cam->set_aspect_ratio(calc_aspect_ratio(width, height));
}

bool is_key_being_pressed(GLFWwindow* window, int key)
{
	return glfwGetKey(window, key) == GLFW_PRESS;
}

void process_input(GLFWwindow* window, camera& cam, float delta_time)
{
	double mouse_x, mouse_y;
	glfwGetCursorPos(window, &mouse_x, &mouse_y);

	if (first_mouse) 
	{
		last_mouse_x = mouse_x;
		last_mouse_y = mouse_y;
		first_mouse = false;
	}

	if (is_key_being_pressed(window, GLFW_KEY_ESCAPE)) glfwSetWindowShouldClose(window, true);

	const float distance = 4.5f * delta_time;

	if (is_key_being_pressed(window, GLFW_KEY_W)) cam.move_forward(distance);
	if (is_key_being_pressed(window, GLFW_KEY_S)) cam.move_forward(-distance);
	if (is_key_being_pressed(window, GLFW_KEY_D)) cam.move_right(distance);
	if (is_key_being_pressed(window, GLFW_KEY_A)) cam.move_right(-distance);

	if (is_key_being_pressed(window, GLFW_KEY_E)) cam.move_up(distance);
	if (is_key_being_pressed(window, GLFW_KEY_Q)) cam.move_up(-distance);

	cam.process_mouse_movement(static_cast<float>(mouse_x - last_mouse_x), static_cast<float>(last_mouse_y - mouse_y), true);

	last_mouse_x = mouse_x;
	last_mouse_y = mouse_y;
}

int main()
{
	glfwInit();

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	int window_width = 800;
	int window_height = 600;

	GLFWwindow* window = glfwCreateWindow(window_width, window_height, "ray tracing", nullptr, nullptr);

	if (window == NULL) {
		glfwTerminate();
		throw std::runtime_error("Failed to create GLFW window");
	}

	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		glfwDestroyWindow(window);
		glfwTerminate();
		throw std::runtime_error("Couldn't initialize GLAD");
	}

	glViewport(0, 0, window_width, window_height);

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	//glfwSetWindowAspectRatio(window, 16, 9);

	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	camera cam = camera({
		.fov = 40.0f,
		.aspect_ratio = calc_aspect_ratio(window_width, window_height),
		.near_plane = 0.05f,
		.far_plane = 100.0f,
		.pos = USE_PHYLLOTAXIS ? glm::vec3(0.0f, 1.3f, 6.5f) : glm::vec3(1.0f, 1.0f, 1.0f),
		.sensivity = 0.1f,
		.defocus_angle = 1.2f,
		.focus_dist = 5.06f
		});

	glfwSetWindowUserPointer(window, &cam);

	// shader program
	struct Vertex {
		glm::vec2 pos;
	};

	float vertices[] = {
		-1.0f, -1.0f,
		 -1.0f,  1.0f,
		 1.0f, 1.0f,

		 -1.0f, -1.0f,
		 1.0f, 1.0f,
		 1.0f, -1.0f
	};

	unsigned int VBO, VAO;
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);

	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);
	glEnableVertexAttribArray(0);

	std::vector<Material> materials = {};

	auto material_ground = add_material(materials, create_material_lambertian(glm::vec3(0.8f, 0.8f, 0.0f)));
	auto material_center = add_material(materials, create_material_lambertian(glm::vec3(0.1f, 0.2f, 0.5f)));

	// index of refraction of air / index of refraction of water
	auto material_left = add_material(materials, create_material_dielectric(1.5f));
	auto material_bubble = add_material(materials, create_material_dielectric(1.0f / 1.5f));
	
	auto material_right = add_material(materials, create_material_metal(glm::vec3(0.8f, 0.6f, 0.2f), 1.0f));

	std::vector<Sphere> spheres;

	if (USE_PHYLLOTAXIS)
		phyllotaxis::add_scene(spheres, materials);
	else spheres = {
		{ glm::vec3(0.0f, 0.0f, -1.2f), 0.5f, material_center },
		{ glm::vec3(-1.0f, 0.0f, -1.0f), 0.5f, material_left },
		{ glm::vec3(-1.0f, 0.0f, -1.0f), 0.4f, material_bubble },
		{ glm::vec3(1.0f, 0.0f, -1.0f), 0.5f, material_right },
		
		{ glm::vec3(0.0f, -100.5f, -1.0f), 100.0f, material_ground },
	};

	/*srand(time(NULL));

	for (int i = 0; i < 485; i++)
	{
		int randX = rand() % 50;
		int randY = rand() % 50;
		int randZ = rand() % 50;

		spheres.push_back({ glm::vec3(randX, randY, randZ), 0.5f, material_right });
	}*/

	auto root = build(spheres, 0, spheres.size());

	/*std::cout << "spheres: " << spheres.size() << std::endl;
	std::cout << "node: " << count_nodes(*root) << std::endl;
	std::cout << "min root: " << root->box.min.x << " " << root->box.min.y << " " << root->box.min.z << std::endl;
	std::cout << "max root: " << root->box.max.x << " " << root->box.max.y << " " << root->box.max.z << std::endl;*/

	std::vector<GPUBVHNode> gpu_nodes;
	flatten(*root, gpu_nodes);

	/*for (size_t i = 0; i < gpu_nodes.size(); i++)
	{
		std::cout << i
			<< ": left=" << gpu_nodes[i].left_child
			<< " right=" << gpu_nodes[i].right_child
			<< " sphere=" << gpu_nodes[i].sphere_index << std::endl;
	}*/

	// TODO: implement SSBO class lol
	GLuint ssbo;
	glGenBuffers(1, &ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(Sphere) * spheres.size(), spheres.data(), GL_STATIC_DRAW);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

	GLuint ssbo2;
	glGenBuffers(1, &ssbo2);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo2);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(Material) * materials.size(), materials.data(), GL_STATIC_DRAW);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, ssbo2);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

	GLuint ssbo3;
	glGenBuffers(1, &ssbo3);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, ssbo3);
	glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(GPUBVHNode) * gpu_nodes.size(), gpu_nodes.data(), GL_STATIC_DRAW);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, ssbo3);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);

	{
		double last_frame = glfwGetTime();
		double last_window_upd = glfwGetTime();
		try {

			shader raytracer("shaders/raytracer.vert", "shaders/raytracer.frag");
			int fps = 0;

			while (!glfwWindowShouldClose(window))
			{
				const double now = glfwGetTime();
				const float delta_time = static_cast<float>(now - last_frame);

				glClear(GL_COLOR_BUFFER_BIT);

				process_input(window, cam, delta_time);

				glfwGetFramebufferSize(window, &window_width, &window_height); // update window size

				raytracer.use();
				raytracer.set_mat4("uView", cam.get_view_matrix());
				raytracer.set_mat4("uProjection", cam.get_projection_matrix());
				raytracer.set_vec2("uResolution", glm::vec2(window_width, window_height));
				raytracer.set_mat4("uInvProjection", cam.get_inverse_projection_matrix());
				raytracer.set_mat4("uInvView", cam.get_inverse_view_matrix());
				raytracer.set_float("uFocusDist", cam.get_focus_dist());
				raytracer.set_float("uDefocusAngle", cam.get_defocus_angle());

				glBindVertexArray(VAO);
				glDrawArrays(GL_TRIANGLES, 0, 6);

				fps++;

				if ((now - last_window_upd) >= 1.0) {
					std::string title = "ray tracing [" + std::to_string(fps) + " FPS]";
					glfwSetWindowTitle(window, title.c_str());
					last_window_upd = now;
					fps = 0;
				}
				
				last_frame = now;

				glfwSwapBuffers(window);
				glfwPollEvents();
			}

		}
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}
	}

	/*AABB test = AABB().get_sphere(glm::vec3(10, 0, 0), 1.0f);;

	std::println("{}, {}, {}", test.min.x, test.min.y, test.min.z);
	std::println("{}, {}, {}", test.max.x, test.max.y, test.max.z);*/

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}