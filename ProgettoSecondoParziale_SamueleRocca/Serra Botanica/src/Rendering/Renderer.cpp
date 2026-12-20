#include "Renderer.h"
#include "Texture2D.h"
#include <algorithm>
#include <glad/glad.h>
#include <stdexcept>
#include <string>
#include <utility>

namespace {
bool sameMaterialForInstancing(const Material& a, const Material& b) {
    return a.diffuseColor == b.diffuseColor &&
           a.specularColor == b.specularColor &&
           a.shininess == b.shininess &&
           a.uvTiling == b.uvTiling &&
           a.lighting == b.lighting &&
           a.opacity == b.opacity &&
           a.alphaCutoff == b.alphaCutoff &&
           a.fogFlatHalfSize == b.fogFlatHalfSize;
}
}

Renderer::UniformLocations::UniformLocations(const Shader& shader, std::size_t lightCount)
    : view(shader.findUniformLocation("uView")),
      projection(shader.findUniformLocation("uProjection")),
      cameraPosition(shader.findUniformLocation("uCameraPosition")),
      model(shader.findUniformLocation("uModel")),
      objectColor(shader.findUniformLocation("uObjectColor")),
      horizonFogColor(shader.findUniformLocation("uHorizonFogColor")),
      diffuseTexture(shader.findUniformLocation("uDiffuseTexture")),
      showTextures(shader.findUniformLocation("uShowTextures")),
      instanced(shader.findUniformLocation("uInstanced")),
      shadingMode(shader.findUniformLocation("uShadingMode")),
      specularModel(shader.findUniformLocation("uSpecularModel")),
      opacity(shader.findUniformLocation("uOpacity")),
      alphaCutoff(shader.findUniformLocation("uAlphaCutoff")),
      diffuseColor(shader.findUniformLocation("uDiffuseColor")),
      specularColor(shader.findUniformLocation("uSpecularColor")),
      shininess(shader.findUniformLocation("uShininess")),
      lighting(shader.findUniformLocation("uLighting")),
      uvTiling(shader.findUniformLocation("uUvTiling")),
      fogFlatHalfSize(shader.findUniformLocation("uFogFlatHalfSize")),
      useTexture(shader.findUniformLocation("uUseTexture")) {
    downlights.reserve(lightCount);
    for (std::size_t i = 0; i < lightCount; ++i) {
        const auto name = "uDownlights[" + std::to_string(i) + "]";
        downlights.push_back(shader.findUniformLocation(name.c_str()));
    }
}

Renderer::Renderer(const Shader& shader, std::size_t lightCount)
    : shader_(shader), uniforms_(shader, lightCount) {}

void Renderer::prepareInstancing(const Scene& scene) {
    struct PendingBatch {
        InstancingGroup group;
        std::size_t geometryIndex;
        Material material;
        std::vector<Geometry::InstanceData> instances;
    };
    std::vector<PendingBatch> pending;
    std::vector<const Instance*> individualParts;
    for (std::size_t i = 0; i < scene.objectCount(); ++i) {
        for (const auto& part : scene.object(i).instances) {
            const auto& material = part.material;
            if (part.instancingGroup == InstancingGroup::None ||
                material.opacity < 1.0f || material.diffuseTexture) {
                individualParts.push_back(&part);
                continue;
            }

            auto batch = std::find_if(pending.begin(), pending.end(), [&](const PendingBatch& entry) {
                return entry.group == part.instancingGroup &&
                       entry.geometryIndex == part.geometryIndex &&
                       sameMaterialForInstancing(entry.material, material);
            });
            const Geometry::InstanceData data{part.worldMatrix, glm::vec4(part.color, 1.0f)};
            if (batch == pending.end())
                pending.push_back({part.instancingGroup, part.geometryIndex, material, {data}});
            else
                batch->instances.push_back(data);
        }
    }

    std::vector<InstancedBatch> batches;
    batches.reserve(pending.size());
    for (const auto& entry : pending) {
        batches.push_back({entry.material, std::make_unique<Geometry::InstancedDraw>(
            scene.geometry(entry.geometryIndex), entry.instances)});
    }
    batches_ = std::move(batches);
    individualParts_ = std::move(individualParts);
    instancedScene_ = &scene;
}

