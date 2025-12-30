#pragma once
#include "includes.h"

class Camera {
	glm::vec3 pos = glm::vec3(0, 0, 3);
	glm::vec3 front = glm::vec3(0, 0, -1);
	glm::vec3 up = glm::vec3(0, 1, 0);
	float yaw = 90, pitch = 0;
	float speed = 2.5f, sens = 0.05f;
	bool firstMouse = true;
	float lastX = 400, LastY = 300;

public:
	void ProcessKeyboard(GLFWwindow* Window, float deltatime);
	void processMouse(float xpos, float ypos);
	glm::mat4 GetView() const { return glm::lookAt(pos, pos + front, up); }
	glm::vec3 getPos() const { return pos; }
};