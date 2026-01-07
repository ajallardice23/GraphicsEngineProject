#pragma once

#include <string>
#include "../MeshFiles/Sphere.h"


struct Bubble {
	//particle variables
	Vec3 particlePos;
	Vec3 particleVelocity;
	float particleSize;
	float particleLifetime;
};

class ParticleSystem {
	//arr of particle
	std::vector<Bubble> bubbles;
	Sphere bubble;
	int particleCount;

public:
	void init(Core* core, PSOManager* psoManager, ShaderManager* shaderManager, int particlesCount) {
		particleCount = particlesCount;

		bubble.init(core, psoManager, shaderManager, 10, 10, 1.0f);

		for (int i = 0; i < particleCount; i++) {
			Bubble bubbleN;;
			//start pos
			bubbleN.particlePos = Vec3(0, 100.0f, 0);
			bubbleN.particleVelocity = Vec3(0, 0, 0);

			bubbles.push_back(bubbleN);
		}
	}

	void updateBubble(float dt, Vec3 playerPos) {
		//loop through particle
		for (int i = 0; i < particleCount; i++) {

			bubbles[i].particlePos += bubbles[i].particleVelocity * dt;

			//respawn part when high 
			if (bubbles[i].particlePos.y > (playerPos.y + 8.0f)) {
				//chance to set particle for more random not just a stream f bubbles
				if ((rand() % 10) == 1) {
					//start at player
					bubbles[i].particlePos.z = playerPos.z;
					bubbles[i].particlePos.x = playerPos.x;
					bubbles[i].particlePos.y = playerPos.y - 2.0f;
					//up
					bubbles[i].particlePos.y += 1.0f;

					//random dir
					float randX = ((rand() % 100) / 50.0f);
					float randZ = ((rand() % 100) / 50.0f);
					bubbles[i].particlePos.x += randX;
					bubbles[i].particlePos.z += randZ;

					//velocity

					float randVel= 2.0f + (float)(rand() % 5);
					bubbles[i].particleVelocity = Vec3(0, randVel, 0);
				}

			}
		}
	}

	void draw(Core* core, PSOManager* psoManager, ShaderManager* shaderManager, Matrix vp) {
		for (int i = 0; i < particleCount; i++) {
			Matrix scale = Matrix::scaling(Vec3(0.2f, 0.2f, 0.2f));
			Matrix translation = Matrix::translation(bubbles[i].particlePos);

			bubble.draw(core, psoManager, shaderManager, scale * translation, vp);
		}
	}


};
