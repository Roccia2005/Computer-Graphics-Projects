#include "ShapeGenerator.h"
#include <glm/gtc/constants.hpp>
#include <glm/geometric.hpp>
#include <algorithm>
#include <array>
#include <cmath>

namespace {
/**
 * @param m Mesh di destinazione.
 * @param a Primo vertice.
 * @param b Secondo vertice.
 * @param c Terzo vertice.
 *
 * Accoda tre vertici e i relativi indici alla mesh.
 */
void addTriangle(MeshData& m, const Vertex& a, const Vertex& b, const Vertex& c) {
    const unsigned start=static_cast<unsigned>(m.vertices.size());
    m.vertices.insert(m.vertices.end(), {a,b,c});
    m.indices.insert(m.indices.end(), {start,start+1,start+2});
}
/**
 * @param p Posizione locale del vertice.
 * @param n Normale da normalizzare.
 * @param uv Coordinate della texture.
 * @return Vertice con normale unitaria e coordinate UV.
 */
Vertex vertex(glm::vec3 p, glm::vec3 n, glm::vec2 uv) {
    Vertex v; v.position=p;
    v.normal=glm::normalize(n); v.texCoord=uv; return v;
}
/**
 * @param m Mesh di destinazione.
 * @param a Primo vertice.
 * @param b Secondo vertice.
 * @param c Terzo vertice.
 * @param d Quarto vertice.
 * @param normal Normale comune alla faccia.
 *
 * Suddivide la faccia in due triangoli lungo la diagonale tra il primo e il terzo vertice.
 */
void quad(MeshData& m, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d,
          glm::vec3 normal) {
    addTriangle(m,vertex(a,normal,{0,0}),vertex(b,normal,{1,0}),vertex(c,normal,{1,1}));
    addTriangle(m,vertex(a,normal,{0,0}),vertex(c,normal,{1,1}),vertex(d,normal,{0,1}));
}
}
MeshData ShapeGenerator::cube() {
    MeshData m;
    const glm::vec3 p000(-1,-1,-1),p001(-1,-1,1),p010(-1,1,-1),p011(-1,1,1);
    const glm::vec3 p100(1,-1,-1),p101(1,-1,1),p110(1,1,-1),p111(1,1,1);
    quad(m,p001,p101,p111,p011,{0,0,1});
    quad(m,p100,p000,p010,p110,{0,0,-1});
    quad(m,p101,p100,p110,p111,{1,0,0});
    quad(m,p000,p001,p011,p010,{-1,0,0});
    quad(m,p011,p111,p110,p010,{0,1,0});
    quad(m,p000,p100,p101,p001,{0,-1,0});
    return m;
}

