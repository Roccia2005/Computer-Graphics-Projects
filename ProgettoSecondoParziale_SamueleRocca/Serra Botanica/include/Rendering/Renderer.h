#pragma once

#include "Scene.h"
#include "Shader.h"
#include "Camera.h"
#include "LightingSettings.h"
#include "Skybox.h"
#include <cstddef>
#include <memory>
#include <vector>

class Renderer {
public:
    /**
     * @param shader Programma GLSL degli oggetti, valido per tutta la vita del renderer.
     * @param lightCount Numero di lampade usato per compilare lo shader.
     *
     * Conserva un riferimento allo shader della scena e inizializza il cielo.
     */
    Renderer(const Shader& shader, std::size_t lightCount);

    /**
     * Prepara i gruppi dopo il calcolo delle matrici mondo. Da richiamare se
     * cambiano parti, materiali o trasformazioni della scena.
     */
    void prepareInstancing(const Scene& scene);

    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param camera Camera della visita.
     * @param aspect Rapporto tra larghezza e altezza del framebuffer.
     * @param wireframe Vero per tracciare solo i bordi dei triangoli.
     * @param showTextures Vero per applicare il colore delle texture diffuse.
     * @param backgroundColor Colore di sfondo usato per la foschia senza skybox.
     * @param lighting Configurazione delle luci e dei modelli di illuminazione.
     *
     * Disegna il cielo e le parti opache, poi ordina le parti trasparenti dalla più lontana alla
     * più vicina.
     */
    void draw(const Scene& scene, const Camera& camera, float aspect, bool wireframe, bool showTextures,
              const glm::vec3& backgroundColor, const LightingSettings& lighting);

    /**
     * @param value Vero per richiedere il disegno della cubemap.
     *
     * Memorizza la preferenza di visualizzazione del cielo.
     */
    void setSkyboxEnabled(bool value) { skyboxEnabled_ = value; }
    /**
     * @return Vero se la cubemap è stata caricata correttamente.
     */
    bool skyboxAvailable() const { return skybox_.available(); }
    /**
     * @return Vero se la cubemap è disponibile e la sua visualizzazione è attiva.
     */
    bool skyboxEnabled() const { return skyboxEnabled_ && skyboxAvailable(); }

private:
    struct UniformLocations {
        UniformLocations(const Shader& shader, std::size_t lightCount);

        GLint view;
        GLint projection;
        GLint cameraPosition;
        GLint model;
        GLint objectColor;
        GLint horizonFogColor;
        GLint diffuseTexture;
        GLint showTextures;
        GLint instanced;
        GLint shadingMode;
        GLint specularModel;
        GLint opacity;
        GLint alphaCutoff;
        GLint diffuseColor;
        GLint specularColor;
        GLint shininess;
        GLint lighting;
        GLint uvTiling;
        GLint fogFlatHalfSize;
        GLint useTexture;
        std::vector<GLint> downlights;
    };

    struct InstancedBatch {
        Material material;
        std::unique_ptr<Geometry::InstancedDraw> geometry;
    };

    struct TransparentPart {
        const Instance* part;
        float depth;
    };

    void configureCamera(const Camera& camera, const glm::mat4& view,
                         const glm::mat4& projection) const;
    void configureLighting(const LightingSettings& lighting) const;
    void applyMaterial(const Material& material, bool wireframe, bool showTextures) const;
    void drawInstance(const Scene& scene, const Instance& part, bool wireframe, bool showTextures) const;
    void drawInstanced(bool wireframe, bool showTextures) const;
    void drawOpaqueAndCollectTransparent(
        const Scene& scene, const glm::mat4& view, bool wireframe, bool showTextures,
        std::vector<TransparentPart>& transparent) const;
    void drawTransparent(const Scene& scene, bool showTextures);

    const Shader& shader_;
    const UniformLocations uniforms_;
    Skybox skybox_;
    bool skyboxEnabled_ = false;
    const Scene* instancedScene_ = nullptr;
    std::vector<InstancedBatch> batches_;
    std::vector<const Instance*> individualParts_;
    std::vector<TransparentPart> transparentParts_;
};
