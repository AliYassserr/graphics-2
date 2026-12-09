#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>

enum class InteractionType { None, Translate, Rotate, Scale, ColorChange };

struct SceneObject {
    std::string name;
    std::string modelPath;
    glm::vec3 position{0.0f};
    glm::vec3 rotationDeg{0.0f};
    glm::vec3 scale{1.0f};
    bool transparent = false;
    bool horrorAnimates = false;
    InteractionType interaction = InteractionType::None;
    float interactRange = 3.0f;
    float interactAngleDeg = 45.0f;
    glm::vec3 interactCamOffset{0.0f, 1.5f, 3.0f};
    glm::vec3 interactCamTarget{0.0f};
    glm::vec3 tint{1.0f};
    glm::vec3 animOffset{0.0f};
    glm::vec3 animRotationDeg{0.0f};
    float animScale = 1.0f;
    float animTime = 0.0f;
    bool animating = false;
};

struct DirLight {
    glm::vec3 direction{-0.3f, -1.0f, -0.2f};
    glm::vec3 color{1.0f};
    float intensity = 1.0f;
};

struct PointLight {
    glm::vec3 position{0.0f};
    glm::vec3 color{1.0f};
    float intensity = 1.0f;
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
};

struct SpotLight {
    glm::vec3 position{0.0f};
    glm::vec3 direction{0.0f, -1.0f, 0.0f};
    glm::vec3 color{1.0f};
    float intensity = 1.0f;
    float cutOffDeg = 12.5f;
    float outerCutOffDeg = 17.5f;
    float constant = 1.0f;
    float linear = 0.09f;
    float quadratic = 0.032f;
};

struct Bounds {
    float minX = -10.0f;
    float maxX = 10.0f;
    float minZ = -10.0f;
    float maxZ = 10.0f;
};

struct Scene {
    std::string name;
    std::vector<SceneObject> objects;
    std::string groundTexture;
    float groundHalfSize = 10.0f;
    Bounds bounds;
    glm::vec3 playerStart{0.0f, 0.0f, 8.0f};
    DirLight dirLight;
    std::vector<PointLight> pointLights;
    std::vector<SpotLight> spotLights;
};

struct GameState {
    int activeScene = 0;
    bool horror = false;
    float time = 0.0f;
};

void buildEgyptScene(Scene& scene);
void buildDinoScene(Scene& scene);
