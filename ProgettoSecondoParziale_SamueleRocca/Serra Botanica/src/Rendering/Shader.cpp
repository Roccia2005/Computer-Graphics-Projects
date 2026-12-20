#include "Shader.h"
#include <glm/gtc/type_ptr.hpp>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

/**
 * @param filename Percorso del file da caricare.
 * @return Testo del file GLSL. Un file non accessibile genera un’eccezione.
 */
static std::string readFile(const char* filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error(std::string("File shader non trovato: ") + filename +
            ". Controllare la cartella di lavoro dell'eseguibile.");
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

/**
 * @param type Stadio GLSL da compilare.
 * @param source Sorgente GLSL completo.
 * @param filename Percorso del file da caricare.
 * @param sharedFile Sorgente GLSL comune facoltativo, inserito dopo #version.
 * @return Identificatore OpenGL dello shader compilato.
 *
 * Compila lo stadio e rilascia la risorsa in caso di errore.
 */
static GLuint compileShader(GLenum type, const std::string& source,
                            const char* filename, const char* sharedFile) {
    GLuint shader = glCreateShader(type);
    const char* text = source.c_str();
    glShaderSource(shader, 1, &text, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success == GL_FALSE) {
        char log[2048] = {};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        glDeleteShader(shader);
        std::string message = std::string("Errore compilazione shader ") + filename;
        if (sharedFile) message += std::string(" (sorgente GLSL 1: ") + sharedFile + ")";
        throw std::runtime_error(message + ": " + log);
    }
    return shader;
}

/**
 * @param stage Sorgente dello stadio da modificare.
 * @param defines Direttive di configurazione comuni agli stadi.
 * @param shared Codice GLSL comune ai due stadi.
 * @param filename Percorso del file da caricare.
 *
 * Inserisce il codice comune dopo #version e ripristina la numerazione delle righe.
 */
static void insertSharedSource(std::string& stage, const std::string& defines,
                               const std::string& shared, const char* filename) {
    const auto versionEnd = stage.find('\n');
    if (stage.compare(0, 8, "#version") != 0 || versionEnd == std::string::npos)
        throw std::runtime_error(std::string("Direttiva #version mancante in ") + filename);

    stage.insert(versionEnd + 1, defines + "#line 1 1\n" + shared + "\n#line 2 0\n");
}

Shader::Shader(const char* vertexFile, const char* fragmentFile, const char* sharedFile,
               const std::string& defines) {
    std::string vertexCode = readFile(vertexFile);
    std::string fragmentCode = readFile(fragmentFile);
    if (sharedFile || !defines.empty()) {
        const auto sharedCode = sharedFile ? readFile(sharedFile) : std::string{};
        insertSharedSource(vertexCode, defines, sharedCode, vertexFile);
        insertSharedSource(fragmentCode, defines, sharedCode, fragmentFile);
    }

    GLuint vertex = compileShader(GL_VERTEX_SHADER, vertexCode, vertexFile, sharedFile);
    GLuint fragment = 0;
    try {
        fragment = compileShader(GL_FRAGMENT_SHADER, fragmentCode, fragmentFile, sharedFile);
    } catch (...) {
        glDeleteShader(vertex);
        throw;
    }

    program_ = glCreateProgram();
    glAttachShader(program_, vertex);
    glAttachShader(program_, fragment);
    glLinkProgram(program_);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint success = GL_FALSE;
    glGetProgramiv(program_, GL_LINK_STATUS, &success);
    if (success == GL_FALSE) {
        char log[2048] = {};
        glGetProgramInfoLog(program_, sizeof(log), nullptr, log);
        glDeleteProgram(program_);
        program_ = 0;
        throw std::runtime_error(std::string("Errore linking programma GLSL (") +
            vertexFile + ", " + fragmentFile + "): " + log);
    }
}

Shader::~Shader() { if (program_ != 0) glDeleteProgram(program_); }
void Shader::use() const { glUseProgram(program_); }

GLint Shader::findUniformLocation(const char* name) const {
    return glGetUniformLocation(program_, name);
}

void Shader::setMatrix(GLint location, const glm::mat4& matrix) const {
    glUniformMatrix4fv(location, 1, GL_FALSE, glm::value_ptr(matrix));
}

void Shader::setVec3(GLint location, const glm::vec3& value) const {
    glUniform3fv(location, 1, glm::value_ptr(value));
}

void Shader::setVec4(GLint location, const glm::vec4& value) const {
    glUniform4fv(location, 1, glm::value_ptr(value));
}

void Shader::setVec2(GLint location, const glm::vec2& value) const {
    glUniform2fv(location, 1, glm::value_ptr(value));
}

void Shader::setInt(GLint location, int value) const {
    glUniform1i(location, value);
}

void Shader::setFloat(GLint location, float value) const {
    glUniform1f(location, value);
}
