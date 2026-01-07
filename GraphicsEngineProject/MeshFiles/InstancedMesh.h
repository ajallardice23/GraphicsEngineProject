#pragma once
#include <string>
#include "StaticMesh.h"
#include "../BaseFiles/Texture.h"

#define maxInstancedMeshes 400

class InstancedMesh : public StaticMesh {
    std::vector<Mesh*> meshes;
    std::vector<std::string> textureFilenames;
    std::string shaderName;
    std::vector<Matrix> meshInstances;

public:
    void init(
        Core* core,
        PSOManager* psoManager,
        ShaderManager* shaderManager,
        TextureManager* textureManager,
        std::string filename
    ) {
        GEMLoader::GEMModelLoader loader;
        std::vector<GEMLoader::GEMMesh> gemmeshes;
        loader.load(filename, gemmeshes);

        for (int i = 0; i < gemmeshes.size(); i++) {
            Mesh* mesh = new Mesh();
            std::vector<STATIC_VERTEX> vertices;

            for (int j = 0; j < gemmeshes[i].verticesStatic.size(); j++) {
                STATIC_VERTEX v;
                memcpy(&v, &gemmeshes[i].verticesStatic[j], sizeof(STATIC_VERTEX));
                vertices.push_back(v);
            }

            std::string texName = gemmeshes[i].material.find("albedo").getValue();
            std::string fullPath = "Assets/" + texName;
            textureManager->loadTexture(core, texName, fullPath);
            textureFilenames.push_back(texName);

            mesh->init(core, vertices, gemmeshes[i].indices);
            meshes.push_back(mesh);
        }

        shaderName = "InstancedShader";
        std::string vsPath = "Shaders/InstancedVS.hlsl";
        std::string psPath = "Shaders/InstancedPS.hlsl";
        shaderManager->loadShader(core, shaderName, vsPath, psPath);

        psoManager->createPSO(
            core,
            "InstancedPSO",
            shaderManager->find(shaderName)->vs,
            shaderManager->find(shaderName)->ps,
            VertexLayoutCache::getStaticLayout()
        );
    }

    void initInstances(std::vector<Matrix>& positions) {
        meshInstances = positions;
    }

    void draw(
        Core* core,
        PSOManager* psoManager,
        ShaderManager* shaderManager,
        TextureManager* textureManager,
        Matrix vp
    ) {
        psoManager->bind(core, "InstancedPSO");

        int instanceCount = meshInstances.size();

        for (int i = 0; i < instanceCount; i += maxInstancedMeshes) {
            int count = std::min(maxInstancedMeshes, instanceCount - i);

            //Note to self- dont make new buffer use both same buffer, dont have update core
            shaderManager->updateConstantVS(shaderName, "staticMeshBuffer", "VP", &vp);
            shaderManager->updateConstantVS(
                shaderName,
                "staticMeshBuffer",
                "instances",
                &meshInstances[i]
            );

            shaderManager->apply(core, shaderName);

            for (int m = 0; m < meshes.size(); m++) {
                shaderManager->updateTexturePS(
                    core,
                    shaderName,
                    "tex",
                    textureManager->find(textureFilenames[m])
                );
                meshes[m]->drawInstance(core, count);
            }
        }
    }

    ~InstancedMesh() {
        for (Mesh* m : meshes) {
            delete m;
        }
        meshes.clear();
        textureFilenames.clear();
    }
};