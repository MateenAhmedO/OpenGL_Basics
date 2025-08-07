#include <fstream>
#include <iostream>
#include "Shader.h"

char* readEntireFile(const char* source) 
{
	std::ifstream file;
	file.open(source);

	if (!file.is_open())
	{
		std::cout << "Error Opening File: " << source << "\n";
		return nullptr;
	}

	GLint size = 0;
	file.seekg(0, file.end);
	size = file.tellg();
	file.seekg(0, file.beg);

	char* fileContent = new char[size + 1] {};

	file.read(fileContent, size);

	file.close();

	return fileContent;
}

bool Shader::loadShaderProgramFromFile(const char* vertexShaderPath, const char* fragmentShaderPath)
{
	char* vertexShaderData = readEntireFile(vertexShaderPath);
	char* fragmentShaderData = readEntireFile(fragmentShaderPath);

	if (!vertexShaderData || !fragmentShaderData)
	{
		std::cout << "Error Reading Shader Files!\n";
		delete[] vertexShaderData;
		delete[] fragmentShaderData;
		return false;
	}

	bool result = loadShaderProgramFromData(vertexShaderData, fragmentShaderData);

	delete[] vertexShaderData;
	delete[] fragmentShaderData;

	return result;
}

bool Shader::loadShaderProgramFromData(const char* vertexShaderData, const char* fragmentShaderData)
{
	auto vertexID = CreateShaderFromData(vertexShaderData, GL_VERTEX_SHADER);
	
	if (vertexID == 0)
	{
		std::cout << "Vertex Shader Compilation Failed!\n";
		return false;
	}

	auto fragmentID = CreateShaderFromData(fragmentShaderData, GL_FRAGMENT_SHADER);
	
	if (fragmentID == 0)
	{
		std::cout << "Fragment Shader Compilation Failed!\n";
		glDeleteShader(vertexID);
		return false;
	}

	id = glCreateProgram(); //Create a Program Object

	glAttachShader(id, vertexID); //Attach the Vertex Shader
	glAttachShader(id, fragmentID); //Attach the Fragment Shader

	glLinkProgram(id); //Link the Program

	glDeleteShader(vertexID); //Delete the Vertex Shader
	glDeleteShader(fragmentID); //Delete the Fragment Shader

	GLint result = 0;
	glGetProgramiv(id, GL_LINK_STATUS, &result); //Check if the Program Linked Successfully

	if (!result)
	{
		char* message = 0;
		int l = 0;
		glGetProgramiv(id, GL_INFO_LOG_LENGTH, &l);
		if (l)
		{
			message = new char[l];
			glGetProgramInfoLog(id, l, &l, message);
			message[l - 1] = 0;
			std::cout << "Shader Linking Error: " << message << "\n";
			delete[] message;
		}
		else
		{
			std::cout << "Shader Linking Error: Unknown Error\n";
		}
		glDeleteProgram(id);
		id = 0;
		return false;
	}

	glValidateProgram(id); //Validate the Program
	return true;

}

GLint CreateShaderFromData(const char* data, GLenum shaderType)
{
	GLuint shaderID = glCreateShader(shaderType);
	glShaderSource(shaderID, 1, &data, nullptr);
	glCompileShader(shaderID);

	GLint result;
	glGetShaderiv(shaderID, GL_COMPILE_STATUS, &result);

	if (!result)
	{
		char* message = 0;
		int l = 0;
		glGetShaderiv(shaderID, GL_INFO_LOG_LENGTH, &l);
		if (l)
		{
			message = new char[l];
			glGetShaderInfoLog(shaderID, l, &l, message);
			message[l - 1] = 0;
			std::cout << "Shader Compilation Error: " << message << "\n";
			delete[] message;
		}
		else
		{
			std::cout << "Shader Compilation Error: Unknown Error\n";
		}

		glDeleteShader(shaderID);
		shaderID = 0;  
		return shaderID;
	}

	return shaderID;



}