#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include "imgui.h"
#include "camera.h"
#include "scene.h"

enum View_Mode {
    VIEW_NORMAL,
    VIEW_TOP,
    VIEW_FRONT,
    VIEW_SIDE
};

const float VIEW_FOV = 45.0f;
const float NEAR_PLANE = 0.1f;
const float FAR_PLANE = 100.0f;
const float VIEW_SCENE_HEIGHT = 10.0f;
const float VIEW_DISTANCE = 40.0f;
const float VIEW_MARGIN = 1.1f;

inline View_Mode g_viewMode = VIEW_NORMAL;

inline glm::vec3 sceneCenter(const Bounds& bounds)
{
    return glm::vec3((bounds.minX + bounds.maxX) * 0.5f, VIEW_SCENE_HEIGHT * 0.5f, (bounds.minZ + bounds.maxZ) * 0.5f);
}

inline float orthoHalfHeight(const Bounds& bounds, float aspect)
{
    float halfX = (bounds.maxX - bounds.minX) * 0.5f;
    float halfZ = (bounds.maxZ - bounds.minZ) * 0.5f;
    float halfY = VIEW_SCENE_HEIGHT * 0.5f;

    if (g_viewMode == VIEW_TOP)
        return std::max(halfZ, halfX / aspect) * VIEW_MARGIN;
    if (g_viewMode == VIEW_FRONT)
        return std::max(halfY, halfX / aspect) * VIEW_MARGIN;
    return std::max(halfY, halfZ / aspect) * VIEW_MARGIN;
}

inline glm::mat4 getViewMatrix(Camera& camera, const Bounds& bounds)
{
    glm::vec3 center = sceneCenter(bounds);

    if (g_viewMode == VIEW_TOP)
        return glm::lookAt(glm::vec3(center.x, VIEW_DISTANCE, center.z), glm::vec3(center.x, 0.0f, center.z), glm::vec3(0.0f, 0.0f, -1.0f));
    if (g_viewMode == VIEW_FRONT)
        return glm::lookAt(glm::vec3(center.x, center.y, bounds.maxZ + VIEW_DISTANCE), center, glm::vec3(0.0f, 1.0f, 0.0f));
    if (g_viewMode == VIEW_SIDE)
        return glm::lookAt(glm::vec3(bounds.maxX + VIEW_DISTANCE, center.y, center.z), center, glm::vec3(0.0f, 1.0f, 0.0f));
    return camera.GetViewMatrix();
}

inline glm::mat4 getProjectionMatrix(const Bounds& bounds, float aspect)
{
    if (g_viewMode == VIEW_NORMAL)
        return glm::perspective(glm::radians(VIEW_FOV), aspect, NEAR_PLANE, FAR_PLANE);

    float orthoHalfH = orthoHalfHeight(bounds, aspect);
    float orthoHalfW = orthoHalfH * aspect;
    return glm::ortho(-orthoHalfW, orthoHalfW, -orthoHalfH, orthoHalfH, NEAR_PLANE, FAR_PLANE);
}

inline void setViewMode(View_Mode mode, bool& thirdPerson)
{
    if (mode == VIEW_NORMAL && g_viewMode == VIEW_NORMAL)
        thirdPerson = !thirdPerson;
    g_viewMode = mode;
}

inline void drawViewButtons(bool& thirdPerson)
{
    ImGui::SetNextWindowPos(ImVec2(10.0f, 10.0f), ImGuiCond_Always);
    ImGui::Begin("Views", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
    if (ImGui::Button("Top (1)")) setViewMode(VIEW_TOP, thirdPerson);
    ImGui::SameLine();
    if (ImGui::Button("Front (2)")) setViewMode(VIEW_FRONT, thirdPerson);
    ImGui::SameLine();
    if (ImGui::Button("Side (3)")) setViewMode(VIEW_SIDE, thirdPerson);
    ImGui::SameLine();
    if (ImGui::Button("Perspective (4)")) setViewMode(VIEW_NORMAL, thirdPerson);

    const char* name = "Perspective";
    if (g_viewMode == VIEW_TOP) name = "Top";
    if (g_viewMode == VIEW_FRONT) name = "Front";
    if (g_viewMode == VIEW_SIDE) name = "Side";
    ImGui::Text("View: %s   Camera: %s", name, thirdPerson ? "Third person" : "First person");
    ImGui::End();
}
