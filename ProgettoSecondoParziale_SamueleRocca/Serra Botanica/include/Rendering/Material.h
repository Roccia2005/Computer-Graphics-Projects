#pragma once
#include <glm/glm.hpp>
#include <memory>
class Texture2D;

struct Material {
    glm::vec3 diffuseColor{1.0f};
    glm::vec3 specularColor{1.0f};
    float shininess=32.0f;
    glm::vec2 uvTiling{1.0f, 1.0f};
    bool lighting=true;
    std::shared_ptr<Texture2D> diffuseTexture;
    bool tintDiffuseTexture = true;
    float opacity = 1.0f;
    float alphaCutoff = 0.0f;
    glm::vec2 fogFlatHalfSize{0.0f};
};
