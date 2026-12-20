#include "Geometry.h"
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <vector>

namespace {
/**
 * @tparam T Tipo vettoriale GLM dell’attributo.
 * @param buffer Identificatore del buffer da generare.
 * @param values Vettori da trasferire alla GPU.
 *
 * Crea il buffer e trasferisce i dati alla GPU.
 */
template<typename T>
void uploadBuffer(GLuint& buffer, const std::vector<T>& values) {
    glGenBuffers(1, &buffer);
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glBufferData(GL_ARRAY_BUFFER, values.size() * sizeof(T), values.data(), GL_STATIC_DRAW);
}

template<typename T>
void bindAttribute(GLuint buffer, GLuint location) {
    glBindBuffer(GL_ARRAY_BUFFER, buffer);
    glVertexAttribPointer(location, T::length(), GL_FLOAT, GL_FALSE, sizeof(T), nullptr);
    glEnableVertexAttribArray(location);
}
}

Geometry::Geometry(const MeshData& data) {
    if (data.indices.size() > (std::numeric_limits<GLsizei>::max)())
        throw std::length_error("Troppi indici per una chiamata di disegno");
    if (data.indices.size() % 3 != 0)
        throw std::invalid_argument("Triangolo incompleto");
    for (const auto index : data.indices) {
        if (index >= data.vertices.size())
            throw std::out_of_range("Indice di vertice fuori dalla mesh");
    }
    indexCount_ = static_cast<GLsizei>(data.indices.size());

    if (!data.vertices.empty()) {
        boundsMin_ = boundsMax_ = data.vertices.front().position;
        for (const Vertex& vertex : data.vertices) {
            boundsMin_ = glm::min(boundsMin_, vertex.position);
            boundsMax_ = glm::max(boundsMax_, vertex.position);
        }
    }

    std::vector<glm::vec3> positions;
    std::vector<glm::vec3> normals;
    std::vector<glm::vec2> texCoords;

    positions.reserve(data.vertices.size());
    normals.reserve(data.vertices.size());
    texCoords.reserve(data.vertices.size());

    for (const Vertex& vertex : data.vertices) {
        positions.push_back(vertex.position);
        normals.push_back(vertex.normal);
        texCoords.push_back(vertex.texCoord);
    }

    glGenVertexArrays(1, &vao_);
    glBindVertexArray(vao_);

    uploadBuffer(vboPosition_, positions);
    uploadBuffer(vboNormal_, normals);
    uploadBuffer(vboTexCoord_, texCoords);

    glGenBuffers(1, &ebo_);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 data.indices.size() * sizeof(unsigned int),
                 data.indices.data(), GL_STATIC_DRAW);
    bindMeshAttributes();

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Geometry::bindMeshAttributes() const {
    bindAttribute<glm::vec3>(vboPosition_, 0);
    bindAttribute<glm::vec3>(vboNormal_, 2);
    bindAttribute<glm::vec2>(vboTexCoord_, 3);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
}

Geometry::~Geometry() {
    glDeleteBuffers(1, &ebo_);
    glDeleteBuffers(1, &vboTexCoord_);
    glDeleteBuffers(1, &vboNormal_);
    glDeleteBuffers(1, &vboPosition_);
    glDeleteVertexArrays(1, &vao_);
}

void Geometry::draw() const {
    glBindVertexArray(vao_);
    glDrawElements(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr);
}

Geometry::InstancedDraw::InstancedDraw(
    const Geometry& geometry, const std::vector<InstanceData>& instances)
    : indexCount_(geometry.indexCount_) {
    if (instances.size() > (std::numeric_limits<GLsizei>::max)())
        throw std::length_error("Troppe istanze per una chiamata di disegno");
    instanceCount_ = static_cast<GLsizei>(instances.size());

    glGenVertexArrays(1, &vao_);
    glBindVertexArray(vao_);
    geometry.bindMeshAttributes();
    uploadBuffer(instanceBuffer_, instances);

    for (GLuint column = 0; column < 4; ++column) {
        const auto offset = offsetof(InstanceData, worldMatrix) + column * sizeof(glm::vec4);
        glVertexAttribPointer(4 + column, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData),
                              reinterpret_cast<const void*>(offset));
        glEnableVertexAttribArray(4 + column);
        glVertexAttribDivisor(4 + column, 1);
    }
    glVertexAttribPointer(8, 4, GL_FLOAT, GL_FALSE, sizeof(InstanceData),
                         reinterpret_cast<const void*>(offsetof(InstanceData, color)));
    glEnableVertexAttribArray(8);
    glVertexAttribDivisor(8, 1);

    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

Geometry::InstancedDraw::~InstancedDraw() {
    glDeleteVertexArrays(1, &vao_);
    glDeleteBuffers(1, &instanceBuffer_);
}

void Geometry::InstancedDraw::draw() const {
    glBindVertexArray(vao_);
    glDrawElementsInstanced(GL_TRIANGLES, indexCount_, GL_UNSIGNED_INT, nullptr, instanceCount_);
}
