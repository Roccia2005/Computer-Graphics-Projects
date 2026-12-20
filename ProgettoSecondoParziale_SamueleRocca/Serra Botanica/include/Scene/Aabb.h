#pragma once

#include <glm/glm.hpp>

struct Aabb {
    glm::vec3 min;
    glm::vec3 max;

    /** Ricalcola gli estremi dopo la trasformazione affine degli otto vertici. */
    Aabb transformed(const glm::mat4& matrix) const {
        const glm::vec3 firstCorner(matrix * glm::vec4(min, 1.0f));
        Aabb bounds{firstCorner, firstCorner};

        for (int corner = 1; corner < 8; ++corner) {
            const glm::vec3 point((corner & 1) ? max.x : min.x,
                                  (corner & 2) ? max.y : min.y,
                                  (corner & 4) ? max.z : min.z);
            const glm::vec3 cornerPosition(matrix * glm::vec4(point, 1.0f));
            bounds.min = glm::min(bounds.min, cornerPosition);
            bounds.max = glm::max(bounds.max, cornerPosition);
        }
        return bounds;
    }
};
