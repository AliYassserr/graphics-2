#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "camera.h"

const float ARROW_TURN_SPEED = 90.0f;

inline void processCameraInput(GLFWwindow* window, Camera& camera, float deltaTime)
{
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) camera.ProcessKeyboard(RIGHT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) camera.ProcessKeyboard(LEFT, deltaTime);

    float turn = ARROW_TURN_SPEED * deltaTime;
    float yawDelta = 0.0f;
    float pitchDelta = 0.0f;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) yawDelta -= turn;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) yawDelta += turn;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) pitchDelta += turn;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) pitchDelta -= turn;
    if (yawDelta != 0.0f || pitchDelta != 0.0f)
        camera.ProcessTurn(yawDelta, pitchDelta);
}
