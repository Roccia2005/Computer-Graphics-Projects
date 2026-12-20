#pragma once

#include "Shader.h"
#include <string>

class Skybox {
public:
    /**
     * @param directory Cartella delle sei immagini quadrate della cubemap.
     *
     * Verifica le dimensioni delle sei facce prima di creare la cubemap. Se una faccia manca o non
     * è valida, disabilita il cielo.
     */
    explicit Skybox(const std::string& directory = "textures/skybox");
    /**
     * Rilascia la cubemap e i buffer del cielo con il contesto OpenGL ancora attivo.
     */
    ~Skybox();
    /**
     * Vieta la copia per evitare il doppio rilascio delle risorse.
     */
    Skybox(const Skybox&) = delete;
    /**
     * Vieta l’assegnazione per copia per preservare la proprietà esclusiva delle risorse.
     */
    Skybox& operator=(const Skybox&) = delete;

    /**
     * @return Vero se la cubemap è pronta per il disegno.
     */
    bool available() const { return cubemap_ != 0; }
    /**
     * @param view Matrice di vista della camera.
     * @param projection Matrice di proiezione prospettica.
     *
     * Disegna il cielo usando la sola rotazione della vista e ripristina lo stato OpenGL
     * precedente.
     */
    void draw(const glm::mat4& view, const glm::mat4& projection) const;

private:
    Shader shader_;
    const GLint viewRotationLocation_;
    const GLint projectionLocation_;
    const GLint cubemapLocation_;
    GLuint vao_ = 0;
    GLuint vbo_ = 0;
    GLuint cubemap_ = 0;
};
