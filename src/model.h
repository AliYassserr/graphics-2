#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <stb_image.h>
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <string>
#include <vector>
#include <iostream>
#include "mesh.h"
#include "shader.h"

class Model {
public:
    std::vector<Mesh> meshes;
    std::vector<Texture> texturesLoaded;
    std::string directory;

    Model(const std::string& path) {
        loadModel(path);
    }

    void Draw(Shader& shader) {
        for (auto& m : meshes) {
            if (m.opacity >= 1.0f) m.Draw(shader);
        }
        bool hasTransparent = false;
        for (auto& m : meshes) {
            if (m.opacity < 1.0f) { hasTransparent = true; break; }
        }
        if (hasTransparent) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
            for (auto& m : meshes) {
                if (m.opacity < 1.0f) m.Draw(shader);
            }
            glDepthMask(GL_TRUE);
            glDisable(GL_BLEND);
        }
    }

private:
    void loadModel(const std::string& path) {
        Assimp::Importer importer;
        const aiScene* scene = importer.ReadFile(path,
            aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenSmoothNormals);
        if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode) {
            std::cout << "ASSIMP ERROR: " << importer.GetErrorString() << std::endl;
            return;
        }
        directory = path.substr(0, path.find_last_of('/'));
        processNode(scene->mRootNode, scene);
    }

    void processNode(aiNode* node, const aiScene* scene) {
        for (unsigned int i = 0; i < node->mNumMeshes; i++) {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh, scene));
        }
        for (unsigned int i = 0; i < node->mNumChildren; i++) {
            processNode(node->mChildren[i], scene);
        }
    }

    Mesh processMesh(aiMesh* mesh, const aiScene* scene) {
        std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<Texture> textures;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++) {
            Vertex v;
            v.Position = glm::vec3(mesh->mVertices[i].x, mesh->mVertices[i].y, mesh->mVertices[i].z);
            if (mesh->HasNormals()) {
                v.Normal = glm::vec3(mesh->mNormals[i].x, mesh->mNormals[i].y, mesh->mNormals[i].z);
            } else {
                v.Normal = glm::vec3(0.0f, 1.0f, 0.0f);
            }
            if (mesh->mTextureCoords[0]) {
                v.TexCoords = glm::vec2(mesh->mTextureCoords[0][i].x, mesh->mTextureCoords[0][i].y);
            } else {
                v.TexCoords = glm::vec2(0.0f);
            }
            vertices.push_back(v);
        }

        for (unsigned int i = 0; i < mesh->mNumFaces; i++) {
            aiFace face = mesh->mFaces[i];
            for (unsigned int j = 0; j < face.mNumIndices; j++) {
                indices.push_back(face.mIndices[j]);
            }
        }

        glm::vec3 color(0.7f);
        float opacity = 1.0f;
        if (mesh->mMaterialIndex >= 0) {
            aiMaterial* mat = scene->mMaterials[mesh->mMaterialIndex];
            aiColor3D kd(0.7f, 0.7f, 0.7f);
            if (mat->Get(AI_MATKEY_COLOR_DIFFUSE, kd) == AI_SUCCESS) {
                color = glm::vec3(kd.r, kd.g, kd.b);
            }
            float d = 1.0f;
            if (mat->Get(AI_MATKEY_OPACITY, d) == AI_SUCCESS) {
                opacity = d;
            }
            std::vector<Texture> diffuse = loadMaterialTextures(mat, aiTextureType_DIFFUSE, "texture_diffuse");
            textures.insert(textures.end(), diffuse.begin(), diffuse.end());
        }

        return Mesh(vertices, indices, textures, color, opacity);
    }

    std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, const std::string& typeName) {
        std::vector<Texture> textures;
        for (unsigned int i = 0; i < mat->GetTextureCount(type); i++) {
            aiString str;
            mat->GetTexture(type, i, &str);
            bool skip = false;
            for (auto& t : texturesLoaded) {
                if (t.path == str.C_Str()) {
                    textures.push_back(t);
                    skip = true;
                    break;
                }
            }
            if (!skip) {
                Texture t;
                t.id = textureFromFile(str.C_Str(), directory);
                t.type = typeName;
                t.path = str.C_Str();
                textures.push_back(t);
                texturesLoaded.push_back(t);
            }
        }
        return textures;
    }

    static unsigned int textureFromFile(const char* path, const std::string& dir) {
        std::string filename = dir + '/' + std::string(path);
        unsigned int id;
        glGenTextures(1, &id);
        int w, h, n;
        unsigned char* data = stbi_load(filename.c_str(), &w, &h, &n, 0);
        if (data) {
            GLenum format = n == 1 ? GL_RED : (n == 3 ? GL_RGB : GL_RGBA);
            glBindTexture(GL_TEXTURE_2D, id);
            glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
            glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
            stbi_image_free(data);
        } else {
            std::cout << "TEXTURE FAILED: " << filename << std::endl;
            stbi_image_free(data);
        }
        return id;
    }
};