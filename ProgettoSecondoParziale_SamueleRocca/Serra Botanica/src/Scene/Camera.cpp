#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>
glm::mat4 Camera::view() const {
    return glm::lookAt(position,target,up);}
glm::mat4 Camera::projection(float aspect) const {
    return glm::perspective(glm::radians(fovDegrees),aspect,0.1f,600.0f);}
void Camera::setPosition(const glm::vec3& destination) {
    target += destination - position;
    position = destination;
}

void Camera::rotateFreeLook(float deltaX, float deltaY, float sensitivity) {
    glm::vec3 direction = target - position;
    float distance = glm::length(direction);
    if (distance < 1e-5f) { direction = glm::vec3(0, 0, -1); distance = 1.0f; }
    direction /= distance;
    float yaw = std::atan2(direction.z, direction.x);
    float pitch = std::asin(std::clamp(direction.y, -1.0f, 1.0f));
    yaw += deltaX * sensitivity;
    pitch = std::clamp(pitch - deltaY * sensitivity, -1.45f, 1.45f);
    const glm::vec3 front(std::cos(pitch) * std::cos(yaw),
                          std::sin(pitch),
                          std::cos(pitch) * std::sin(yaw));
    target = position + distance * glm::normalize(front);
}

glm::vec2 Camera::horizontalDisplacement(float forward, float right) const {
    const glm::vec2 direction(target.x - position.x, target.z - position.z);
    const float length = glm::length(direction);
    const glm::vec2 front = length > 1e-5f ? direction / length : glm::vec2(0.0f, -1.0f);
    const glm::vec2 side(-front.y, front.x);
    return front * forward + side * right;
}

void Camera::setHorizontalPosition(const glm::vec2& destination) {
    setPosition({destination.x, position.y, destination.y});
}
