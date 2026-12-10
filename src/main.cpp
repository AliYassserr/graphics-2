#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include "shader.h"
#include "model.h"
#include "camera_input.h"
#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <iostream>
#include <map>
#include <vector>
#include <memory>
#include <string>
#include "environment.h"

static void framebufferSizeCallback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

static void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}
static void sendLights(Shader& shader, const Scene& scene, float flicker)
{
    glm::vec3 dc = scene.dirLight.color * scene.dirLight.intensity * flicker * 0.5f;
    shader.setVec3("dirLight.direction", scene.dirLight.direction);
    shader.setVec3("dirLight.ambient", dc * 0.2f);
    shader.setVec3("dirLight.diffuse", dc);
    shader.setVec3("dirLight.specular", scene.dirLight.color * scene.dirLight.intensity * flicker);

    for (int i = 0; i < 4; i++)
    {
        std::string p = "pointLights[" + std::to_string(i) + "].";
        if (i < (int)scene.pointLights.size())
        {
            const PointLight& l = scene.pointLights[i];
            glm::vec3 c = l.color * l.intensity * flicker * 0.5f;
            shader.setVec3(p + "position", l.position);
            shader.setFloat(p + "constant", l.constant);
            shader.setFloat(p + "linear", l.linear);
            shader.setFloat(p + "quadratic", l.quadratic);
            shader.setVec3(p + "ambient", c * 0.2f);
            shader.setVec3(p + "diffuse", c);
            shader.setVec3(p + "specular", l.color * l.intensity * flicker);
        }
        else
        {
            shader.setVec3(p + "position", glm::vec3(0.0f));
            shader.setFloat(p + "constant", 1.0f);
            shader.setFloat(p + "linear", 0.0f);
            shader.setFloat(p + "quadratic", 0.0f);
            shader.setVec3(p + "ambient", glm::vec3(0.0f));
            shader.setVec3(p + "diffuse", glm::vec3(0.0f));
            shader.setVec3(p + "specular", glm::vec3(0.0f));
        }
    }

    if (!scene.spotLights.empty())
    {
        const SpotLight& l = scene.spotLights[0];
        glm::vec3 c = l.color * l.intensity * flicker * 0.5f;
        shader.setVec3("spotLight.position", l.position);
        shader.setVec3("spotLight.direction", l.direction);
        shader.setFloat("spotLight.cutOff", glm::cos(glm::radians(l.cutOffDeg)));
        shader.setFloat("spotLight.outerCutOff", glm::cos(glm::radians(l.outerCutOffDeg)));
        shader.setFloat("spotLight.constant", l.constant);
        shader.setFloat("spotLight.linear", l.linear);
        shader.setFloat("spotLight.quadratic", l.quadratic);
        shader.setVec3("spotLight.ambient", c * 0.2f);
        shader.setVec3("spotLight.diffuse", c);
        shader.setVec3("spotLight.specular", l.color * l.intensity * flicker);
    }
    else
    {
        shader.setVec3("spotLight.position", glm::vec3(0.0f));
        shader.setVec3("spotLight.direction", glm::vec3(0.0f, -1.0f, 0.0f));
        shader.setFloat("spotLight.cutOff", 1.0f);
        shader.setFloat("spotLight.outerCutOff", 0.9f);
        shader.setFloat("spotLight.constant", 1.0f);
        shader.setFloat("spotLight.linear", 0.0f);
        shader.setFloat("spotLight.quadratic", 0.0f);
        shader.setVec3("spotLight.ambient", glm::vec3(0.0f));
        shader.setVec3("spotLight.diffuse", glm::vec3(0.0f));
        shader.setVec3("spotLight.specular", glm::vec3(0.0f));
    }
}
static float g_lightLevel = 1.0f;
int main() {
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Museum", nullptr, nullptr);
    if (!window) {
        std::cerr << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebufferSizeCallback);
    glfwSetKeyCallback(window, playerKeyCallback);
    glfwSwapInterval(1);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Failed to load OpenGL functions" << std::endl;
        glfwTerminate();
        return -1;
    }

    std::cout << "OpenGL " << glGetString(GL_VERSION) << std::endl;

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 330");

    int fbWidth, fbHeight;
    glfwGetFramebufferSize(window, &fbWidth, &fbHeight);
    glViewport(0, 0, fbWidth, fbHeight);
    glEnable(GL_DEPTH_TEST);

    Shader shader("shaders/museum.vert", "shaders/museum.frag");    std::vector<Scene> scenes(2);
    buildDinoScene(scenes[0]);
    buildEgyptScene(scenes[1]);
    std::vector<Environment> environments;
    environments.emplace_back(scenes[0], "floor_rock.jpg", "wall_moss.jpg");
    environments.emplace_back(scenes[1], "floor_sand.jpg", "wall_sandstone.jpg");

    std::map<std::string, std::unique_ptr<Model>> models;
    for (const Scene& s : scenes)
        for (const SceneObject& object : s.objects)
            if (!models.count(object.modelPath))
                models[object.modelPath] = std::make_unique<Model>(object.modelPath);

    Model playerModel("assets/models/player/player.obj");
    Player player;
    player.Spawn(scenes[0]);
    Camera camera;

    double lastTime = glfwGetTime();

    while (!glfwWindowShouldClose(window)) {
        double now = glfwGetTime();
        float deltaTime = static_cast<float>(now - lastTime);
        lastTime = now;

        float time = static_cast<float>(now);
        processInput(window);
        updateSceneSwitch(scenes, player);
        Scene& scene = scenes[g_activeScene];
        processPlayerInput(window, player, camera, scene, deltaTime);
        if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) g_lightLevel += deltaTime;
        if (glfwGetKey(window, GLFW_KEY_K) == GLFW_PRESS) g_lightLevel -= deltaTime;
        g_lightLevel = glm::clamp(g_lightLevel, 0.0f, 2.0f);
        updateHorrorObjects(scene, time);

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        drawViewButtons(g_thirdPerson);
        drawInteractionHint(scene, player);
        drawSceneStatus(scene);

        glClearColor(0.08f, 0.08f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

                shader.use();
        int width, height;
        glfwGetFramebufferSize(window, &width, &height);
        float aspect = height > 0 ? (float)width / (float)height : 1.0f;
        glm::mat4 projection = getProjectionMatrix(scene.bounds, aspect);
        glm::mat4 view = interactionActive() ? interactionViewMatrix() : getViewMatrix(camera, scene.bounds);
        view = applyCameraShake(view, time);
        float flicker = horrorFlicker(time);
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);
        shader.setVec3("viewPos", interactionActive() ? g_interactEye : camera.Position);
        float pulse = 0.9f + 0.1f * sin(time * 1.3f);
        sendLights(shader, scene, flicker * g_lightLevel * pulse);        for (const SceneObject& object : scene.objects) {
            shader.setMat4("model", objectModelMatrix(object));
            shader.setVec3("tint", object.tint);
            models[object.modelPath]->Draw(shader);
        }
        environments[g_activeScene].Draw(shader, g_viewMode == VIEW_NORMAL);

        if (g_thirdPerson || g_viewMode != VIEW_NORMAL) {
            shader.setMat4("model", player.GetModelMatrix());
            shader.setVec3("tint", glm::vec3(1.0f));
            playerModel.Draw(shader);
        }
        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwTerminate();
    return 0;
}
