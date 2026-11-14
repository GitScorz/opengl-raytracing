#include "shader.h"

#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <stdexcept>
#include <iostream>
#include <filesystem>
#include <unordered_set>

// read shaders and recursively load #include "file" directives
static std::string preprocess_shader(const std::string& path, std::unordered_set<std::string>& included_files)
{
	std::ifstream file(path);
	if (!file.is_open()) {
		throw std::runtime_error("Failed to open shader file: " + path);
	}

	included_files.insert(std::filesystem::weakly_canonical(path).string());

	std::string output;
	std::string line;
	int line_number = 0;

	while (std::getline(file, line))
	{
		line_number++;

		auto start = line.find_first_not_of(" \t");
		if (start == std::string::npos)
		{
			output += line + "\n";
			continue;
		}

		// not an #include: copy the line as is
		if (line.compare(start, 8, "#include") != 0)
		{
			output += line + "\n";
			continue;
		}

		auto quote_start = line.find('"', start + 8);
		if (quote_start == std::string::npos)
		{
			throw std::runtime_error("Malformed #include (missing open quote) at " + path + ":" + std::to_string(line_number));
		}

		auto quote_end = line.find('"', quote_start + 1);
		if (quote_end == std::string::npos)
		{
			throw std::runtime_error("Malformed #include (missing closing quote) at " + path + ":" + std::to_string(line_number));
		}

		auto include_name = line.substr(quote_start + 1, quote_end - quote_start - 1);
		auto include_path = std::filesystem::weakly_canonical(std::filesystem::path(path).parent_path() / include_name).string();

		if (included_files.contains(include_path))
		{
			std::cout << "Ignoring duplicated #include \"" << include_name << "\"" << " at " << path << ":" << line_number << std::endl;
			output += '\n';
			continue;
		}

		// the recursive call inserts include_path into included_files itself
		output += preprocess_shader(include_path, included_files);
	}

	return output;
}

static std::string read_file(const std::string& path)
{
	std::unordered_set<std::string> included_files;
	std::string file_content = preprocess_shader(path, included_files);
	return file_content;
}

static GLuint compile_shader(GLenum type, const std::string& path)
{
	std::string source = read_file(path);
	const char* source_ptr = source.c_str();

	GLuint id = glCreateShader(type);
	glShaderSource(id, 1, &source_ptr, nullptr);
	glCompileShader(id);

	GLint success = 0;
	glGetShaderiv(id, GL_COMPILE_STATUS, &success);
	if (!success) {
		char info_log[1024];
		glGetShaderInfoLog(id, sizeof(info_log), nullptr, info_log);
		glDeleteShader(id);
		throw std::runtime_error("Failed to compile " + path + ":\n" + info_log);
	}

	return id;
}

shader::shader(const std::string& vertex_path, const std::string& fragment_path)
{
	GLuint vertex = compile_shader(GL_VERTEX_SHADER, vertex_path);

	GLuint fragment = 0;
	try {
		fragment = compile_shader(GL_FRAGMENT_SHADER, fragment_path);
	}
	catch (...) {
		glDeleteShader(vertex);
		throw;
	}

	m_id = glCreateProgram();
	glAttachShader(m_id, vertex);
	glAttachShader(m_id, fragment);
	glLinkProgram(m_id);

	glDeleteShader(vertex);
	glDeleteShader(fragment);

	GLint success = 0;
	glGetProgramiv(m_id, GL_LINK_STATUS, &success);
	if (!success) {
		char info_log[1024];
		glGetProgramInfoLog(m_id, sizeof(info_log), nullptr, info_log);
		glDeleteProgram(m_id);
		throw std::runtime_error(std::string("Failed to link shader program:\n") + info_log);
	}
}

shader::~shader()
{
	glDeleteProgram(m_id);
}

void shader::use() const
{
	glUseProgram(m_id);
}

void shader::set_bool(const std::string& name, bool value) const
{
	glUniform1i(get_uniform_location(name), value ? 1 : 0);
}

void shader::set_int(const std::string& name, int value) const
{
	glUniform1i(get_uniform_location(name), value);
}

void shader::set_float(const std::string& name, float value) const
{
	glUniform1f(get_uniform_location(name), value);
}

void shader::set_vec2(const std::string& name, const glm::vec2& value) const
{
	glUniform2fv(get_uniform_location(name), 1, glm::value_ptr(value));
}

void shader::set_vec3(const std::string& name, const glm::vec3& value) const
{
	glUniform3fv(get_uniform_location(name), 1, glm::value_ptr(value));
}

void shader::set_mat4(const std::string& name, const glm::mat4& value) const
{
	glUniformMatrix4fv(get_uniform_location(name), 1, GL_FALSE, glm::value_ptr(value));
}

GLint shader::get_uniform_location(const std::string& name) const
{
	return glGetUniformLocation(m_id, name.c_str());
}
