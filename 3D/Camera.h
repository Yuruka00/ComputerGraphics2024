#pragma once
#include "Vector.h"
#include <math.h>

#define M_PI 3.1415926535897

class Camera
{
private:
	float sensitivity;
	float velocity;

	void updateDirections();
public:
	Camera();
	~Camera();

	Vector3 position;
	Vector3 front;
	Vector3 right;
	float yaw;
	float pitch;


	void processMouse(int x, int y, float deltaTime);
	void processKeyboard(unsigned char key, int x, int y, float deltaTime);
};

Camera::Camera()
{
	sensitivity = 0.5f;
	velocity = 10.f;

	position = Vector3(0, 0, 0);
	front = Vector3(-1, 0, 0);
	right = Vector3(0, 0, 1);
	yaw = 0;
	pitch = 0;
}

Camera::~Camera()
{
}

void Camera::updateDirections()
{
	front = Vector3(sin(yaw) * cos(pitch), sin(pitch), cos(yaw) * cos(pitch)).normalized();
	right = Vector3(front.z, 0, -front.x).normalized();
}

void Camera::processMouse(int x, int y, float deltaTime)
{
	static float lastX = x, lastY = y;

	yaw -= (x - lastX) * sensitivity * deltaTime;
	pitch -= (y - lastY) * sensitivity * deltaTime;

	if (yaw > 2 * M_PI || yaw < -2 * M_PI) yaw = 0;
	if (pitch > M_PI * 0.48) pitch = M_PI * 0.48;
	else if (pitch < -M_PI * 0.48) pitch = -M_PI * 0.48;

	updateDirections();

	//std::cout << yaw << " | " << pitch << std::endl;
	lastX = 400;
	lastY = 300;

	glutWarpPointer(lastX, lastY);
}

void Camera::processKeyboard(unsigned char key, int x, int y, float deltaTime)
{
	if (key == 27)
		exit(0);
	if (key == 'w')
		position += front * velocity * deltaTime;
	if (key == 's')
		position -= front * velocity * deltaTime;
	if (key == 'a')
		position += right * velocity * deltaTime;
	if (key == 'd')
		position -= right * velocity * deltaTime;

	std::cout << right.x << " | " << right.y << " | " << right.z << std::endl;
}