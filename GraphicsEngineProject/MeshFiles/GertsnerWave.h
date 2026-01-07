#pragma once
#include <string>
#include "../BaseFiles/Mesh.h"
#include "../BaseFiles/PipelineState.h"
#include "../BaseFiles/Shader.h"
#include "../BaseFiles/GEMLoader.h"
#include "../BaseFiles/Vertex.h"
#include <fstream>
#include <iostream>
#include <cstdlib>

//I chose to research and create a gertsner wave as we discussed in class it was the most realistic looking (THAT DOESN'T USE TOO MUCH RESOURCE). Sin wave was too unrealistic
class Wave {
public:
	Mesh mesh;
	std::string shaderName;
	float waveValueList[12];

	//{WAVE VAL}
		//Setting the values for each to update the vertex shader
		//This was done previously to the file reading
	/*float waveValueList[12] = {
		//creating 3 wave patterns
		//value direction x, direction z, a, freq

		//freq slow for big and large for small as big will look slower
		//Note to self- 1st and 2nd vals for direction xz, 3rd value (a increase = bigger wave), last value freq (higher freq = more waves)
		//large wave move one dir
		0.2f, 1.0f, 0.36f, 1.65f,

		//small move back
		0.4f, -0.5f, 0.17f, 2.9f,

		//intersect with big
		0.3f, 0.5f, 0.25f, 1.8f
	};*/

	//Beach type wave parttern
	/*float waveValueList[12] = {
		//creating 3 wave patterns
		//value direction x, direction z, a, freq

		//freq slow for big and large for small as big will look slower
		//Note to self- 1st and 2nd vals for direction xz, 3rd value (a increase = bigger wave), last value freq (higher freq = more waves)
		//large wave move one dir
		0.2f, 1.0f, 0.36f, 1.65f,

		//small move back
		0.4f, -0.5f, 0.08f, 2.9f,

		//intersect with big
		0.3f, 0.5f, 0.18f, 1.8f
	};*/


	void init(Core* core, PSOManager* psoManager, ShaderManager* shaderManager, int level) {
		//read data from file
		std::ifstream waveFile("Assets/WaveValues/" + std::to_string(level) + ".txt");
		//read 12 values from file
		int i = 0;
		float val;
		while (waveFile >> val && i < 12) {
			waveValueList[i] = val;
			i++;
		}

		waveFile.close();

		std::vector<STATIC_VERTEX> vertices;
		std::vector<unsigned int> indices;


		//{MAKE GRID}
		//set size/point
		int gridSize = 300;
		//space between each pt
		float pointSpace = 0.1f;
		//centre
		float offset = (gridSize * pointSpace) * 0.5f;

		//create loop to plot points across the grid, horizontal and verticla
		for (int x = 0; x < gridSize; x++) {
			for (int z = 0; z < gridSize; z++) {
				//plot points w space offset
				float xP = (x * pointSpace) - offset;
				float zP = (z * pointSpace) - offset;

				//texcoord
				float u = (float)x / (float)(gridSize - 1);
				float v = (float)z / (float)(gridSize - 1);

				vertices.push_back(addVertex(Vec3(xP, 0, zP), Vec3(0, 1, 0), u, v));
			}
		}

		//create loop for indices
		for (int z = 0; z < gridSize - 1; z++) {
			for (int x = 0; x < gridSize - 1; x++) {

				//four corners of plane
				int tLeft = (z * gridSize) + x;
				int tRight = tLeft + 1;
				int bLeft = ((z + 1) * gridSize) + x;
				int bRight = bLeft + 1;

				indices.push_back(tLeft);
				indices.push_back(bLeft);
				indices.push_back(tRight);

				indices.push_back(tRight);
				indices.push_back(bLeft);
				indices.push_back(bRight);
			}
		}
		
		mesh.init(core, vertices, indices);


		//{SET SHADER}
		shaderName = "GerstnerWaveShader";
		std::string vsPath = "Shaders/VS_GertsnerWave.hlsl";
		std::string psPath = "Shaders/PS_Wave.hlsl";

		shaderManager->loadShader(core, shaderName, vsPath, psPath);
		psoManager->createPSO(
			core,
			"GerstnerWaveShader",
			shaderManager->find(shaderName)->vs,
			shaderManager->find(shaderName)->ps,
			VertexLayoutCache::getStaticLayout());

		

	}
	

	void draw(Core* core, PSOManager* psos, ShaderManager* shaders, float time, Matrix W, Matrix vp, Vec3 Campos) {
		//TIME OF WAVE (WAVE TOO QUICK SLOW DOWN)
		time = time * 0.25;

		shaders->updateConstantVS(shaderName, "WaveBuffer", "Waves", waveValueList);

		shaders->updateConstantVS(shaderName, "WaveBuffer", "VP", &vp);
		shaders->updateConstantVS(shaderName, "WaveBuffer", "W", &W);
		shaders->updateConstantVS(shaderName, "WaveBuffer", "t", &time);
		shaders->updateConstantVS(shaderName, "WaveBuffer", "camPos", &Campos);
		shaders->apply(core, shaderName);
		psos->bind(core, "GerstnerWaveShader");
		mesh.draw(core);
	}


	//Get the wave height at pos (used primarily to move objects w wave)
	float getWaveHVal(float x, float z, float time) {

		time = time * 0.25f;

		//rooster wordl space postion
		float roosterX = x;
		float roosterZ = z;

		//rooster pos on wave
		float gridPosX = x;
		float gridPosZ = z;

		
		for (int i = 0; i < 3; i++) {
			float dX = 0.0f;
			float dZ = 0.0f;

			for (int j = 0; j < 12; j += 4) {
				float kX = waveValueList[j];
				float kZ = waveValueList[j + 1];
				float freq = waveValueList[j + 3];
				float wa = waveValueList[j + 2] * freq;

				float phase = ((kX * gridPosX + kZ * gridPosZ) * freq) + (time * freq);
				float cPhase = wa * cosf(phase);

				dX += kX * cPhase;
				dZ += kZ * cPhase;
			}

			//update grid pos pass world
			gridPosX = roosterX + dX;
			gridPosZ = roosterZ + dZ;
		}


		float height = 0.0f;
		for (int i = 0; i < 12; i += 4) {
			float kX = waveValueList[i];
			float kZ = waveValueList[i + 1];
			float freq = waveValueList[i + 3];
			float wa = waveValueList[i + 2] * freq;

			float phase = ((kX * gridPosX + kZ * gridPosZ) * freq) + (time * freq);
			height -= wa * sinf(phase);
		}

		return height;
	}
};
