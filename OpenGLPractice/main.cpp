#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

using namespace std;

const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n" //First part of render pipeline. Takes in single vertex as a vec3
"void main()\n"
"{\n"
" gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";

const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
"}\0";


GLFWwindow* setupWindow(int width, int height, const char* windowName);
void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

int main(void)
{
	GLFWwindow* window = setupWindow(800, 600, "Main Window");
	if (window == NULL) {
		return -1;
	}

	float vertices[] = { //A set of vertices that will be rendered
		 -0.9f, -0.5f, 0.0f,  // left 
		-0.0f, -0.5f, 0.0f,  // right
		-0.45f, 0.5f, 0.0f,  // top 
		// second triangle
		 0.0f, -0.5f, 0.0f,  // left
		 0.9f, -0.5f, 0.0f,  // right
		 0.45f, 0.5f, 0.0f   // top 
	};
	unsigned int indices[]{
		0,1,3,//First triangle
		1,2,3 //Second triangle
	};
	//Creates and binds VAO
	unsigned int VAO;
	glGenVertexArrays(1, &VAO);
	glBindVertexArray(VAO);
	
	//Creates and binds VBO
	unsigned int VBO; //the Vertex Buffer Objects
	glGenBuffers(1, &VBO); 
	glBindBuffer(GL_ARRAY_BUFFER, VBO); //Binds VBO to GL_ARRAY_BUFFER
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	//Creates and bind EBO
	unsigned int EBO;
	glGenBuffers(1, &EBO);
	//glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	//glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	//Creates vertex shader
	unsigned int vertexShader;
	vertexShader = glCreateShader(GL_VERTEX_SHADER); //Creates our vertex shader
	glShaderSource(vertexShader, 1, &vertexShaderSource, NULL); //Sets the shaders source as the code above
	glCompileShader(vertexShader); //Compiles the source code for the vertex shader


	//Creates fragment shader
	unsigned int fragmentShader;
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER); //Creates a fragment shader
	glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
	glCompileShader(fragmentShader);
	
	//Creates and attaches shaders to shader program
	unsigned int shaderProgram;
	shaderProgram = glCreateProgram();

	glAttachShader(shaderProgram, vertexShader); //Attaches the shaders to the program
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram); //Program becomes linked and can now be called with glUseProgram(shaderProgram). Can make multiple shader programs in the future

	glDeleteShader(vertexShader); //Objects can now be deleted as they are linked to the program
	glDeleteShader(fragmentShader);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);



	while (!glfwWindowShouldClose(window)) {
		//Input line
		processInput(window);
	
		//rendering command line
		glClearColor(0.6f, 0.2f, 0.8f, 1.0f); //Sets the clear colour
		glClear(GL_COLOR_BUFFER_BIT); //Clears the colour values on screen
		
		glUseProgram(shaderProgram); //Sets the program to use
		glBindVertexArray(VAO); //Binds our vertex array
		glDrawArrays(GL_TRIANGLES, 0, 6);
		//glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);


		//Check and call events, swap buffers
		glfwSwapBuffers(window); //Double buffer rendering. Since its pixel by pixel it can render onto the back buffer and swap them when complete. Prevents flickering
		glfwPollEvents(); //Gets any events. Inputs, window state change, etc.
	}

	glfwTerminate(); //Cleans all GLFW resources
	return 0;
}

GLFWwindow* setupWindow(int width, int height, const char* windowName) { //Created setupWindow function to keep main function cleaner

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); //Tell GLFW we are using version 3.3 of OPENGL
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(width, height, windowName, NULL, NULL); //Creates a window of 800x600. 
	if (window == NULL) {
		cout << "Failed to create a window" << endl;
		glfwTerminate();
		return nullptr;
	}
	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) { //Makes sure GLAD is loaded properly as it handles function pointers
		cout << "Failed to initialise GLAD" << endl;
		return nullptr;
	}
	//Could make the OpenGL viewport smaller and have other things around the GLFW window.
	//Coordinates are from -1 to 1 so in this case (-0.5,0.5) would map to (200, 450). Middle of screen is (0,0).
	glViewport(0, 0, width, height); //First two params are where the bottom left pixel is. Next two are width and height

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	return window;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height) { //Changes when viewport is resized
	glViewport(0, 0, width, height);
}

void processInput(GLFWwindow* window) {
	if (glfwGetKey(window, GLFW_KEY_ESCAPE)) {
		glfwSetWindowShouldClose(window, true);
	}
}