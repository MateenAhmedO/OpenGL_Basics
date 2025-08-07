#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include<iostream>
#include<openglErrorReporting.h>



float vertices[] = {		//2 attributes per vertex
	//positions		colors
	//x y z			r g b
	0,1,0,			1,0,0,
	-1,-1,0			,0,1,0,
	1,-1,0			,0,0,1
};


int main() 
{
	if (!glfwInit()) 
	{
		std::cout << "GLFW Init Error!\n";
		return 1;
	}

	GLFWwindow *window = glfwCreateWindow(640, 480, "Simple Example", NULL, NULL); //Create a window

	if (!window)
	{
		std::cout << "Window Error!\n";
		return 1;
	}

	glfwMakeContextCurrent(window); //Set The Window as the current context
	
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) //Load OpenGL
	{
		return 1;
	}

	enableReportGlErrors(); //Enable The Error Reporting


#pragma region BUFFER
	//create a buffer
	unsigned int buffer = 0;
	glGenBuffers(1 , &buffer);	

	glBindBuffer(GL_ARRAY_BUFFER, buffer); //the openGL is set now that keep using this buffer until we bind another one
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), &vertices, GL_STATIC_DRAW);

	glEnableVertexAttribArray(0); //opengl to use attribute 0
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);

	glEnableVertexAttribArray(1);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (void *)(sizeof(float) * 3));
#pragma endregion



	while (!glfwWindowShouldClose(window)) //The Main Loop That Keeps The Game Running
	{
		glClear(GL_COLOR_BUFFER_BIT); //clear the screen




		glDrawArrays(GL_TRIANGLES, 0, 3);



		/* TODO-> LEGACY OPENGL

		glBegin(GL_TRIANGLES);

		glVertex2f(0, 1);

		glVertex2f(-1, -1);

		glVertex2f(1, -1);

		glEnd();
		*/

		glfwSwapBuffers(window); //Displays the things on screen (swap the back buffer with the front buffer as everything is drawn in back buffer)
		glfwPollEvents();		//Handles The Window Events
	}


	glfwDestroyWindow(window); //Destroy The Window
	glfwTerminate(); //Terminate The Context

	return 0;
}