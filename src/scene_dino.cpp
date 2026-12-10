#include "scene.h"

static SceneObject makeObject(const std::string& name, const std::string& folder, glm::vec3 position, float rotationY, float scale)
{
    SceneObject object;
    object.name = name;
    object.modelPath = "assets/models/dino/" + folder + "/" + folder + ".obj";
    object.position = position;
    object.rotationDeg = glm::vec3(0.0f, rotationY, 0.0f);
    object.scale = glm::vec3(scale);
    return object;
}

static void makeInteractive(SceneObject& object, InteractionType type, float range, float angleDeg, glm::vec3 camOffset, glm::vec3 camTargetOffset)
{
    object.interaction = type;
    object.interactRange = range;
    object.interactAngleDeg = angleDeg;
    object.interactCamOffset = camOffset;
    object.interactCamTargetOffset = camTargetOffset;
}

void buildDinoScene(Scene& scene)
{
    scene.name = "Dinosaurs";
    scene.groundHalfSize = 10.0f;
    scene.bounds = Bounds();
    scene.playerStart = glm::vec3(0.0f, 0.0f, 8.0f);
    scene.playerStartYawDeg = -90.0f;
    scene.objects.clear();

    SceneObject trex = makeObject("T-Rex skeleton", "trex", glm::vec3(0.0f, 0.0f, -5.0f), 90.0f, 1.0f);
    makeInteractive(trex, InteractionType::Scale, 6.0f, 30.0f, glm::vec3(-10.0f, 2.6f, 0.0f), glm::vec3(0.0f, 2.0f, 0.0f));
    scene.objects.push_back(trex);
    SceneObject triceratops = makeObject("Triceratops skull", "triceratops", glm::vec3(-6.5f, 0.0f, -1.0f), 45.0f, 0.35f);
    triceratops.horrorAnimates = true;
    scene.objects.push_back(triceratops);
    SceneObject fossil = makeObject("Fossil skeleton", "fossil", glm::vec3(7.0f, 0.0f, -1.0f), 90.0f, 0.5f);
    makeInteractive(fossil, InteractionType::ColorChange, 4.0f, 35.0f, glm::vec3(0.0f, 1.8f, -4.2f), glm::vec3(0.0f, 0.9f, 0.0f));
    scene.objects.push_back(fossil);
    SceneObject volcano = makeObject("Volcano", "volcano", glm::vec3(-6.5f, 0.0f, 4.5f), 0.0f, 1.5f);
    makeInteractive(volcano, InteractionType::Rotate, 4.0f, 40.0f, glm::vec3(2.6f, 2.4f, 2.6f), glm::vec3(0.0f, 0.3f, 0.0f));
    scene.objects.push_back(volcano);
    SceneObject ammonite = makeObject("Ammonite", "ammonite", glm::vec3(5.0f, 0.0f, 4.5f), 0.0f, 4.0f);
    ammonite.horrorAnimates = true;
    scene.objects.push_back(ammonite);
    SceneObject egg = makeObject("Dinosaur egg", "egg", glm::vec3(6.5f, 0.0f, 4.5f), 0.0f, 0.06f);
    egg.horrorAnimates = true;
    scene.objects.push_back(egg);
    SceneObject bench = makeObject("Bench", "bench", glm::vec3(0.0f, 0.0f, 3.0f), 0.0f, 0.55f);
    makeInteractive(bench, InteractionType::Translate, 3.0f, 40.0f, glm::vec3(0.0f, 1.6f, 3.2f), glm::vec3(0.0f, 0.4f, 0.0f));
    scene.objects.push_back(bench);
    scene.objects.push_back(makeObject("Rope barrier", "rope_barrier", glm::vec3(0.0f, 0.0f, -1.5f), 0.0f, 0.6f));
    SceneObject plants = makeObject("Plants", "plants", glm::vec3(-7.0f, 0.0f, -7.5f), 0.0f, 0.4f);
    plants.horrorAnimates = true;
    scene.objects.push_back(plants);
    SceneObject sign = makeObject("Museum sign", "museum_sign", glm::vec3(4.5f, 0.0f, -9.2f), -90.0f, 0.4f);
    sign.horrorAnimates = true;
    scene.objects.push_back(sign);
        scene.pointLights.clear();
    scene.spotLights.clear();

    scene.dirLight.direction = glm::vec3(0.2f, -1.0f, 0.3f);
    scene.dirLight.color = glm::vec3(0.75f, 0.85f, 1.0f);
    scene.dirLight.intensity = 0.8f;

    PointLight lava;
    lava.position = glm::vec3(-6.5f, 2.2f, 4.5f);
    lava.color = glm::vec3(1.0f, 0.4f, 0.1f);
    lava.intensity = 3.0f;
    scene.pointLights.push_back(lava);

    SpotLight exhibit;
    exhibit.position = glm::vec3(0.0f, 5.5f, -2.0f);
    exhibit.direction = glm::normalize(glm::vec3(0.0f, -5.5f, -3.0f));
    exhibit.color = glm::vec3(1.0f, 0.95f, 0.85f);
    exhibit.intensity = 3.5f;
    scene.spotLights.push_back(exhibit);
}
