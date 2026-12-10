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

static void framebufferSizeCallback(GLFWwindow*, int width, int height) {
    glViewport(0, 0, width, height);
}

static void processInput(GLFWwindow* window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
        glfwSetWindowShouldClose(window, true);
    }
}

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

    Shader shader("../shaders/basic.vert", "../shaders/basic.frag");
    std::vector<Scene> scenes(2);
    buildDinoScene(scenes[0]);
    scenes[1].name = "Egypt (stand-in)";
    SceneObject obelisk;
    obelisk.name = "Obelisk";
    obelisk.modelPath = "../assets/models/egypt/obelisk/obelisk.obj";
    obelisk.scale = glm::vec3(0.35f);
    obelisk.horrorAnimates = true;
    scenes[1].objects.push_back(obelisk);

    std::map<std::string, std::unique_ptr<Model>> models;
    for (const Scene& s : scenes)
        for (const SceneObject& object : s.objects)
            if (!models.count(object.modelPath))
                models[object.modelPath] = std::make_unique<Model>(object.modelPath);

    Model playerModel("../assets/models/player/player.obj");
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
        for (const SceneObject& object : scene.objects) {
            shader.setMat4("model", objectModelMatrix(object));
            shader.setVec3("tint", object.tint * flicker);
            models[object.modelPath]->Draw(shader);
        }

        if (g_thirdPerson || g_viewMode != VIEW_NORMAL) {
            shader.setMat4("model", player.GetModelMatrix());
            shader.setVec3("tint", glm::vec3(flicker));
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