#include "NavigationCollision.h"
#include "Scene.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace {
constexpr float MAX_SUBSTEP = 0.05f;
constexpr float CONTACT_SLIDE_FACTOR = 0.35f;

/**
 * @param position Posizione sul piano XZ.
 * @param axis Zero per X, uno per Z.
 * @param displacement Spostamento richiesto lungo l’asse.
 * @param body Intervallo verticale e raggio del visitatore.
 * @param obstacles Volumi di collisione in coordinate mondo.
 * @return Coordinata raggiunta lungo l’asse scelto.
 *
 * Limita il movimento al primo contatto con un ostacolo all’altezza del visitatore.
 */
float sweepAxis(const glm::vec2& position, int axis, float displacement,
                const VisitorBody& body, const std::vector<Aabb>& obstacles) {
    const float start = position[axis];
    if (displacement == 0.0f) return start;

    float end = start + displacement;
    const bool positive = displacement > 0.0f;
    const int transverseAxis = 1 - axis;
    const double transverse = position[transverseAxis];
    const double radiusSquared = static_cast<double>(body.radius) * body.radius;

    for (const Aabb& obstacle : obstacles) {
        if (body.maxY <= obstacle.min.y || body.minY >= obstacle.max.y) continue;

        const glm::dvec2 minimum(obstacle.min.x, obstacle.min.z);
        const glm::dvec2 maximum(obstacle.max.x, obstacle.max.z);
        const double closest = std::clamp(transverse, minimum[transverseAxis],
                                          maximum[transverseAxis]);
        const double gap = transverse - closest;
        const double reachSquared = radiusSquared - gap * gap;
        if (reachSquared <= 0.0) continue;

        const double reach = std::sqrt(reachSquared);
        const double edge = positive ? minimum[axis] - reach : maximum[axis] + reach;
        constexpr float infinity = std::numeric_limits<float>::infinity();
        const float contact = std::nextafter(static_cast<float>(edge), positive ? -infinity : infinity);
        if (positive && start <= edge) end = std::min(end, std::max(start, contact));
        if (!positive && start >= edge) end = std::max(end, std::min(start, contact));
    }

    return end;
}

/**
 * @param position Posizione sul piano XZ.
 * @param step Spostamento parziale sul piano XZ.
 * @param body Intervallo verticale e raggio del visitatore.
 * @param obstacles Volumi di collisione in coordinate mondo.
 * @return Posizione al termine del passo.
 *
 * Risolve prima lo spostamento lungo X e poi quello lungo Z.
 */
glm::vec2 sweepStep(glm::vec2 position, const glm::vec2& step,
                    const VisitorBody& body, const std::vector<Aabb>& obstacles) {
    position.x = sweepAxis(position, 0, step.x, body, obstacles);
    position.y = sweepAxis(position, 1, step.y, body, obstacles);
    return position;
}

/**
 * @param start Coordinata iniziale.
 * @param requested Coordinata richiesta.
 * @param reached Coordinata effettivamente raggiunta.
 * @return Fattore di scorrimento in base alla frazione percorsa prima del contatto.
 */
float slideScale(float start, float requested, float reached) {
    if (reached == requested) return 1.0f;

    const float fractionBeforeContact = (reached - start) / (requested - start);
    return glm::mix(CONTACT_SLIDE_FACTOR, 1.0f, fractionBeforeContact);
}
}

std::vector<Aabb> buildCollisionBounds(const Scene& scene) {
    std::vector<Aabb> bounds;
    for (std::size_t i = 0; i < scene.objectCount(); ++i) {
        const Object& object = scene.object(i);
        for (const Aabb& box : object.collisionBoxes())
            bounds.push_back(box.transformed(object.modelMatrix()));
    }
    return bounds;
}

glm::vec2 moveWithCollisions(const glm::vec2& start, const glm::vec2& displacement,
                            const VisitorBody& body, const std::vector<Aabb>& obstacles) {
    if (obstacles.empty()) return start + displacement;

    const int steps = std::max(1, static_cast<int>(std::ceil(glm::length(displacement) / MAX_SUBSTEP)));
    const glm::vec2 step = displacement / static_cast<float>(steps);
    glm::vec2 position = start;
    for (int i = 0; i < steps; ++i) {
        const glm::vec2 requested = position + step;
        glm::vec2 next = sweepStep(position, step, body, obstacles);

        if (next != requested) {
            const float scaleX = slideScale(position.y, requested.y, next.y);
            const float scaleZ = slideScale(position.x, requested.x, next.x);
            next = sweepStep(position, step * glm::vec2(scaleX, scaleZ), body, obstacles);
        }
        position = next;
    }
    return position;
}
