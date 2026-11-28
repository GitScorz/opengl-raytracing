#include "camera.h"

camera::camera(const camera_settings& settings)
	: m_fov(settings.fov),
	m_aspect_ratio(settings.aspect_ratio),
	m_near_plane(settings.near_plane),
	m_far_plane(settings.far_plane),
	m_position(settings.pos),
	m_sensitivity(settings.sensivity),
	m_defocus_angle(settings.defocus_angle),
	m_focus_dist(settings.focus_dist)
{
	
};

void camera::update() 
{
	glm::vec3 front(0.0f);
	front.x = cos(glm::radians(m_rotation.y)) * cos(glm::radians(m_rotation.x));
	front.y = sin(glm::radians(m_rotation.x));
	front.z = sin(glm::radians(m_rotation.y)) * cos(glm::radians(m_rotation.x));

	m_forward = glm::normalize(front);
	m_right = glm::normalize(glm::cross(m_forward, m_world_up));
	m_up = glm::normalize(glm::cross(m_right, m_forward));
}

glm::mat4 camera::get_view_matrix() const 
{
	glm::vec3 center = m_position + m_forward;
	return glm::lookAt(m_position, center, m_up);
}

glm::mat4 camera::get_inverse_view_matrix() const
{
	return glm::inverse(get_view_matrix());
}

glm::mat4 camera::get_projection_matrix() 
{
	if (m_projection_changed)
	{
		m_projection_changed = false;
		m_projection_matrix = glm::perspective(glm::radians(m_fov), m_aspect_ratio, m_near_plane, m_far_plane);
	}

	return m_projection_matrix;
}

glm::mat4 camera::get_inverse_projection_matrix()
{
	return glm::inverse(get_projection_matrix());
}

void camera::process_mouse_movement(float xoffset, float yoffset, bool constrain_pitch) {
	if (!m_mouse_mov_enabled) return;

	xoffset *= m_sensitivity;
	yoffset *= m_sensitivity;

	m_rotation.y += xoffset; // yaw
	m_rotation.x += yoffset; // pitch

	if (constrain_pitch) {
		m_rotation.x = glm::clamp(m_rotation.x, -89.0f, 89.0f);
	}

	update();
}

void camera::move_forward(float distance) 
{ 
	m_position += m_forward * distance; 
}

void camera::move_right(float distance) 
{ 
	m_position += m_right * distance; 
}

void camera::move_up(float distance) 
{ 
	m_position.y += distance; 
}

glm::vec3 camera::get_camera_pos()
{
	return m_position;
};

void camera::set_camera_pos(const glm::vec3& new_pos)
{
	m_position = new_pos;
	update();
}

void camera::set_rotation(const glm::vec3& rotation) 
{ 
	m_rotation = rotation; 
	update(); 
}

void camera::set_rotation(float pitch, float yaw) 
{ 
	m_rotation.x = pitch; 
	m_rotation.y = yaw; 
	update(); 
}

void camera::set_fov(float fov) 
{ 
	m_projection_changed = true;
	m_fov = fov;
}

void camera::set_sensitivity(float sensitivity) 
{ 
	m_sensitivity = sensitivity; 
}

void camera::set_aspect_ratio(float aspect_ratio) 
{ 
	m_projection_changed = true;
	m_aspect_ratio = aspect_ratio; 
}

void camera::setMouseMovementEnabled(bool enabled) 
{ 
	m_mouse_mov_enabled = enabled; 
}

float camera::get_focus_dist()
{
	return m_focus_dist;
}

void camera::set_focus_dist(float val)
{
	m_focus_dist = val;
}

float camera::get_defocus_angle()
{
	return m_defocus_angle;
}

void camera::set_defocus_angle(float val)
{
	m_defocus_angle = val;
}