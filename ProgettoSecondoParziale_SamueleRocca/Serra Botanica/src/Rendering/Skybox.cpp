#include "Skybox.h"
#include <stb_image.h>
#include <array>
#include <iostream>
#include <memory>

Skybox::Skybox(const std::string& directory)
    : shader_("shaders/skybox.vert", "shaders/skybox.frag"),
      viewRotationLocation_(shader_.findUniformLocation("uViewRotation")),
      projectionLocation_(shader_.findUniformLocation("uProjection")),
      cubemapLocation_(shader_.findUniformLocation("uSkybox")) {
    constexpr std::array<const char*, 6> names{
        "px.png", "nx.png", "py.png", "ny.png", "pz.png", "nz.png"
    };
    struct FreePixels {
        void operator()(stbi_uc* pixels) const { stbi_image_free(pixels); }
    };
    std::array<std::unique_ptr<stbi_uc, FreePixels>, names.size()> faces;
    GLint maximumSize = 0;
    glGetIntegerv(GL_MAX_CUBE_MAP_TEXTURE_SIZE, &maximumSize);
    int size = 0;
    stbi_set_flip_vertically_on_load(false);
    for (std::size_t i = 0; i < names.size(); ++i) {
        const std::string path = directory + "/" + names[i];
        int width = 0, height = 0;
        faces[i].reset(stbi_load(path.c_str(), &width, &height, nullptr, STBI_rgb_alpha));
        if (!faces[i]) {
            std::cerr << "Skybox disattivato: impossibile caricare " << path << '\n';
            return;
        }
        if (width <= 0 || width != height || width > maximumSize || (i != 0 && width != size)) {
            std::cerr << "Skybox disattivato: dimensioni non valide per " << path
                      << " (" << width << " x " << height << ")\n";
            return;
        }
        size = width;
    }

    static const float vertices[] = {
        -1,-1,-1,  1, 1,-1,  1,-1,-1,  1, 1,-1, -1,-1,-1, -1, 1,-1,
        -1,-1, 1,  1,-1, 1,  1, 1, 1,  1, 1, 1, -1, 1, 1, -1,-1, 1,
        -1, 1, 1, -1, 1,-1, -1,-1,-1, -1,-1,-1, -1,-1, 1, -1, 1, 1,
         1, 1, 1,  1,-1,-1,  1, 1,-1,  1,-1,-1,  1, 1, 1,  1,-1, 1,
        -1,-1,-1,  1,-1,-1,  1,-1, 1,  1,-1, 1, -1,-1, 1, -1,-1,-1,
        -1, 1,-1,  1, 1, 1,  1, 1,-1,  1, 1, 1, -1, 1,-1, -1, 1, 1
    };
    glGenVertexArrays(1, &vao_);
    glGenBuffers(1, &vbo_);
    glBindVertexArray(vao_);
    glBindBuffer(GL_ARRAY_BUFFER, vbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glBindVertexArray(0);

    glGenTextures(1, &cubemap_);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap_);
    for (unsigned i = 0; i < faces.size(); ++i) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0,
                     GL_RGB8, size, size, 0, GL_RGBA, GL_UNSIGNED_BYTE, faces[i].get());
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_CUBE_MAP, 0);
}

Skybox::~Skybox() {
    if (cubemap_) glDeleteTextures(1, &cubemap_);
    if (vbo_) glDeleteBuffers(1, &vbo_);
    if (vao_) glDeleteVertexArrays(1, &vao_);
}

void Skybox::draw(const glm::mat4& view, const glm::mat4& projection) const {
    GLint oldDepthFunc = GL_LESS;
    GLint oldPolygonMode[2] = {GL_FILL, GL_FILL};
    GLint oldActiveTexture = GL_TEXTURE0;
    GLint oldVao = 0;
    GLint oldProgram = 0;
    GLint oldCubemap = 0;
    GLboolean oldDepthMask = GL_TRUE;
    const GLboolean oldCull = glIsEnabled(GL_CULL_FACE);
    const GLboolean oldBlend = glIsEnabled(GL_BLEND);
    glGetIntegerv(GL_DEPTH_FUNC, &oldDepthFunc);
    glGetIntegerv(GL_POLYGON_MODE, oldPolygonMode);
    glGetBooleanv(GL_DEPTH_WRITEMASK, &oldDepthMask);
    glGetIntegerv(GL_ACTIVE_TEXTURE, &oldActiveTexture);
    glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &oldVao);
    glGetIntegerv(GL_CURRENT_PROGRAM, &oldProgram);

    glDepthMask(GL_FALSE);
    glDepthFunc(GL_LEQUAL);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glDisable(GL_CULL_FACE);
    glDisable(GL_BLEND);
    shader_.use();
    shader_.setMatrix(viewRotationLocation_, glm::mat4(glm::mat3(view)));
    shader_.setMatrix(projectionLocation_, projection);
    shader_.setInt(cubemapLocation_, 1);
    glActiveTexture(GL_TEXTURE1);
    glGetIntegerv(GL_TEXTURE_BINDING_CUBE_MAP, &oldCubemap);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemap_);
    glBindVertexArray(vao_);
    glDrawArrays(GL_TRIANGLES, 0, 36);

    glBindVertexArray(static_cast<GLuint>(oldVao));
    glBindTexture(GL_TEXTURE_CUBE_MAP, static_cast<GLuint>(oldCubemap));
    glActiveTexture(static_cast<GLenum>(oldActiveTexture));
    glUseProgram(static_cast<GLuint>(oldProgram));
    glDepthMask(oldDepthMask);
    glDepthFunc(static_cast<GLenum>(oldDepthFunc));
    glPolygonMode(GL_FRONT_AND_BACK, static_cast<GLenum>(oldPolygonMode[0]));
    if (oldCull) glEnable(GL_CULL_FACE); else glDisable(GL_CULL_FACE);
    if (oldBlend) glEnable(GL_BLEND); else glDisable(GL_BLEND);
}
