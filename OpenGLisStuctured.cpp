#include "includes.h"

const char* vecShader = R"(
#version 440 core
layout (location = 0) in vec3 pos;
uniform mat4 model;
uniform mat4 view;
uniform mat4 proj;
void main(){
	gl_Position = proj * view * model * vec4(pos,1.0);
}
)";

const char* fragShader = R"(
#version 440 core
out vec4 color;
void main(){
color = vec4(1.0,0.0,0.0,1.0);
}
)";

float Deltatime = 0.0f, LastTime = 0.0f;
Camera camera;

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
	camera.processMouse(xpos, ypos);
}

void framebuffer_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

int main() {

	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 4);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	
	GLFWwindow* window = glfwCreateWindow(1200, 1200, "oKAK", NULL,NULL);
	glfwMakeContextCurrent(window);
	glfwSetFramebufferSizeCallback(window, framebuffer_callback);
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

	gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);

	glEnable(GL_DEPTH_TEST);

	Shader shader(vecShader, fragShader);

	float vertices[] = {
		-0.5f, -0.5f, -0.5f,  0.5f, -0.5f, -0.5f,  0.5f,  0.5f, -0.5f, -0.5f,  0.5f, -0.5f,
		-0.5f, -0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f,  0.5f,  0.5f, -0.5f,  0.5f,  0.5f
	};
	unsigned int indices[] = {
		0, 1, 2, 2, 3, 0,
		4, 5, 6, 6, 7, 4,
		0, 3, 7, 7, 4, 0,
		1, 2, 6, 6, 5, 1,
		0, 1, 5, 5, 4, 0,
		3, 2, 6, 6, 7, 3
	};

	VAO vao; vao.bind();
	VBO vbo(vertices, sizeof(vertices));
	EBO ebo(indices, sizeof(indices));

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), NULL);
	glEnableVertexAttribArray(0);

	glm::mat4 proj = glm::perspective(glm::radians(45.0f), 1200.0f / 1200.0f, 0.1f, 100.0f);

	while (!glfwWindowShouldClose(window)) {

		float currectFrame = glfwGetTime();
		Deltatime = currectFrame - LastTime;
		LastTime = currectFrame;

		camera.ProcessKeyboard(window, Deltatime);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		
		shader.use();
		shader.setmat4("proj", proj);
		shader.setmat4("view", camera.GetView());

		glm::mat4 model = glm::rotate(glm::mat4(1.0f), (float)glfwGetTime(), glm::vec3(0.5f, 1.0f, 0.0f));
		shader.setmat4("model", model);
		vao.bind();
		glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	glfwTerminate();
	return 0;
}