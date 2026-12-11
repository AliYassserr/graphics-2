#include "scene.h"

static SceneObject makeObject(const std::string& name, const std::string& folder, glm::vec3 position, float rotationY, float scale)
{
    SceneObject object;
    object.name = name;
    object.modelPath = "assets/models/egypt/" + folder + "/" + folder + ".obj";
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

void buildEgyptScene(Scene& scene)
{
    scene.name = "Ancient Egypt";
    scene.groundHalfSize = 10.0f;
    scene.bounds = Bounds();
    scene.playerStart = glm::vec3(0.0f, 0.0f, 8.0f);
    scene.playerStartYawDeg = -90.0f;
    scene.objects.clear();

    SceneObject sarcophagus = makeObject("Sarcophagus", "sarcophagus", glm::vec3(0.0f, 0.0f, -6.0f), 0.0f, 0.5f);
    makeInteractive(sarcophagus, InteractionType::Translate, 5.0f, 35.0f, glm::vec3(0.0f, 1.8f, 4.5f), glm::vec3(0.0f, 1.5f, 0.0f));
    scene.objects.push_back(sarcophagus);

    SceneObject anubis = makeObject("Anubis statue", "anubis", glm::vec3(-5.0f, 0.0f, -2.0f), 45.0f, 1.0f);
    makeInteractive(anubis, InteractionType::ColorChange, 4.0f, 35.0f, glm::vec3(0.0f, 1.6f, 3.0f), glm::vec3(0.0f, 1.0f, 0.0f));
    scene.objects.push_back(anubis);

    SceneObject eye = makeObject("Udjat eye", "udjat_eye", glm::vec3(0.0f, 1.5f, -9.5f), 0.0f, 3.0f);
    makeInteractive(eye, InteractionType::Scale, 5.0f, 40.0f, glm::vec3(0.0f, 0.8f, 4.0f), glm::vec3(0.0f, 0.75f, 0.0f));
    scene.objects.push_back(eye);

    SceneObject mask = makeObject("Tutankhamun mask", "tut_mask", glm::vec3(6.0f, 0.35f, -4.0f), 0.0f, 0.01f);
    makeInteractive(mask, InteractionType::Rotate, 4.0f, 35.0f, glm::vec3(0.0f, 1.6f, 3.5f), glm::vec3(0.0f, 0.6f, 0.0f));
    scene.objects.push_back(mask);

    SceneObject obelisk = makeObject("Obelisk", "obelisk", glm::vec3(-8.0f, 0.0f, -8.0f), 0.0f, 0.35f);
    obelisk.horrorAnimates = true;
    scene.objects.push_back(obelisk);

    SceneObject jar = makeObject("Canopic jar", "canopic_jar", glm::vec3(-6.0f, 0.0f, 3.0f), 0.0f, 0.08f);
    jar.horrorAnimates = true;
    scene.objects.push_back(jar);

    SceneObject column = makeObject("Egyptian column", "egyptian_column", glm::vec3(6.0f, 0.0f, 3.0f), 0.0f, 0.5f);
    column.horrorAnimates = true;
    scene.objects.push_back(column);

    SceneObject papyrus = makeObject("Papyrus", "papyrus", glm::vec3(-9.5f, 0.6f, 0.0f), 90.0f, 0.6f);
    papyrus.horrorAnimates = true;
    scene.objects.push_back(papyrus);

    SceneObject glassCase = makeObject("Glass case", "glass_case", glm::vec3(6.0f, 0.0f, -4.0f), 0.0f, 1.0f);
    glassCase.transparent = true;
    scene.objects.push_back(glassCase);
        scene.dirLight.direction = glm::vec3(-0.3f, -1.0f, -0.4f);
    scene.dirLight.color = glm::vec3(1.0f, 0.95f, 0.85f);
    scene.dirLight.intensity = 1.0f;

    PointLight torch;
    torch.position = glm::vec3(-5.0f, 2.5f, -2.0f);
    torch.color = glm::vec3(1.0f, 0.55f, 0.2f);
    torch.intensity = 2.0f;
    scene.pointLights.push_back(torch);

    SpotLight exhibit;
    exhibit.position = glm::vec3(0.0f, 5.0f, -6.0f);
    exhibit.direction = glm::vec3(0.0f, -1.0f, 0.0f);
    exhibit.color = glm::vec3(1.0f);
    exhibit.intensity = 3.0f;
    scene.spotLights.push_back(exhibit);
}