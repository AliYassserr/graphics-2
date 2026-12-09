#pragma once
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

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
    glm::vec3 interactCamTargetOffset{0.0f, 1.0f, 0.0f};
    glm::vec3 tint{1.0f};
    glm::vec3 animOffset{0.0f};
    glm::vec3 animRotationDeg{0.0f};
    float animScale = 1.0f;
    float animTime = 0.0f;
    bool animating = false;
    glm::vec3 horrorOffset{0.0f};
    glm::vec3 horrorRotationDeg{0.0f};
    float horrorScale = 1.0f;
};

inline glm::mat4 objectModelMatrix(const SceneObject& o) {
    glm::mat4 m(1.0f);
    m = glm::translate(m, o.position + o.animOffset + o.horrorOffset);
    glm::vec3 r = o.rotationDeg + o.animRotationDeg + o.horrorRotationDeg;
    m = glm::rotate(m, glm::radians(r.y), glm::vec3(0.0f, 1.0f, 0.0f));
    m = glm::rotate(m, glm::radians(r.x), glm::vec3(1.0f, 0.0f, 0.0f));
    m = glm::rotate(m, glm::radians(r.z), glm::vec3(0.0f, 0.0f, 1.0f));
    m = glm::scale(m, o.scale * o.animScale * o.horrorScale);
    return m;
}

inline glm::vec3 objectYawRotate(const SceneObject& o, const glm::vec3& v) {
    glm::mat4 r = glm::rotate(glm::mat4(1.0f), glm::radians(o.rotationDeg.y), glm::vec3(0.0f, 1.0f, 0.0f));
    return glm::vec3(r * glm::vec4(v, 0.0f));
}

inline glm::vec3 interactCamPosition(const SceneObject& o) {
    return o.position + objectYawRotate(o, o.interactCamOffset);
}

inline glm::vec3 interactCamTarget(const SceneObject& o) {
    return o.position + objectYawRotate(o, o.interactCamTargetOffset);
}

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
    float playerStartYawDeg = -90.0f;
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
