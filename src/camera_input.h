#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "camera.h"
#include "player.h"
#include "scene.h"
#include "view_modes.h"
#include "interaction.h"
#include "horror.h"
#include "scene_switch.h"

const float ARROW_TURN_SPEED = 90.0f;
const float THIRD_PERSON_DISTANCE = 2.5f;
const float THIRD_PERSON_HEIGHT = 2.0f;
const float THIRD_PERSON_SHOULDER = 0.5f;
const float THIRD_PERSON_PITCH = -12.0f;
const float THIRD_PERSON_MIN_PITCH = -35.0f;
const float THIRD_PERSON_MAX_PITCH = 5.0f;

inline bool g_thirdPerson = false;
inline float g_thirdPersonPitch = THIRD_PERSON_PITCH;
inline float g_firstPersonPitch = 0.0f;
inline bool g_interactPressed = false;

inline void playerKeyCallback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/)
{
    if (action != GLFW_PRESS) return;
    if (interactionActive() && key != GLFW_KEY_ESCAPE && key != GLFW_KEY_H && key != GLFW_KEY_TAB) return;

    switch (key) {
    case GLFW_KEY_ESCAPE:
        glfwSetWindowShouldClose(window, true);
        break;

    case GLFW_KEY_H:
        g_horror = !g_horror;
        break;

    case GLFW_KEY_TAB:
        g_switchPressed = true;
        break;

    case GLFW_KEY_E:
        g_interactPressed = true;
        break;

    case GLFW_KEY_C:
        g_thirdPerson = !g_thirdPerson;
        break;

    case GLFW_KEY_1:
        setViewMode(VIEW_TOP, g_thirdPerson);
        break;

    case GLFW_KEY_2:
        setViewMode(VIEW_FRONT, g_thirdPerson);
        break;

    case GLFW_KEY_3:
        setViewMode(VIEW_SIDE, g_thirdPerson);
        break;

    case GLFW_KEY_4:
        setViewMode(VIEW_NORMAL, g_thirdPerson);
        break;
    }
}

inline void processPlayerInput(GLFWwindow* window, Player& player, Camera& camera, Scene& scene, float deltaTime)
{
    const Bounds& bounds = scene.bounds;
    if (!interactionActive()) {
        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) player.ProcessKeyboard(FORWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) player.ProcessKeyboard(BACKWARD, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) player.ProcessKeyboard(RIGHT, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) player.ProcessKeyboard(LEFT, deltaTime);
        player.ClampToBounds(bounds);

        float turn = ARROW_TURN_SPEED * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) player.ProcessTurn(-turn);
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) player.ProcessTurn(turn);
        float pitchDelta = 0.0f;
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) pitchDelta += turn;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) pitchDelta -= turn;
        if (g_thirdPerson)
            g_thirdPersonPitch = glm::clamp(g_thirdPersonPitch + pitchDelta, THIRD_PERSON_MIN_PITCH, THIRD_PERSON_MAX_PITCH);
        else
            g_firstPersonPitch = glm::clamp(g_firstPersonPitch + pitchDelta, -89.0f, 89.0f);
    }

    if (g_thirdPerson) {
        camera.FollowThirdPerson(player.Position, player.Yaw, g_thirdPersonPitch, THIRD_PERSON_DISTANCE, THIRD_PERSON_HEIGHT, THIRD_PERSON_SHOULDER);
        camera.Position.x = glm::clamp(camera.Position.x, bounds.minX, bounds.maxX);
        camera.Position.z = glm::clamp(camera.Position.z, bounds.minZ, bounds.maxZ);
    }
    else {
        camera.FollowFirstPerson(player.GetEyePosition(), player.Yaw, g_firstPersonPitch);
    }

    if (g_interactPressed) {
        g_interactPressed = false;
        if (!interactionActive()) {
            g_viewMode = VIEW_NORMAL;
            startInteraction(scene, player, camera);
        }
    }
    updateInteraction(scene, camera, deltaTime);
}
