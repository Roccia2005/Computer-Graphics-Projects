#include "InputController.h"

#include "VisitControls.h"
#include <algorithm>

namespace {
constexpr float VISIT_SPEED = 4.0f;
constexpr float MOUSE_SENSITIVITY = 0.0015f;
constexpr float CROUCH_DROP = 0.50f;
constexpr float CROUCH_DURATION = 0.25f;

/**
 * @param window Finestra GLFW della visita.
 * @param binding Comando con tasto principale ed eventuale alternativa.
 * @return Vero se almeno uno dei tasti associati è premuto.
 */
bool keyDown(GLFWwindow* window, const VisitControls::KeyBinding& binding) {
    return glfwGetKey(window, binding.primary) == GLFW_PRESS ||
           (binding.alternative && glfwGetKey(window, *binding.alternative) == GLFW_PRESS);
}

/**
 * @param window Finestra GLFW della visita.
 * @param binding Comando con tasto principale ed eventuale alternativa.
 * @param previous Stato precedente, aggiornato con la lettura corrente.
 * @return Vero solo al passaggio da tasto rilasciato a premuto.
 */
bool keyPressed(GLFWwindow* window, const VisitControls::KeyBinding& binding, bool& previous) {
    const bool down = keyDown(window, binding);
    const bool pressed = down && !previous;
    previous = down;
    return pressed;
}
}

InputController::InputController(const Camera& initialVisitCamera, VisitorBody body)
    : initialVisitCamera_(initialVisitCamera), body_(body) {}

Camera InputController::visitView(const Camera& camera) const {
    Camera view = camera;
    view.setPosition(camera.position + glm::vec3(0.0f, visit_.eyeOffset, 0.0f));
    return view;
}

void InputController::updateVisit(GLFWwindow* window, Camera& camera, float dt,
                                  bool crouchPressed, bool resetPressed,
                                  const std::vector<Aabb>& obstacles) {
    if (!glfwGetWindowAttrib(window, GLFW_FOCUSED)) {
        visit_.mouseReady = false;
        visit_.wasUnfocused = true;
        return;
    }
    if (visit_.wasUnfocused) {
        dt = 0.0f;
        visit_.wasUnfocused = false;
    }

    if (resetPressed) {
        camera = initialVisitCamera_;
        visit_.crouched = false;
        visit_.eyeOffset = 0.0f;
        visit_.mouseReady = false;
        return;
    }

    double mouseX = 0.0, mouseY = 0.0;
    glfwGetCursorPos(window, &mouseX, &mouseY);
    if (visit_.mouseReady &&
        (mouseX != visit_.lastMouseX || mouseY != visit_.lastMouseY)) {
        camera.rotateFreeLook(static_cast<float>(mouseX - visit_.lastMouseX),
                              static_cast<float>(mouseY - visit_.lastMouseY),
                              MOUSE_SENSITIVITY);
    }
    visit_.lastMouseX = mouseX;
    visit_.lastMouseY = mouseY;
    visit_.mouseReady = true;

    const bool forward = keyDown(window, VisitControls::forward);
    const bool backward = keyDown(window, VisitControls::backward);
    const bool left = keyDown(window, VisitControls::left);
    const bool right = keyDown(window, VisitControls::right);
    const glm::vec2 direction(static_cast<float>(forward) - static_cast<float>(backward),
                              static_cast<float>(right) - static_cast<float>(left));
    const float magnitude = glm::length(direction);
    if (magnitude > 0.0f) {
        const glm::vec2 localStep = direction * (VISIT_SPEED * dt / magnitude);
        const glm::vec2 desired = camera.horizontalDisplacement(localStep.x, localStep.y);
        const glm::vec2 start(camera.position.x, camera.position.z);
        camera.setHorizontalPosition(moveWithCollisions(start, desired, body_, obstacles));
    }

    if (crouchPressed) visit_.crouched = !visit_.crouched;
    const float targetOffset = visit_.crouched ? -CROUCH_DROP : 0.0f;
    const float maxStep = (CROUCH_DROP / CROUCH_DURATION) * dt;
    visit_.eyeOffset += std::clamp(targetOffset - visit_.eyeOffset, -maxStep, maxStep);
}

void InputController::update(GLFWwindow* window, Camera& camera, float dt,
                             const std::vector<Aabb>& obstacles) {
    const bool tabPressed = keyPressed(window, VisitControls::settings, previousTab_);
    const bool escapePressed = keyPressed(window, VisitControls::escape, previousEscape_);
    const bool crouchPressed = keyPressed(window, VisitControls::crouch, visit_.previousCrouch);
    const bool resetPressed = keyPressed(window, VisitControls::reset, visit_.previousReset);

    if (tabPressed || (escapePressed && settingsOpen_)) {
        settingsOpen_ = !settingsOpen_;
        glfwSetInputMode(window, GLFW_CURSOR,
                         settingsOpen_ ? GLFW_CURSOR_NORMAL : GLFW_CURSOR_DISABLED);
        visit_.mouseReady = false;
        return;
    }
    if (escapePressed) {
        glfwSetWindowShouldClose(window, GLFW_TRUE);
        return;
    }
    if (!settingsOpen_) updateVisit(window, camera, dt, crouchPressed, resetPressed, obstacles);
}
