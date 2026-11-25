#version 460 core

layout (location = 0) in vec2 aPos;

uniform mat4 uView;
uniform mat4 uProjection;

void main()
{
	gl_Position = vec4(aPos, 0.0, 1.0);
}