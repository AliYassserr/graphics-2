#pragma once
#include <vector>
#include "imgui.h"
#include "player.h"
#include "scene.h"
#include "interaction.h"
#include "horror.h"

inline int g_activeScene = 0;
inline bool g_switchPressed = false;

inline void updateSceneSwitch(std::vector<Scene>& scenes, Player& player)
{
    if (!g_switchPressed)
        return;
    g_switchPressed = false;

    if (scenes.size() < 2)
        return;

    cancelInteraction(scenes[g_activeScene]);
    resetHorrorObjects(scenes[g_activeScene]);

    g_activeScene = (g_activeScene + 1) % (int)scenes.size();
    player.Spawn(scenes[g_activeScene]);
}

inline void drawSceneStatus(const Scene& scene)
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x - 10.0f, 10.0f), ImGuiCond_Always, ImVec2(1.0f, 0.0f));
    ImGui::Begin("Status", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoInputs);
    ImGui::Text("Hall: %s  (Tab to switch)", scene.name.c_str());
    ImGui::Text("Horror: %s  (H)", g_horror ? "ON" : "off");
    ImGui::End();
}
