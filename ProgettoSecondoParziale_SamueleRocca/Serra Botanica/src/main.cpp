#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <algorithm>
#include <cstdlib>
#include <exception>
#include <iostream>
#include "ShapeGenerator.h"
#include "Scene.h"
#include "NavigationCollision.h"
#include "Shader.h"
#include "Camera.h"
#include "Renderer.h"
#include "GuiLayer.h"
#include "GreenhouseBuilder.h"
#include "InputController.h"

/**
 * @return Zero alla chiusura regolare, un codice diverso da zero in caso di errore.
 *
 * Inizializza il contesto OpenGL, prepara la visita e aggiorna input, scena e interfaccia
 * fino alla chiusura della finestra. Rilascia le risorse grafiche prima del contesto.
 */
int main() {
    if (!glfwInit()) return -1;
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    GLFWwindow* window = glfwCreateWindow(1100,750,"Serra botanica",nullptr,nullptr);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }
    glfwSwapInterval(1);
    glEnable(GL_DEPTH_TEST);

    int exitCode = EXIT_SUCCESS;
    try {
        Scene scene;
        Camera camera;

        std::size_t cubeGeometry = scene.addGeometry(ShapeGenerator::cube());
        std::size_t sphereGeometry = scene.addGeometry(ShapeGenerator::sphere());
        std::size_t cylinderGeometry = scene.addGeometry(ShapeGenerator::cylinder());
        LightingSettings lighting;
        lighting.lights = GreenhouseBuilder::creaScenaSerra(
            scene, cubeGeometry, sphereGeometry, cylinderGeometry);
        Shader shader("shaders/objects.vert", "shaders/objects.frag",
                      "shaders/lighting.glsl", lighting.shaderDefines());
        Renderer renderer(shader, lighting.lights.size());
        scene.updateWorldMatrices();
        renderer.prepareInstancing(scene);
        const auto obstacles = buildCollisionBounds(scene);

        constexpr float eyeHeight = 1.55f;
        camera.position = glm::vec3(0.0f, eyeHeight, GreenhouseBuilder::zPartenzaVisita);
        camera.target = glm::vec3(0.0f, eyeHeight, 0.0f);
        camera.fovDegrees = 55.0f;

        GuiLayer gui(window);
        constexpr VisitorBody visitorBody{0.0f, 1.70f, 0.25f};
        InputController input(camera, visitorBody);
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

        constexpr float MAX_FRAME_DELTA_SECONDS = 0.3f;
        constexpr glm::vec3 backgroundColor(0.12f, 0.16f, 0.22f);
        double lastTime = glfwGetTime();

        while (!glfwWindowShouldClose(window)) {
            glfwPollEvents();
            const double time = glfwGetTime();
            const float dt = std::clamp(static_cast<float>(time - lastTime),
                                        0.0f, MAX_FRAME_DELTA_SECONDS);
            lastTime = time;
            input.update(window, camera, dt, obstacles);
            if (glfwWindowShouldClose(window)) break;

            int width, height;
            glfwGetFramebufferSize(window, &width, &height);
            if (width < 2 || height < 2) {
                glfwWaitEventsTimeout(0.1);
                lastTime = glfwGetTime();
                continue;
            }

            gui.beginFrame();
            if (input.settingsOpen()) {
                gui.drawSettings(lighting, renderer.skyboxAvailable());
            } else {
                GuiLayer::drawVisitControls();
            }
            renderer.setSkyboxEnabled(gui.showCubemap());

            glViewport(0, 0, width, height);
            glClearColor(backgroundColor.r, backgroundColor.g, backgroundColor.b, 1.0f);
            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

            const float aspect = static_cast<float>(width) / static_cast<float>(height);
            const Camera visitCamera = input.visitView(camera);
            renderer.draw(scene, visitCamera, aspect, gui.wireframe(),
                          gui.showTextures(), backgroundColor, lighting);
            gui.drawLightMarkers(lighting, visitCamera, aspect);
            gui.render();
            glfwSwapBuffers(window);
        }
    } catch (const std::exception& error) {
        std::cerr << "Serra botanica: " << error.what() << '\n';
        exitCode = EXIT_FAILURE;
    }
    glfwDestroyWindow(window);
    glfwTerminate();
    return exitCode;
}
