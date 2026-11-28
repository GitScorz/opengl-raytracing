#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <stdexcept>
#include <print>

#include "camera.h"
#include "shader.h"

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
		.fov = 70.0f,
		.aspect_ratio = calc_aspect_ratio(window_width, window_height),
		.near_plane = 0.05f,
		.far_plane = 100.0f,
		.pos = glm::vec3(1.0f, 1.0f, 1.0f),
		.sensivity = 0.1f,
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


	{
		double last_frame = glfwGetTime();
		try {

			shader raytracer("shaders/raytracer.vert", "shaders/raytracer.frag");

			while (!glfwWindowShouldClose(window))
			{
				const double now = glfwGetTime();
				const float delta_time = static_cast<float>(now - last_frame);
				last_frame = now;

				glClear(GL_COLOR_BUFFER_BIT);

				process_input(window, cam, delta_time);

				glfwGetFramebufferSize(window, &window_width, &window_height); // update window size

				raytracer.use();
				raytracer.set_mat4("uView", cam.get_view_matrix());
				raytracer.set_mat4("uProjection", cam.get_projection_matrix());
				raytracer.set_vec2("uResolution", glm::vec2(window_width, window_height));
				raytracer.set_mat4("uInvProjection", cam.get_inverse_projection_matrix());
				raytracer.set_mat4("uInvView", cam.get_inverse_view_matrix());

				glBindVertexArray(VAO);
				glDrawArrays(GL_TRIANGLES, 0, 6);

				glfwSwapBuffers(window);
				glfwPollEvents();
			}

		}
		catch (const std::exception& e)
		{
			std::cerr << e.what() << std::endl;
		}
	}

	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}