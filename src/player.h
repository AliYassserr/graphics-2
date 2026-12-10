#ifndef PLAYER_H
#define PLAYER_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "camera.h"
#include "scene.h"

const float PLAYER_SPEED = 2.5f;
const float PLAYER_EYE_HEIGHT = 1.6f;
const float PLAYER_RADIUS = 0.3f;
const float PLAYER_MODEL_SCALE = 0.005f;

class Player
{
public:
    glm::vec3 Position;
    float Yaw;
    float MovementSpeed;
    float EyeHeight;
    float Radius;
    float ModelScale;

    Player(glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f), float yaw = YAW) : MovementSpeed(PLAYER_SPEED), EyeHeight(PLAYER_EYE_HEIGHT), Radius(PLAYER_RADIUS), ModelScale(PLAYER_MODEL_SCALE)
    {
        Position = position;
        Yaw = yaw;
    }

    void Spawn(const Scene& scene)
    {
        Position = scene.playerStart;
        Yaw = scene.playerStartYawDeg;
    }

    glm::vec3 GetFront() const
    {
        glm::vec3 front;
        front.x = cos(glm::radians(Yaw));
        front.y = 0.0f;
        front.z = sin(glm::radians(Yaw));
        return glm::normalize(front);
    }

    glm::vec3 GetRight() const
    {
        return glm::normalize(glm::cross(GetFront(), glm::vec3(0.0f, 1.0f, 0.0f)));
    }

    glm::vec3 GetEyePosition() const
    {
        return Position + glm::vec3(0.0f, EyeHeight, 0.0f);
    }

    void ProcessKeyboard(Camera_Movement direction, float deltaTime)
    {
        float velocity = MovementSpeed * deltaTime;
        if (direction == FORWARD)
            Position += GetFront() * velocity;
        if (direction == BACKWARD)
            Position -= GetFront() * velocity;
        if (direction == LEFT)
            Position -= GetRight() * velocity;
        if (direction == RIGHT)
            Position += GetRight() * velocity;
    }

    void ProcessTurn(float yawDelta)
    {
        Yaw += yawDelta;
    }

    void ClampToBounds(const Bounds& bounds)
    {
        Position.x = glm::clamp(Position.x, bounds.minX + Radius, bounds.maxX - Radius);
        Position.z = glm::clamp(Position.z, bounds.minZ + Radius, bounds.maxZ - Radius);
    }

    glm::mat4 GetModelMatrix() const
    {
        glm::mat4 model = glm::mat4(1.0f);
        model = glm::translate(model, Position);
        model = glm::rotate(model, glm::radians(90.0f - Yaw), glm::vec3(0.0f, 1.0f, 0.0f));
        model = glm::scale(model, glm::vec3(ModelScale));
        return model;
    }
};
#endif
