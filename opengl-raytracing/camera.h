#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

struct camera_settings 
{
	float fov;
	float aspect_ratio;
	float near_plane;
	float far_plane;
	const glm::vec3& pos;
	float sensivity;
	float defocus_angle;
	float focus_dist;
};

class camera
{
public:
	camera(const camera_settings& settings);

	void update();

	glm::mat4 get_view_matrix() const;
	glm::mat4 get_inverse_view_matrix() const;
	glm::mat4 get_projection_matrix();
	glm::mat4 get_inverse_projection_matrix();

	void process_mouse_movement(float xoffset, float yoffset, bool constrain_pitch = true);
	void move_forward(float distance);
	void move_right(float distance);
	void move_up(float distance);

	glm::vec3 get_camera_pos();
	void set_camera_pos(const glm::vec3& new_pos);

	void set_rotation(const glm::vec3& rotation);
	void set_rotation(float pitch, float yaw);

	void set_fov(float fov);
	void set_sensitivity(float sensitivity);
	void set_aspect_ratio(float aspect_ratio);
	void setMouseMovementEnabled(bool enabled);

	float get_focus_dist();
	void set_focus_dist(float val);

	float get_defocus_angle();
	void set_defocus_angle(float val);

private:
	float m_fov;
	float m_aspect_ratio;
	float m_near_plane;
	float m_far_plane;
	float m_sensitivity, m_defocus_angle, m_focus_dist = 0.0f;

	glm::vec3 m_position = glm::vec3(0.0f);
	glm::vec3 m_rotation = glm::vec3(0.0f, -90.0f, 0.0f);

	glm::vec3 m_world_up = glm::vec3(0.0f, 1.0f, 0.0f);

	glm::vec3 m_up = glm::vec3(0.0f, 1.0f, 0.0f);
	glm::vec3 m_forward = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 m_right = glm::vec3(1.0f, 0.0f, 0.0f);

	glm::mat4 m_projection_matrix = glm::mat4(0.0f);

	bool m_mouse_mov_enabled = true;
	bool m_projection_changed = true;
};
