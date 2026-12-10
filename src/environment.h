#pragma once
#include <glm/glm.hpp>
#include <string>
#include <vector>
#include "mesh.h"
#include "model.h"
#include "scene.h"

class Environment {
public:
    std::vector<Mesh> floor;
    std::vector<Mesh> walls;
    std::vector<Mesh> roof;
    Environment(const Scene& scene, const std::string& floorFile, const std::string& wallFile, float wallHeight = 6.0f, float tile = 4.0f)    {
        std::string dir = "assets/textures";
        Texture ft;
        ft.id = TextureFromFile(floorFile.c_str(), dir);
        ft.type = "texture_diffuse";
        ft.path = floorFile;
        Texture wt;
        wt.id = TextureFromFile(wallFile.c_str(), dir);
        wt.type = "texture_diffuse";
        wt.path = wallFile;

        const Bounds& b = scene.bounds;
        float w = b.maxX - b.minX;
        float d = b.maxZ - b.minZ;

        floor.push_back(makeQuad(
            glm::vec3(b.minX, 0.0f, b.maxZ), glm::vec3(b.maxX, 0.0f, b.maxZ),
            glm::vec3(b.maxX, 0.0f, b.minZ), glm::vec3(b.minX, 0.0f, b.minZ),
            glm::vec3(0.0f, 1.0f, 0.0f), w / tile, d / tile, ft));

        walls.push_back(makeQuad(
            glm::vec3(b.minX, 0.0f, b.minZ), glm::vec3(b.maxX, 0.0f, b.minZ),
            glm::vec3(b.maxX, wallHeight, b.minZ), glm::vec3(b.minX, wallHeight, b.minZ),
            glm::vec3(0.0f, 0.0f, 1.0f), w / tile, wallHeight / tile, wt));
        walls.push_back(makeQuad(
            glm::vec3(b.maxX, 0.0f, b.maxZ), glm::vec3(b.minX, 0.0f, b.maxZ),
            glm::vec3(b.minX, wallHeight, b.maxZ), glm::vec3(b.maxX, wallHeight, b.maxZ),
            glm::vec3(0.0f, 0.0f, -1.0f), w / tile, wallHeight / tile, wt));
        walls.push_back(makeQuad(
            glm::vec3(b.minX, 0.0f, b.maxZ), glm::vec3(b.minX, 0.0f, b.minZ),
            glm::vec3(b.minX, wallHeight, b.minZ), glm::vec3(b.minX, wallHeight, b.maxZ),
            glm::vec3(1.0f, 0.0f, 0.0f), d / tile, wallHeight / tile, wt));
        walls.push_back(makeQuad(
            glm::vec3(b.maxX, 0.0f, b.minZ), glm::vec3(b.maxX, 0.0f, b.maxZ),
            glm::vec3(b.maxX, wallHeight, b.maxZ), glm::vec3(b.maxX, wallHeight, b.minZ),
            glm::vec3(-1.0f, 0.0f, 0.0f), d / tile, wallHeight / tile, wt));
        roof.push_back(makeQuad(
            glm::vec3(b.minX, wallHeight, b.minZ), glm::vec3(b.maxX, wallHeight, b.minZ),
            glm::vec3(b.maxX, wallHeight, b.maxZ), glm::vec3(b.minX, wallHeight, b.maxZ),
            glm::vec3(0.0f, -1.0f, 0.0f), w / tile, d / tile, wt));
    }

        void Draw(Shader& shader, bool withWalls)
    {
        shader.setMat4("model", glm::mat4(1.0f));
        shader.setVec3("tint", glm::vec3(1.0f));
        for (auto& m : floor) m.Draw(shader);
        if (withWalls)
        {
            for (auto& m : walls) m.Draw(shader);
            for (auto& m : roof) m.Draw(shader);
        }
    }

private:
    static Mesh makeQuad(glm::vec3 p0, glm::vec3 p1, glm::vec3 p2, glm::vec3 p3, glm::vec3 normal, float repeatU, float repeatV, Texture texture)
    {
        std::vector<Vertex> v(4);
        v[0].Position = p0; v[0].TexCoords = glm::vec2(0.0f, 0.0f);
        v[1].Position = p1; v[1].TexCoords = glm::vec2(repeatU, 0.0f);
        v[2].Position = p2; v[2].TexCoords = glm::vec2(repeatU, repeatV);
        v[3].Position = p3; v[3].TexCoords = glm::vec2(0.0f, repeatV);
        for (auto& vert : v) vert.Normal = normal;
        std::vector<unsigned int> idx = { 0, 1, 2, 0, 2, 3 };
        std::vector<Texture> tex = { texture };
        return Mesh(v, idx, tex);
    }
};