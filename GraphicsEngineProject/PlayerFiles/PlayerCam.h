#pragma once
#include "../BaseFiles/Maths.h"
#include "../BaseFiles/Window.h"

class PlayerCam {
public:
	//Cam matrix
	//View Proj
	Matrix vp;
	//Start at
	Vec3 camPos;
	//Forward Back, Left right
	Vec3 front;
	Vec3 right;
	Vec3 up;

	float yaw;
	float pitch;


	
	float mouseSen;
	float offset;

	PlayerCam() {
		yaw = -90.0f;

		//start pitching angle at player/rooster
		pitch = -20.0f;


		//change for mouse sensitivity
		mouseSen = 0.1f;
		//how far will follow behind player/rooster
		offset = 9.0f;

		up = Vec3(0, 1, 0);

		updateVectors();
	}


	//{CAMERA UPDATES}
	//Mouse Movement
	void mouseM(float mouseX, float mouseY) {
		mouseX *= mouseSen;
		mouseY *= mouseSen;

		yaw += mouseX;
		pitch -= mouseY;


		if (mouseX != 0 && mouseY != 0) {
			if (pitch > 89.0f) pitch = 89.0f;
			if (pitch < -89.0f) pitch = -89.0f;
		}
		
		updateVectors();
	}

	void updateView(Vec3 roosterPos, float aspect) {
		camPos = roosterPos - (front * offset);

		Vec3 face = roosterPos + Vec3(0, 2.0f, 0);

		Matrix view = Matrix::lookAtLH(camPos, face, up);
		Matrix proj = Matrix::perspectiveLH(0.1f, 1000.0f, aspect, 60.0f);
		vp = proj * view;
	}

	void updateVectors() {
		Vec3 f;
		f.x = cosf(yaw * M_PI / 180.0f) * cosf(pitch * M_PI / 180.0f);
		f.y = sinf(pitch * M_PI / 180.0f);
		f.z = sinf(yaw * M_PI / 180.0f) * cosf(pitch * M_PI / 180.0f);

		front = f.normalized();
		right = Vec3::cross(up, front).normalized();
	}

};