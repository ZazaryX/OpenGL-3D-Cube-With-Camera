#include "includes.h"

void Camera::ProcessKeyboard(GLFWwindow* Window, float deltatime) {
	float velocity = speed * deltatime;
	glm::vec3 right = glm::normalize(glm::cross(front, up));

	if (glfwGetKey(Window, GLFW_KEY_W) == GLFW_PRESS) { pos += front * velocity; }
	if (glfwGetKey(Window, GLFW_KEY_S) == GLFW_PRESS) { pos -= front * velocity; }
	if (glfwGetKey(Window, GLFW_KEY_A) == GLFW_PRESS) { pos -= right * velocity; }
	if (glfwGetKey(Window, GLFW_KEY_D) == GLFW_PRESS) { pos += right * velocity; }
}

void Camera::processMouse(float xpos, float ypos) {
	if (firstMouse) { lastX = xpos, LastY = ypos; firstMouse = false; }
	float xOffset = xpos - lastX;
	float yOffset = LastY - ypos;
	lastX = xpos, LastY = ypos;
	
	xOffset *= sens;
	yOffset *= sens;

	yaw += xOffset;
	pitch += yOffset;
	pitch = glm::clamp(pitch, -90.0f, 90.0f);

	front = glm::normalize(glm::vec3(glm::cos(glm::radians(yaw)) * glm::cos(glm::radians(pitch)), glm::sin(glm::radians(pitch)), glm::sin(glm::radians(yaw)) * glm::cos(glm::radians(pitch))));
}