MeshData ShapeGenerator::terrain(const glm::vec2& flatHalfSize) {
    constexpr int borderWidth = 72;
    const int halfWidth = static_cast<int>(std::ceil(flatHalfSize.x)) + borderWidth;
    const int halfDepth = static_cast<int>(std::ceil(flatHalfSize.y)) + borderWidth;
    const unsigned columns = 2 * halfWidth + 1;
    const unsigned rows = 2 * halfDepth + 1;
    MeshData mesh;
    mesh.vertices.reserve(columns * rows);
    mesh.indices.reserve(6 * (columns - 1) * (rows - 1));

    for (int z = -halfDepth; z <= halfDepth; ++z) {
        for (int x = -halfWidth; x <= halfWidth; ++x) {
            const glm::vec2 point(x, z);
            const float distanceFromFlat = glm::length(glm::max(glm::abs(point) - flatHalfSize, glm::vec2(0.0f)));
            const float ridge = glm::smoothstep(0.0f, 27.0f, distanceFromFlat)
                              * (1.0f - glm::smoothstep(30.0f, 61.0f, distanceFromFlat));
            const float angle = std::atan2(point.y, point.x);
            const float hillHeight = 3.55f + 0.9f * std::sin(3.0f * angle)
                                          + 0.55f * std::cos(5.0f * angle + 0.75f);
            mesh.vertices.push_back({{point.x, ridge * hillHeight, point.y}, glm::vec3(0.0f),
                                     {(x + halfWidth) / static_cast<float>(columns - 1),
                                      (z + halfDepth) / static_cast<float>(rows - 1)}});
        }
    }

    const auto addFace = [&](unsigned a, unsigned b, unsigned c) {
        mesh.indices.insert(mesh.indices.end(), {a, b, c});
        const glm::vec3 normal = glm::cross(mesh.vertices[b].position - mesh.vertices[a].position,
                                            mesh.vertices[c].position - mesh.vertices[a].position);
        mesh.vertices[a].normal += normal;
        mesh.vertices[b].normal += normal;
        mesh.vertices[c].normal += normal;
    };
    for (unsigned row = 0; row + 1 < rows; ++row) {
        for (unsigned col = 0; col + 1 < columns; ++col) {
            const unsigned a = row * columns + col;
            const unsigned b = a + columns;
            addFace(a, b, a + 1);
            addFace(a + 1, b, b + 1);
        }
    }
    for (auto& vertex : mesh.vertices) {
        vertex.normal = glm::normalize(vertex.normal);
    }
    return mesh;
}

MeshData ShapeGenerator::sphere(int slices,int stacks) {
    slices=std::max(slices,3); stacks=std::max(stacks,2);
    MeshData m;
    for(int j=0;j<=stacks;++j) {
        const float phi=glm::pi<float>()*float(j)/stacks;
        for(int i=0;i<=slices;++i) {
            const float theta=glm::two_pi<float>()*float(i)/slices;
            glm::vec3 p(std::sin(phi)*std::cos(theta),std::cos(phi),
                        std::sin(phi)*std::sin(theta));
            m.vertices.push_back(vertex(p,p,{float(i)/slices,1.0f-float(j)/stacks}));
        }
    }
    for(int j=0;j<stacks;++j) for(int i=0;i<slices;++i) {
        unsigned a=j*(slices+1)+i, b=a+slices+1;
        if(j>0) m.indices.insert(m.indices.end(),{a,a+1,b});
        if(j<stacks-1) m.indices.insert(m.indices.end(),{a+1,b+1,b});
    }
    return m;
}
MeshData ShapeGenerator::cylinder(int slices) {
    slices=std::max(slices,3); MeshData m;
    for(int i=0;i<=slices;++i) {
        const float u=float(i)/slices, a=glm::two_pi<float>()*u;
        const glm::vec3 n(std::cos(a),0,std::sin(a));
        m.vertices.push_back(vertex({n.x,-1,n.z},n,{u,0}));
        m.vertices.push_back(vertex({n.x,1,n.z},n,{u,1}));
    }
    for(int i=0;i<slices;++i) {
        const unsigned a=2*i,b=a+2;
        m.indices.insert(m.indices.end(),{a,a+1,b,b,a+1,b+1});
    }
    for(int i=0;i<slices;++i) {
        float a=glm::two_pi<float>()*float(i)/slices;
        float b=glm::two_pi<float>()*float(i+1)/slices;
        glm::vec3 lo(std::cos(a),-1,std::sin(a)),ln(std::cos(b),-1,std::sin(b));
        glm::vec3 hi(std::cos(a),1,std::sin(a)),hn(std::cos(b),1,std::sin(b));
        auto uv=[](glm::vec3 p){return glm::vec2(p.x*.5f+.5f,p.z*.5f+.5f);};
        addTriangle(m,vertex({0,-1,0},{0,-1,0},{.5f,.5f}),vertex(lo,{0,-1,0},uv(lo)),vertex(ln,{0,-1,0},uv(ln)));
        addTriangle(m,vertex({0,1,0},{0,1,0},{.5f,.5f}),vertex(hn,{0,1,0},uv(hn)),vertex(hi,{0,1,0},uv(hi)));
    }
    return m;
}

