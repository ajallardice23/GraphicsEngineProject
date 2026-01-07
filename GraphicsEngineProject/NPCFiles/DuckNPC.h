#pragma once
#include <cstdlib>
#include "..//MeshFiles/AnimatedMesh.h"

enum class DuckState {
	IDLE,
	CHASING,
	ATTACKING
};

class DuckNPC : public AnimatedMesh{
	public:
		Vec3 duckPos;
		float duckSpeed = 3.5f;

		float chaseRange = 20.0f;
		float attackRange = 2.0f;

		DuckState state = DuckState::IDLE;

		void load(Core* core, PSOManager* psoManager, ShaderManager* shaderManager, TextureManager* textureManager, std::string filename, Vec3 startPos) {
			AnimatedMesh::load(core, psoManager, shaderManager, textureManager, filename);
			duckPos = startPos;
		}

		void update(float dt, Vec3 playerPos) {
			float dx = playerPos.x - duckPos.x;
			float dz = playerPos.z - duckPos.z;
			float distance = sqrt(dx * dx + dz * dz);

			//set def anim
			std::string anim = "swim forward";

			//state controller (plus animation)
			switch (state) {
				//duck is idle (out of player attack and chase range)
				case DuckState::IDLE:
					anim = "bird swim idle";
						//switch to chase if player in range
					if (distance < chaseRange) {
						state = DuckState::CHASING;
					}
					break;

				//duck is within chase range
				case DuckState::CHASING:
					anim = "bird swim forward";
					if (distance < attackRange) {
					//switch to attack if player in attack range
					state = DuckState::ATTACKING;
					}
					else if (distance > chaseRange) {
					//switch to idle if playr out of chase/attack range
						state = DuckState::IDLE;
					}
					else {
						//move towards player
						if (distance > 0.05f) {
							float Xdir = dx / distance;
							float Zdir = dz / distance;

							duckPos.x += Xdir * duckSpeed * dt;
							duckPos.z += Zdir * duckSpeed * dt;

						}
						
					}
					break;

				//duck is in attack range
				case DuckState::ATTACKING:
						anim = "bird attack01";
					if (distance > attackRange) {
						//switch to chase if player out of attack range
						state = DuckState::CHASING;
					}
					else {
						if (distance > 0.5f) {
							float Xdir = dx / distance;
							float Zdir = dz / distance;

							duckPos.x += Xdir * duckSpeed * dt;
							duckPos.z += Zdir * duckSpeed * dt;

						}
					}
					break;

			}

			//Note to self -changed upd from main to in here for anim
			AnimatedMesh::update(anim, dt);
		}

};