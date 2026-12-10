#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include "imgui.h"
#include "camera.h"
#include "player.h"
#include "scene.h"

enum Interaction_State {
    INTERACT_IDLE,
    INTERACT_MOVING_IN,
    INTERACT_PLAYING,
    INTERACT_MOVING_OUT
};

const float INTERACT_MOVE_TIME = 1.0f;
const float INTERACT_PLAY_TIME = 3.0f;
const float INTERACT_PI = 3.14159265f;
const float TRANSLATE_DISTANCE = 1.2f;
const float ROTATE_DEGREES = 360.0f;
const float SCALE_AMOUNT = 0.3f;
const glm::vec3 GLOW_COLOR = glm::vec3(1.0f, 0.35f, 0.2f);

inline Interaction_State g_interactState = INTERACT_IDLE;
inline int g_interactObject = -1;
inline float g_interactTimer = 0.0f;
inline glm::vec3 g_interactStartEye = glm::vec3(0.0f);
inline glm::vec3 g_interactStartTarget = glm::vec3(0.0f);
inline glm::vec3 g_interactEye = glm::vec3(0.0f);
inline glm::vec3 g_interactTarget = glm::vec3(0.0f);

inline bool interactionActive()
{
    return g_interactState != INTERACT_IDLE;
}

inline float smoothStep(float t)
{
    t = glm::clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

inline int findInteractable(const Scene& scene, const Player& player)
{
    int best = -1;
    float bestDistance = 1.0e9f;
    for (int i = 0; i < (int)scene.objects.size(); i++) {
        const SceneObject& object = scene.objects[i];
        if (object.interaction == InteractionType::None)
            continue;

        glm::vec3 toObject = object.position - player.Position;
        toObject.y = 0.0f;
        float distance = glm::length(toObject);
        if (distance > object.interactRange)
            continue;

        if (distance > 0.001f) {
            float cosAngle = glm::dot(glm::normalize(toObject), player.GetFront());
            if (cosAngle < cos(glm::radians(object.interactAngleDeg)))
                continue;
        }

        if (distance < bestDistance) {
            bestDistance = distance;
            best = i;
        }
    }
    return best;
}

inline void resetObject(SceneObject& object)
{
    object.animOffset = glm::vec3(0.0f);
    object.animRotationDeg = glm::vec3(0.0f);
    object.animScale = 1.0f;
    object.tint = glm::vec3(1.0f);
    object.animTime = 0.0f;
    object.animating = false;
}

inline void animateObject(SceneObject& object, float progress)
{
    float wave = sin(progress * INTERACT_PI);

    switch (object.interaction) {
    case InteractionType::Translate:
        object.animOffset = objectYawRotate(object, glm::vec3(TRANSLATE_DISTANCE * wave, 0.0f, 0.0f));
        break;

    case InteractionType::Rotate:
        object.animRotationDeg.y = ROTATE_DEGREES * progress;
        break;

    case InteractionType::Scale:
        object.animScale = 1.0f + SCALE_AMOUNT * wave;
        break;

    case InteractionType::ColorChange:
        object.tint = glm::mix(glm::vec3(1.0f), GLOW_COLOR, wave);
        break;

    default:
        break;
    }
}

inline void startInteraction(Scene& scene, const Player& player, const Camera& camera)
{
    if (interactionActive())
        return;

    int index = findInteractable(scene, player);
    if (index < 0)
        return;

    g_interactObject = index;
    g_interactState = INTERACT_MOVING_IN;
    g_interactTimer = 0.0f;
    g_interactStartEye = camera.Position;
    g_interactStartTarget = camera.Position + camera.Front;
    g_interactEye = g_interactStartEye;
    g_interactTarget = g_interactStartTarget;
    scene.objects[index].animating = true;
}

inline void updateInteraction(Scene& scene, const Camera& camera, float deltaTime)
{
    if (!interactionActive())
        return;

    SceneObject& object = scene.objects[g_interactObject];
    glm::vec3 objectEye = interactCamPosition(object);
    glm::vec3 objectTarget = interactCamTarget(object);
    glm::vec3 normalEye = camera.Position;
    glm::vec3 normalTarget = camera.Position + camera.Front;

    g_interactTimer += deltaTime;

    if (g_interactState == INTERACT_MOVING_IN) {
        float t = smoothStep(g_interactTimer / INTERACT_MOVE_TIME);
        g_interactEye = glm::mix(g_interactStartEye, objectEye, t);
        g_interactTarget = glm::mix(g_interactStartTarget, objectTarget, t);
        if (g_interactTimer >= INTERACT_MOVE_TIME) {
            g_interactState = INTERACT_PLAYING;
            g_interactTimer = 0.0f;
        }
    }
    else if (g_interactState == INTERACT_PLAYING) {
        g_interactEye = objectEye;
        g_interactTarget = objectTarget;
        object.animTime = g_interactTimer;
        animateObject(object, glm::min(g_interactTimer / INTERACT_PLAY_TIME, 1.0f));
        if (g_interactTimer >= INTERACT_PLAY_TIME) {
            resetObject(object);
            g_interactState = INTERACT_MOVING_OUT;
            g_interactTimer = 0.0f;
        }
    }
    else if (g_interactState == INTERACT_MOVING_OUT) {
        float t = smoothStep(g_interactTimer / INTERACT_MOVE_TIME);
        g_interactEye = glm::mix(objectEye, normalEye, t);
        g_interactTarget = glm::mix(objectTarget, normalTarget, t);
        if (g_interactTimer >= INTERACT_MOVE_TIME) {
            g_interactState = INTERACT_IDLE;
            g_interactObject = -1;
            g_interactTimer = 0.0f;
        }
    }
}

inline void cancelInteraction(Scene& scene)
{
    if (interactionActive())
        resetObject(scene.objects[g_interactObject]);
    g_interactState = INTERACT_IDLE;
    g_interactObject = -1;
    g_interactTimer = 0.0f;
}

inline glm::mat4 interactionViewMatrix()
{
    return glm::lookAt(g_interactEye, g_interactTarget, glm::vec3(0.0f, 1.0f, 0.0f));
}

inline void drawInteractionHint(const Scene& scene, const Player& player)
{
    const char* text = nullptr;
    if (interactionActive())
        text = scene.objects[g_interactObject].name.c_str();
    else {
        int index = findInteractable(scene, player);
        if (index >= 0)
            text = scene.objects[index].name.c_str();
    }
    if (text == nullptr)
        return;

    ImGuiIO& io = ImGui::GetIO();
    ImGui::SetNextWindowPos(ImVec2(io.DisplaySize.x * 0.5f, io.DisplaySize.y - 20.0f), ImGuiCond_Always, ImVec2(0.5f, 1.0f));
    ImGui::Begin("Interact", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoInputs);
    if (interactionActive())
        ImGui::Text("Interacting with %s", text);
    else
        ImGui::Text("Press E to interact with %s", text);
    ImGui::End();
}
