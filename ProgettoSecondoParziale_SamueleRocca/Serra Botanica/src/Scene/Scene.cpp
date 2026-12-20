#include "Scene.h"
#include <limits>
#include <stdexcept>

std::size_t Scene::addGeometry(const MeshData& data) {
    geometries_.push_back(std::make_unique<Geometry>(data));
    return geometries_.size() - 1;
}
std::size_t Scene::addObject(const std::string& name) {
    Object object;
    object.name = name;
    objects_.push_back(std::move(object));
    return objects_.size() - 1;
}
std::size_t Scene::addPart(std::size_t objectIndex, std::size_t geometryIndex,
                           const std::string& name, const glm::mat4& source) {
    if (geometryIndex >= geometries_.size()) throw std::out_of_range("Geometry inesistente");
    auto& object = objects_.at(objectIndex);
    Instance part;
    part.geometryIndex = geometryIndex;
    part.name = name;
    part.sourceTransform = source;
    object.instances.push_back(std::move(part));
    return object.instances.size() - 1;
}
void Scene::updateWorldMatrices() {
    for (Object& obj : objects_) {
        for (Instance& part : obj.instances)
            part.worldMatrix = obj.modelMatrix() * part.sourceTransform * part.modelMatrix();
    }
}

std::size_t Scene::duplicateObject(std::size_t sourceObjectId)
{
    Object copia = objects_.at(sourceObjectId);

    copia.name += " (copia)";

    objects_.push_back(std::move(copia));

    return objects_.size() - 1;
}

void Scene::centerObjectPivot(std::size_t id) {
    Object& obj = objects_.at(id);
    glm::vec3 lo(std::numeric_limits<float>::max());
    glm::vec3 hi(std::numeric_limits<float>::lowest());
    bool found = false;
    for (const Instance& part : obj.instances) {
        const Geometry& g = geometry(part.geometryIndex);
        if (!g.hasIndexedVertices()) continue;
        const glm::mat4 local = part.sourceTransform * part.modelMatrix();
        const Aabb bounds = Aabb{g.boundsMin(), g.boundsMax()}.transformed(local);
        lo = glm::min(lo, bounds.min);
        hi = glm::max(hi, bounds.max);
        found = true;
    }
    if (!found) return;
    obj.setPivotKeepingGeometry(0.5f * (lo + hi));
}
