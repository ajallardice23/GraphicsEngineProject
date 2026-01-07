#pragma once
#include <string>
#include "../BaseFiles/Mesh.h"
#include "../BaseFiles/PipelineState.h"
#include "../BaseFiles/Shader.h"
#include "../BaseFiles/GEMLoader.h"
#include "../BaseFiles/Vertex.h"
#include "../BaseFiles/Texture.h"


class SkyboxSphere {
    Mesh mesh;
    std::string shaderName;
    std::string textureName;

public:
    void init(Core* core, PSOManager* psoManager, ShaderManager* shaderManager, TextureManager* textureManager, std::string filename, int rings, int segments, float radius) {
       
        textureName = "SkyboxTexture";
        textureManager->loadTexture(core, textureName, filename);

        std::vector<STATIC_VERTEX> vertices;
        std::vector<unsigned int> indices;

        vertices = getVertices(rings, segments, radius);
        indices = getIndices(rings, segments, radius);
        mesh.init(core, vertices, indices);

        shaderName = "SkyboxTex";
        std::string vsPath = "Shaders/VS_Skybox.hlsl";
        std::string psPath = "Shaders/PS_Skybox.hlsl";
        shaderManager->loadShader(core, shaderName, vsPath, psPath);
        psoManager->createPSO(
            core,
            "SkyboxPSO",
            shaderManager->find(shaderName)->vs,
            shaderManager->find(shaderName)->ps,
            VertexLayoutCache::getStaticLayout());
    }

    std::vector<STATIC_VERTEX> getVertices(int rings, int segments, float radius) {
        std::vector<STATIC_VERTEX> vertices;
        for (int lat = 0; lat <= rings; lat++) {
            float theta = lat * M_PI / rings;
            float sinTheta = sinf(theta);
            float cosTheta = cosf(theta);
            for (int lon = 0; lon <= segments; lon++) {
                float phi = lon * 2.0f * M_PI / segments;
                float sinPhi = sinf(phi);
                float cosPhi = cosf(phi);
                Vec3 position(radius * sinTheta * cosPhi, radius * cosTheta, radius * sinTheta * sinPhi);
                Vec3 normal = position.normalized();
                float tu = 1.0f - (float)lon / segments;
                float tv = 1.0f - (float)lat / rings;
                vertices.push_back(addVertex(position, normal, tu, tv));
            }
        }
        return vertices;
    }

    std::vector<unsigned int> getIndices(int rings, int segments, float radius) {
        std::vector<unsigned int> indices;
        for (int lat = 0; lat < rings; lat++) {
            for (int lon = 0; lon < segments; lon++) {
                int current = lat * (segments + 1) + lon;
                int next = current + segments + 1;
                indices.push_back(current);
                indices.push_back(current + 1);
                indices.push_back(next);

                indices.push_back(current + 1);
                indices.push_back(next + 1);
                indices.push_back(next);
            }
        }
        return indices;
    }

    void draw(Core* core, PSOManager* psoManager, ShaderManager* shaderManager, TextureManager* textureManager, Matrix w, Matrix vp) {

        shaderManager->updateTexturePS(core, shaderName, textureName, 0);

        shaderManager->updateConstantVS(shaderName, "staticMeshBuffer", "VP", &vp);
        shaderManager->updateConstantVS(shaderName, "staticMeshBuffer", "W", &w);
        shaderManager->apply(core, shaderName);
        psoManager->bind(core, "SkyboxPSO");
        mesh.draw(core);
    }
};
