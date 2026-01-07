#pragma once
#include <string>
#include "../BaseFiles/Mesh.h"
#include "../BaseFiles/PipelineState.h"
#include "../BaseFiles/Shader.h"
#include "../BaseFiles/GEMLoader.h"
#include "../BaseFiles/Vertex.h"
#include <cstdlib>

class Sandfloor {
public:
	Mesh mesh;
	std::string shaderName;


	void init(Core* core, PSOManager* psoManager, ShaderManager* shaderManager) {
		std::vector<STATIC_VERTEX> vertices;
		std::vector<unsigned int> indices;

		//similar to wave plot points but on floor fix rather than moving


		//{MAKE GRID}
		//set size/point
		int gridSize = 300;
		//space between each pt
		float pointSpace = 0.1f;
		//centre
		float offset = (gridSize * pointSpace) * 0.5f;

		//{SET HEIGHT}
		float minH = -0.3f;
		float maxH = 0.3f;

		float freq = 0.6f;
		float a = 0.8f;
		
		//create loop to plot points across the grid, horizontal and verticla
		for (int x = 0; x < gridSize; x++) {
			for (int z = 0; z < gridSize; z++) {
				//plot points w space offset
				float xP = (x * pointSpace) - offset;
				float zP = (z * pointSpace) - offset;

				//set a random height (div to set between min and max)
				float yP = sin(xP * freq) * a + cos(zP * freq) * a;

				float sX = a * freq * cos(xP * freq);
				float sZ = -a * freq * sin(zP * freq);

				Vec3 normal = Vec3(-sX, 1.0f, -sZ);
				

				//texcoord
				float u = (float)x / (float)(gridSize - 1);
				float v = (float)z / (float)(gridSize - 1);

				//yP similar to the wave but the height is set at a random and fixed val
				vertices.push_back(addVertex(Vec3(xP, yP, zP), normal, u, v));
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
		shaderName = "SandfloorShader";
		std::string vsPath = "Shaders/VS_Sandfloor.hlsl";
		std::string psPath = "Shaders/PS_Sandfloor.hlsl";
		shaderManager->loadShader(core, shaderName, vsPath, psPath);
		psoManager->createPSO(
			core,
			"SandfloorShader",
			shaderManager->find(shaderName)->vs,
			shaderManager->find(shaderName)->ps,
			VertexLayoutCache::getStaticLayout());

	}

	void draw(Core* core, PSOManager* psos, ShaderManager* shaders, Matrix W, Matrix vp) {
		shaders->updateConstantVS(shaderName, "MatrixBuffer", "VP", &vp);
		shaders->updateConstantVS(shaderName, "MatrixBuffer", "W", &W);
		shaders->apply(core, shaderName);
		psos->bind(core, "SandfloorShader");
		mesh.draw(core);
	}
};