namespace {
/**
 * @tparam N Numero di punti del profilo.
 * @param mesh Mesh di destinazione.
 * @param profile Coppie di raggio e quota ordinate lungo il profilo.
 * @param slices Suddivisioni angolari, con un minimo di tre.
 *
 * Ruota il profilo attorno a Y e distribuisce le coordinate UV lungo la sua lunghezza.
 */
template <std::size_t N>
void addRevolvedProfile(MeshData& mesh, const std::array<glm::vec2, N>& profile, int slices) {
    std::array<float, N> distance{};
    for (std::size_t ring = 1; ring < profile.size(); ++ring) {
        distance[ring] = distance[ring - 1] + glm::length(profile[ring] - profile[ring - 1]);
    }

    for (std::size_t ring = 1; ring < profile.size(); ++ring) {
        const glm::vec2 from = profile[ring - 1];
        const glm::vec2 to = profile[ring];
        const glm::vec2 step = to - from;
        const auto start = static_cast<unsigned>(mesh.vertices.size());
        for (int slice = 0; slice <= slices; ++slice) {
            const float u = static_cast<float>(slice) / slices;
            const float angle = slice == slices ? 0.0f : glm::two_pi<float>() * u;
            const glm::vec2 radial{std::cos(angle), std::sin(angle)};
            const glm::vec3 normal{step.y * radial.x, -step.x, step.y * radial.y};
            mesh.vertices.push_back(vertex({from.x * radial.x, from.y, from.x * radial.y},
                                           normal, {u, distance[ring - 1] / distance.back()}));
            mesh.vertices.push_back(vertex({to.x * radial.x, to.y, to.x * radial.y},
                                           normal, {u, distance[ring] / distance.back()}));
        }
        for (int slice = 0; slice < slices; ++slice) {
            const unsigned a = start + 2 * slice;
            const unsigned b = a + 2;
            mesh.indices.insert(mesh.indices.end(), {a, a + 1, b, b, a + 1, b + 1});
        }
    }
}
}

MeshData ShapeGenerator::pot(int slices) {
    slices = std::max(slices, 3);
    MeshData mesh;
    const std::array<glm::vec2, 6> profile{{
        {0.62f, 0.0f}, {0.90f, 0.81f}, {1.0f, 0.81f},
        {1.0f, 1.0f}, {0.84f, 1.0f}, {0.70f, 0.30f}
    }};
    addRevolvedProfile(mesh, profile, slices);

    const auto addBase = [&](glm::vec2 ring, bool inside) {
        const glm::vec3 normal{0.0f, inside ? 1.0f : -1.0f, 0.0f};
        const Vertex center = vertex({0.0f, ring.y, 0.0f}, normal, {0.5f, 0.5f});
        const auto rim = [&](int slice) {
            const float angle = glm::two_pi<float>() * (slice % slices) / slices;
            const glm::vec2 radial{std::cos(angle), std::sin(angle)};
            return vertex({ring.x * radial.x, ring.y, ring.x * radial.y},
                          normal, radial * 0.5f + glm::vec2(0.5f));
        };
        for (int slice = 0; slice < slices; ++slice) {
            const Vertex a = rim(slice);
            const Vertex b = rim(slice + 1);
            addTriangle(mesh, center, inside ? b : a, inside ? a : b);
        }
    };
    addBase(profile.front(), false);
    addBase(profile.back(), true);
    return mesh;
}

MeshData ShapeGenerator::funnel(int slices) {
    const std::array<glm::vec2, 9> profile{{
        {0.160f, 0.0f}, {0.190f, 0.330f}, {0.975f, 0.940f}, {1.0f, 1.0f},
        {0.953f, 1.0f}, {0.930f, 0.958f}, {0.145f, 0.355f}, {0.117f, 0.0f}, {0.160f, 0.0f}
    }};
    MeshData mesh;
    addRevolvedProfile(mesh, profile, std::max(slices, 3));
    return mesh;
}

