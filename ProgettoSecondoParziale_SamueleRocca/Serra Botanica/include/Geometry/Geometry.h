#pragma once
#include "MeshData.h"
#include <glad/glad.h>
#include <vector>

class Geometry {
public:
    struct InstanceData {
        glm::mat4 worldMatrix;
        glm::vec4 color;
    };

    class InstancedDraw {
    public:
        InstancedDraw(const Geometry& geometry, const std::vector<InstanceData>& instances);
        ~InstancedDraw();
        InstancedDraw(const InstancedDraw&) = delete;
        InstancedDraw& operator=(const InstancedDraw&) = delete;

        void draw() const;

    private:
        GLuint vao_ = 0;
        GLuint instanceBuffer_ = 0;
        GLsizei indexCount_ = 0;
        GLsizei instanceCount_ = 0;
    };

    /**
     * @param data Vertici e indici dei triangoli.
     *
     * Verifica gli indici prima di caricare posizioni, normali e coordinate UV nei buffer OpenGL.
     */
    explicit Geometry(const MeshData& data);
    /**
     * Rilascia i buffer e il VAO con il contesto OpenGL ancora attivo.
     */
    ~Geometry();
    /**
     * Vieta la copia per evitare il doppio rilascio delle risorse.
     */
    Geometry(const Geometry&) = delete;
    /**
     * Vieta l’assegnazione per copia per preservare la proprietà esclusiva delle risorse.
     */
    Geometry& operator=(const Geometry&) = delete;

    /**
     * Disegna i triangoli indicizzati con il programma OpenGL attivo.
     */
    void draw() const;

    /**
     * @return Vero se la geometria contiene almeno un triangolo indicizzato.
     */
    bool hasIndexedVertices() const { return indexCount_ != 0; }
    /**
     * @return Estremo minimo dei vertici nello spazio locale, o l’origine se la mesh è vuota.
     */
    const glm::vec3& boundsMin() const { return boundsMin_; }
    /**
     * @return Estremo massimo dei vertici nello spazio locale, o l’origine se la mesh è vuota.
     */
    const glm::vec3& boundsMax() const { return boundsMax_; }

private:
    void bindMeshAttributes() const;

    GLuint vao_ = 0;
    GLuint vboPosition_ = 0;
    GLuint vboNormal_ = 0;
    GLuint vboTexCoord_ = 0;
    GLuint ebo_ = 0;
    GLsizei indexCount_ = 0;
    glm::vec3 boundsMin_{0.0f};
    glm::vec3 boundsMax_{0.0f};
};
