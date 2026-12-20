#pragma once
#include "Aabb.h"
#include "Geometry.h"
#include "Material.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <memory>
#include <string>
#include <vector>
#include <cstddef>

class Transform {
public:
    glm::vec3 position() const { return position_; }
    glm::vec3 rotation() const { return rotation_; }
    glm::vec3 scale() const { return scale_; }
    glm::vec3 pivot() const { return pivot_; }
    const glm::mat4& modelMatrix() const { return modelMatrix_; }

    /** Imposta traslazione, rotazione in gradi e scala con un solo aggiornamento. */
    void setTRS(glm::vec3 position, glm::vec3 rotation = glm::vec3(0.0f),
                glm::vec3 scale = glm::vec3(1.0f)) {
        position_ = position;
        rotation_ = rotation;
        scale_ = scale;
        updateModelMatrix();
    }

    /** Cambia il perno mantenendo i valori di traslazione, rotazione e scala. */
    void setPivot(glm::vec3 pivot) {
        pivot_ = pivot;
        updateModelMatrix();
    }

    /** Compensa la traslazione per mantenere la geometria nella stessa posizione. */
    void setPivotKeepingGeometry(glm::vec3 pivot) {
        const glm::mat3 linear(modelMatrix_);
        position_ += (glm::mat3(1.0f) - linear) * (pivot_ - pivot);
        setPivot(pivot);
    }

private:
    glm::vec3 position_{0.0f};
    glm::vec3 rotation_{0.0f};
    glm::vec3 scale_{1.0f};
    glm::vec3 pivot_{0.0f};
    glm::mat4 modelMatrix_{1.0f};

    void updateModelMatrix() {
        glm::mat4 m(1.0f);
        m = glm::translate(m, position_);
        m = glm::translate(m, pivot_);
        m = glm::rotate(m, glm::radians(rotation_.z), glm::vec3(0, 0, 1));
        m = glm::rotate(m, glm::radians(rotation_.y), glm::vec3(0, 1, 0));
        m = glm::rotate(m, glm::radians(rotation_.x), glm::vec3(1, 0, 0));
        m = glm::scale(m, scale_);
        modelMatrix_ = glm::translate(m, -pivot_);
    }
};

enum class InstancingGroup { None, Fern, FlowerRoomTiles, ShelfRoomTiles };

struct Instance : Transform {
    std::size_t geometryIndex = 0;
    std::string name;
    std::string materialName;
    glm::vec3 color{1.0f};
    Material material;
    InstancingGroup instancingGroup = InstancingGroup::None;
    glm::mat4 sourceTransform{1.0f};
    glm::mat4 worldMatrix{1.0f};
};

struct Object : Transform {
    std::string name;
    std::vector<Instance> instances;

    /**
     * @param min Vertice minimo in coordinate locali.
     * @param max Vertice massimo in coordinate locali.
     *
     * Registra un volume di collisione solidale con l’oggetto.
     */
    void addCollisionBox(const glm::vec3& min, const glm::vec3& max) {
        collisionBoxes_.push_back({min, max});
    }

    /**
     * @return Volumi di collisione nello spazio locale dell’oggetto.
     */
    const std::vector<Aabb>& collisionBoxes() const {
        return collisionBoxes_;
    }

private:
    std::vector<Aabb> collisionBoxes_;
};

class Scene {
public:
    /**
     * @param data Vertici e indici dei triangoli.
     * @return Indice della geometria riutilizzabile dalle istanze.
     *
     * Carica la mesh sulla GPU e ne conserva la proprietà nella scena.
     */
    std::size_t addGeometry(const MeshData& data);
    /**
     * @param name Nome del nuovo oggetto.
     * @return Indice del nuovo oggetto.
     *
     * Crea un oggetto senza parti con trasformazione identità.
     */
    std::size_t addObject(const std::string& name);
    /**
     * @param objectIndex Indice dell’oggetto nella scena.
     * @param geometryIndex Indice della geometria condivisa.
     * @param name Nome della parte.
     * @param sourceTransform Trasformazione cumulativa del nodo importato.
     * @return Indice della parte nella raccolta delle istanze dell’oggetto.
     *
     * Associa una geometria esistente all’oggetto indicato.
     */
    std::size_t addPart(std::size_t objectIndex, std::size_t geometryIndex,
                        const std::string& name,
                        const glm::mat4& sourceTransform = glm::mat4(1.0f));
    /**
     * @param index Indice nella scena.
     * @return Riferimento all’oggetto selezionato. Un indice non valido genera un’eccezione.
     */
    Object& object(std::size_t index) { return objects_.at(index); }
    /**
     * @param index Indice nella scena.
     * @return Riferimento all’oggetto selezionato. Un indice non valido genera un’eccezione.
     */
    const Object& object(std::size_t index) const { return objects_.at(index); }
    /**
     * @return Numero di oggetti presenti nella scena.
     */
    std::size_t objectCount() const { return objects_.size(); }
    /**
     * @param index Indice nella scena.
     * @return Geometria condivisa in sola lettura. Un indice non valido genera un’eccezione.
     */
    const Geometry& geometry(std::size_t index) const { return *geometries_.at(index); }
    /**
     * Compone le trasformazioni di oggetto, nodo e parte. Va richiamato dopo le modifiche e prima
     * del disegno.
     */
    void updateWorldMatrices();
    /**
     * @param sourceObjectId Indice dell’oggetto da duplicare.
     * @return Indice della copia.
     *
     * Copia parti e volumi di collisione condividendo geometrie e texture.
     */
    std::size_t duplicateObject(std::size_t sourceObjectId);
    /**
     * @param objectIndex Indice dell’oggetto nella scena.
     *
     * Centra il perno sui limiti delle parti indicizzate preservando la posizione della geometria.
     */
    void centerObjectPivot(std::size_t objectIndex);
private:
    std::vector<std::unique_ptr<Geometry>> geometries_;
    std::vector<Object> objects_;
};
