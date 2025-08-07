#pragma once
#include <glad/glad.h>

struct Shader {
	GLuint id = 0;

	bool loadShaderProgramFromFile(const char* vertexShaderPath, const char* fragmentShaderPath); //take all the data and pass to 2nd
	bool loadShaderProgramFromData(const char* vertexShaderData, const char* fragmentShaderData); //Handle All The Compiling and Linking

	void Bind();
	void Clear();
};
