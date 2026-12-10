#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include "scene.h"

const float SHAKE_AMOUNT = 0.04f;
const float SHAKE_ROLL_DEGREES = 1.5f;
const float HORROR_TURN_DEGREES = 20.0f;
const float HORROR_LIFT = 0.15f;
const float HORROR_PULSE = 0.06f;

inline bool g_horror = false;

inline glm::mat4 applyCameraShake(const glm::mat4& view, float time)
{
    if (!g_horror)
        return view;

    glm::vec3 offset;
    offset.x = SHAKE_AMOUNT * (sin(time * 23.0f) + 0.5f * sin(time * 41.0f));
    offset.y = SHAKE_AMOUNT * (sin(time * 29.0f + 1.0f) + 0.5f * sin(time * 37.0f));
    offset.z = 0.0f;
    float roll = SHAKE_ROLL_DEGREES * sin(time * 17.0f);

    glm::mat4 shake = glm::translate(glm::mat4(1.0f), offset);
    shake = glm::rotate(shake, glm::radians(roll), glm::vec3(0.0f, 0.0f, 1.0f));
    return shake * view;
}

inline float horrorFlicker(float time)
{
    if (!g_horror)
        return 1.0f;

    float flicker = 0.55f + 0.25f * sin(time * 7.0f) + 0.15f * sin(time * 23.0f);
    if (fmod(time, 1.4f) > 1.3f)
        flicker = 0.1f;
    return glm::clamp(flicker, 0.05f, 1.0f);
}

inline void resetHorrorObjects(Scene& scene)
{
    for (SceneObject& object : scene.objects) {
        object.horrorOffset = glm::vec3(0.0f);
        object.horrorRotationDeg = glm::vec3(0.0f);
        object.horrorScale = 1.0f;
    }
}

inline void updateHorrorObjects(Scene& scene, float time)
{
    if (!g_horror) {
        resetHorrorObjects(scene);
        return;
    }

    for (int i = 0; i < (int)scene.objects.size(); i++) {
        SceneObject& object = scene.objects[i];
        if (!object.horrorAnimates || object.animating)
            continue;

        float phase = i * 1.7f;
        object.horrorRotationDeg.y = HORROR_TURN_DEGREES * sin(time * 1.3f + phase);
        object.horrorOffset.y = HORROR_LIFT * fabs(sin(time * 2.0f + phase));
        object.horrorScale = 1.0f + HORROR_PULSE * sin(time * 3.0f + phase);
    }
}
