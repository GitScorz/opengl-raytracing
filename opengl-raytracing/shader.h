#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <string>

class shader
{
public:
	shader(const std::string& vertex_path, const std::string& fragment_path);
	~shader();

	shader(const shader&) = delete;
	shader& operator=(const shader&) = delete;

	void use() const;

	void set_bool(const std::string& name, bool value) const;
	void set_int(const std::string& name, int value) const;
	void set_float(const std::string& name, float value) const;
	void set_vec2(const std::string& name, const glm::vec2& value) const;
	void set_vec3(const std::string& name, const glm::vec3& value) const;
	void set_mat4(const std::string& name, const glm::mat4& value) const;

private:
	GLint get_uniform_location(const std::string& name) const;

	GLuint m_id = 0;
};
