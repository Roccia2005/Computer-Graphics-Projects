#pragma once

#include "Aabb.h"
#include <vector>

class Scene;

struct VisitorBody {
    float minY;
    float maxY;
    float radius;
};

/** Raccoglie i volumi degli ostacoli in coordinate mondo per la visita. */
std::vector<Aabb> buildCollisionBounds(const Scene& scene);

/**
 * @param start Posizione iniziale sul piano XZ.
 * @param displacement Spostamento richiesto sul piano XZ.
 * @param body Intervallo verticale e raggio del visitatore.
 * @param obstacles Volumi di collisione in coordinate mondo.
 * @return Posizione raggiunta sul piano XZ.
 *
 * Suddivide il percorso in passi brevi e consente lo scorrimento lungo gli ostacoli.
 */
glm::vec2 moveWithCollisions(const glm::vec2& start, const glm::vec2& displacement,
                            const VisitorBody& body, const std::vector<Aabb>& obstacles);
