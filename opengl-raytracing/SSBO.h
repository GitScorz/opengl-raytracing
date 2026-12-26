#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <type_traits>

template<typename T>
class SSBO
{
	static_assert(std::is_trivially_copyable_v<T>, "SSBO<T>: T must be trivially copyable");
public:
	//size_t m_bufferSize;

	SSBO(const T& data)
	{
		glGenBuffers(1, &m_bufferId);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_bufferId);
		glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(T), &data, GL_STATIC_DRAW);
	};

	SSBO(const std::vector<T>& data) 
	{
		glGenBuffers(1, &m_bufferId);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, m_bufferId);
		glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(T) * data.size(), data.data(), GL_STATIC_DRAW);
	};

	SSBO(const SSBO&) = delete;
	void operator=(const SSBO&) = delete;

	~SSBO() {
		glDeleteBuffers(1, &m_bufferId);
	};

	void bind(GLuint position)
	{
		glBindBufferBase(GL_SHADER_STORAGE_BUFFER, position, m_bufferId);
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
	};

private:
	GLuint m_bufferId;
	
};

