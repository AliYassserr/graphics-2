#include "scene.h"

static SceneObject makeObject(const std::string& name, const std::string& folder, glm::vec3 position, float rotationY, float scale)
{
    SceneObject object;
    object.name = name;
    object.modelPath = "../assets/models/dino/" + folder + "/" + folder + ".obj";
    object.position = position;
    object.rotationDeg = glm::vec3(0.0f, rotationY, 0.0f);
    object.scale = glm::vec3(scale);
    return object;
}

void buildDinoScene(Scene& scene)
{
    scene.name = "Dinosaurs";
    scene.groundHalfSize = 10.0f;
    scene.bounds = Bounds();
    scene.playerStart = glm::vec3(0.0f, 0.0f, 8.0f);
    scene.playerStartYawDeg = -90.0f;
    scene.objects.clear();

    scene.objects.push_back(makeObject("T-Rex skeleton", "trex", glm::vec3(0.0f, 0.0f, -5.0f), 90.0f, 1.0f));
    scene.objects.push_back(makeObject("Triceratops skull", "triceratops", glm::vec3(-6.5f, 0.0f, -1.0f), 45.0f, 0.35f));
    scene.objects.push_back(makeObject("Fossil skeleton", "fossil", glm::vec3(7.0f, 0.0f, -1.0f), 90.0f, 0.5f));
    scene.objects.push_back(makeObject("Volcano", "volcano", glm::vec3(-6.5f, 0.0f, 4.5f), 0.0f, 1.5f));
    scene.objects.push_back(makeObject("Ammonite", "ammonite", glm::vec3(5.0f, 0.0f, 4.5f), 0.0f, 4.0f));
    scene.objects.push_back(makeObject("Dinosaur egg", "egg", glm::vec3(6.5f, 0.0f, 4.5f), 0.0f, 0.06f));
    scene.objects.push_back(makeObject("Bench", "bench", glm::vec3(0.0f, 0.0f, 3.0f), 0.0f, 0.55f));
    scene.objects.push_back(makeObject("Rope barrier", "rope_barrier", glm::vec3(0.0f, 0.0f, -1.5f), 0.0f, 0.6f));
    scene.objects.push_back(makeObject("Plants", "plants", glm::vec3(-7.0f, 0.0f, -7.5f), 0.0f, 0.4f));
    scene.objects.push_back(makeObject("Museum sign", "museum_sign", glm::vec3(4.5f, 0.0f, -9.2f), -90.0f, 0.4f));
}