void Renderer::draw(const Scene& scene, const Camera& camera, float aspect,
                    bool wireframe, bool showTextures, const glm::vec3& backgroundColor,
                    const LightingSettings& lighting) {
    const glm::mat4 projection = camera.projection(aspect);
    const glm::mat4 view = camera.view();
    if (skyboxEnabled()) skybox_.draw(view, projection);

    shader_.use();
    configureCamera(camera, view, projection);
    configureLighting(lighting);
    constexpr glm::vec3 skyHorizonColor(0.62f, 0.70f, 0.77f);
    shader_.setVec3(uniforms_.horizonFogColor, skyboxEnabled() ? skyHorizonColor : backgroundColor);
    shader_.setInt(uniforms_.diffuseTexture, 0);
    shader_.setInt(uniforms_.showTextures, showTextures ? 1 : 0);
    shader_.setInt(uniforms_.instanced, 0);

    glPolygonMode(GL_FRONT_AND_BACK, wireframe ? GL_LINE : GL_FILL);
    transparentParts_.clear();
    drawOpaqueAndCollectTransparent(scene, view, wireframe, showTextures, transparentParts_);
    if (instancedScene_ == &scene)
        drawInstanced(wireframe, showTextures);
    drawTransparent(scene, showTextures);
    glBindVertexArray(0);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void Renderer::configureCamera(const Camera& camera, const glm::mat4& view,
                               const glm::mat4& projection) const {
    shader_.setMatrix(uniforms_.view, view);
    shader_.setMatrix(uniforms_.projection, projection);
    shader_.setVec3(uniforms_.cameraPosition, camera.position);
}

void Renderer::configureLighting(const LightingSettings& lighting) const {
    if (lighting.lights.size() != uniforms_.downlights.size())
        throw std::invalid_argument("Il numero di lampade deve coincidere con quello dello shader.");

    for (std::size_t i = 0; i < lighting.lights.size(); ++i) {
        const auto& light = lighting.lights[i];
        shader_.setVec4(uniforms_.downlights[i], glm::vec4(light.position, light.intensity));
    }
    shader_.setInt(uniforms_.shadingMode, static_cast<int>(lighting.shading));
    shader_.setInt(uniforms_.specularModel, static_cast<int>(lighting.specular));
}

void Renderer::applyMaterial(const Material& m, bool wireframe, bool showTextures) const {
    const float alphaCutoff = wireframe ? 0.0f : m.alphaCutoff;
    const bool sampleTexture = m.diffuseTexture && (showTextures || alphaCutoff > 0.0f);
    shader_.setFloat(uniforms_.opacity, wireframe ? 1.0f : m.opacity);
    shader_.setFloat(uniforms_.alphaCutoff, alphaCutoff);
    shader_.setVec3(uniforms_.diffuseColor, m.diffuseColor);
    shader_.setVec3(uniforms_.specularColor, m.specularColor);
    shader_.setFloat(uniforms_.shininess, m.shininess);
    shader_.setInt(uniforms_.lighting, m.lighting ? 1 : 0);
    shader_.setVec2(uniforms_.uvTiling, m.uvTiling);
    shader_.setVec2(uniforms_.fogFlatHalfSize, m.fogFlatHalfSize);
    shader_.setInt(uniforms_.useTexture, sampleTexture ? 1 : 0);
    if (sampleTexture) m.diffuseTexture->bind(0);
}

void Renderer::drawInstance(const Scene& scene, const Instance& part,
                            bool wireframe, bool showTextures) const {
    shader_.setMatrix(uniforms_.model, part.worldMatrix);
    const auto& material = part.material;
    const bool useTextureWithoutTint = showTextures && material.diffuseTexture &&
                                       !material.tintDiffuseTexture;
    shader_.setVec3(uniforms_.objectColor, useTextureWithoutTint ? glm::vec3(1.0f) : part.color);
    applyMaterial(material, wireframe, showTextures);
    scene.geometry(part.geometryIndex).draw();
}

void Renderer::drawInstanced(bool wireframe, bool showTextures) const {
    if (batches_.empty()) return;

    shader_.setInt(uniforms_.instanced, 1);
    for (const auto& batch : batches_) {
        applyMaterial(batch.material, wireframe, showTextures);
        batch.geometry->draw();
    }
    shader_.setInt(uniforms_.instanced, 0);
}

void Renderer::drawOpaqueAndCollectTransparent(
    const Scene& scene, const glm::mat4& view, bool wireframe, bool showTextures,
    std::vector<TransparentPart>& transparent) const {
    const auto renderOrQueue = [&](const Instance& part) {
        if (!wireframe && part.material.opacity < 1.0f) {
            const auto& geometry = scene.geometry(part.geometryIndex);
            const glm::vec3 center = 0.5f * (geometry.boundsMin() + geometry.boundsMax());
            const float depth = (view * part.worldMatrix * glm::vec4(center, 1.0f)).z;
            transparent.push_back({&part, depth});
        } else {
            drawInstance(scene, part, wireframe, showTextures);
        }
    };
    if (instancedScene_ == &scene) {
        for (const auto* part : individualParts_)
            renderOrQueue(*part);
    } else {
        for (std::size_t i = 0; i < scene.objectCount(); ++i)
            for (const auto& part : scene.object(i).instances)
                renderOrQueue(part);
    }
}

void Renderer::drawTransparent(const Scene& scene, bool showTextures) {
    if (transparentParts_.empty()) return;

    std::stable_sort(transparentParts_.begin(), transparentParts_.end(),
        [](const TransparentPart& a, const TransparentPart& b) { return a.depth < b.depth; });
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);
    for (const auto& entry : transparentParts_)
        drawInstance(scene, *entry.part, false, showTextures);
    glDepthMask(GL_TRUE);
    glDisable(GL_BLEND);
}