MeshData ShapeGenerator::blade() {
    constexpr std::array<glm::vec2, 6> outline{{
        {-0.75f, -0.10f}, {0.75f, -0.10f}, {1.0f, 0.17f},
        {0.60f, 0.81f}, {0.10f, 1.0f}, {-0.61f, 0.71f}
    }};
    const glm::vec3 up(0.0f, 1.0f, 0.0f);
    const auto point = [&](std::size_t index, float y) {
        return glm::vec3(outline[index].x, y, outline[index].y);
    };

    MeshData mesh;
    for (std::size_t i = 1; i + 1 < outline.size(); ++i) {
        addTriangle(mesh, vertex(point(0, 1.0f), up, outline[0]),
                    vertex(point(i + 1, 1.0f), up, outline[i + 1]), vertex(point(i, 1.0f), up, outline[i]));
        addTriangle(mesh, vertex(point(0, -1.0f), -up, outline[0]),
                    vertex(point(i, -1.0f), -up, outline[i]), vertex(point(i + 1, -1.0f), -up, outline[i + 1]));
    }
    for (std::size_t i = 0; i < outline.size(); ++i) {
        const std::size_t next = (i + 1) % outline.size();
        const glm::vec2 edge = outline[next] - outline[i];
        quad(mesh, point(i, 1.0f), point(next, 1.0f), point(next, -1.0f), point(i, -1.0f),
             {edge.y, 0.0f, -edge.x});
    }
    return mesh;
}

MeshData ShapeGenerator::leaf() {
    MeshData mesh;
    const std::array<glm::vec3, 4> rim{{
        {0.0f, 0.0f, 0.0f}, {1.0f, 0.40f, 0.12f},
        {0.0f, 1.0f, 0.19f}, {-1.0f, 0.40f, 0.12f}
    }};
    const glm::vec3 upperRidge{0.0f, 0.47f, 0.75f};
    const glm::vec3 lowerRidge{0.0f, 0.48f, -0.32f};
    const auto uv = [](glm::vec3 p) { return glm::vec2(0.5f + p.x * 0.5f, p.y); };
    const auto addFace = [&](glm::vec3 a, glm::vec3 b, glm::vec3 c) {
        const glm::vec3 normal = glm::cross(b - a, c - a);
        addTriangle(mesh, vertex(a, normal, uv(a)), vertex(b, normal, uv(b)), vertex(c, normal, uv(c)));
    };
    for (std::size_t edge = 0; edge < rim.size(); ++edge) {
        const glm::vec3 a = rim[edge];
        const glm::vec3 b = rim[(edge + 1) % rim.size()];
        addFace(a, b, upperRidge);
        addFace(b, a, lowerRidge);
    }
    return mesh;
}

MeshData ShapeGenerator::triangle() {
    MeshData mesh;
    const glm::vec3 front{0.0f, 0.0f, 1.0f};
    constexpr float halfDepth = 0.005f;
    const glm::vec3 depth = front * halfDepth;
    const std::array<glm::vec3, 3> outline{{
        {-1.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}
    }};
    const auto faceVertex = [&](std::size_t index, glm::vec3 normal) {
        const auto& p = outline[index];
        return vertex(p + normal * halfDepth, normal, {0.5f + p.x * 0.5f, p.y});
    };
    addTriangle(mesh, faceVertex(0, front), faceVertex(1, front), faceVertex(2, front));
    addTriangle(mesh, faceVertex(2, -front), faceVertex(1, -front), faceVertex(0, -front));

    for (std::size_t i = 0; i < outline.size(); ++i) {
        const glm::vec3 a = outline[i];
        const glm::vec3 b = outline[(i + 1) % outline.size()];
        quad(mesh, a - depth, b - depth, b + depth, a + depth, glm::cross(b - a, front));
    }
    return mesh;
}
