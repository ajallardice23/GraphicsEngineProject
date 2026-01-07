#pragma once
#include <string>
#include "../BaseFiles/Mesh.h"
#include "../BaseFiles/PipelineState.h"
#include "../BaseFiles/Shader.h"
#include "../BaseFiles/GEMLoader.h"
#include "../BaseFiles/Vertex.h"

class StaticMesh {
	std::vector<Mesh*> meshes;
	std::string shaderName;

public:
	void init(Core* core, PSOManager* psoManager, ShaderManager* shaderManager, std::string filename) {

		GEMLoader::GEMModelLoader loader;
		std::vector<GEMLoader::GEMMesh> gemmeshes;
		loader.load(filename, gemmeshes);
		for (int i = 0; i < gemmeshes.size(); i++) {
			Mesh* mesh = new Mesh();
			std::vector<STATIC_VERTEX> vertices;
			for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++)
			{
				STATIC_VERTEX v;
				memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
				vertices.push_back(v);
			}
			mesh->init(core, vertices, gemmeshes[i].indices);
			meshes.push_back(mesh);
		}

		shaderName = "StaticModelUntextured";
		std::string vsPath = "Shaders/VS.hlsl";
		std::string psPath = "Shaders/PS.hlsl";

		shaderManager->loadShader(core, shaderName, vsPath, psPath);
		psoManager->createPSO(
			core,
			"StaticModelUntexturedPSO",
			shaderManager->find(shaderName)->vs,
			shaderManager->find(shaderName)->ps,
			VertexLayoutCache::getStaticLayout());
	}

	void draw(Core* core, PSOManager* psoManager, ShaderManager* shaderManager, float time, Matrix w, Matrix vp) {
		shaderManager->updateConstantVS(shaderName, "staticMeshBuffer", "VP", &vp);
		shaderManager->updateConstantVS(shaderName, "staticMeshBuffer", "W", &w);
		shaderManager->apply(core, shaderName);
		psoManager->bind(core, "StaticModelUntexturedPSO");

		for (int i = 0; i < meshes.size(); i++) {
			meshes[i]->draw(core);
		}
	}

	~StaticMesh() {
		for (Mesh* m : meshes) {
			delete m;
		}
		meshes.clear();
	}
};