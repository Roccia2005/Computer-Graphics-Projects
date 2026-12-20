#pragma once

#include <string>
#include <vector>
#include <glm/vec3.hpp>

enum class ShadingMode { Flat = 0, Gouraud = 1, Phong = 2 };
enum class SpecularModel { Phong = 0, BlinnPhong = 1 };

struct Downlight {
    glm::vec3 position{0.0f};
    float intensity = 1.60f;
};

struct LightingSettings {
    std::vector<Downlight> lights;
    ShadingMode shading = ShadingMode::Phong;
    SpecularModel specular = SpecularModel::Phong;

    std::string shaderDefines() const {
        return "#define DOWNLIGHT_COUNT " + std::to_string(lights.size()) + "\n"
               "#define SHADING_FLAT " + std::to_string(static_cast<int>(ShadingMode::Flat)) + "\n"
               "#define SHADING_GOURAUD " + std::to_string(static_cast<int>(ShadingMode::Gouraud)) + "\n"
               "#define SPECULAR_BLINN_PHONG " + std::to_string(static_cast<int>(SpecularModel::BlinnPhong)) + "\n";
    }
};
