#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

#include <string>

class Shader {
public:
    /**
     * @param vertexFile Percorso dello shader di vertice.
     * @param fragmentFile Percorso dello shader di frammento.
     * @param sharedFile Sorgente GLSL comune facoltativo.
     * @param defines Direttive GLSL inserite dopo #version e prima del codice comune.
     *
     * Compila e collega i due stadi GLSL. Segnala gli errori di lettura, compilazione e
     * collegamento con un’eccezione.
     */
    Shader(const char* vertexFile, const char* fragmentFile, const char* sharedFile = nullptr,
           const std::string& defines = {});
    /**
     * Rilascia il programma GLSL con il contesto OpenGL ancora attivo.
     */
    ~Shader();

    /**
     * Vieta la copia per evitare il doppio rilascio delle risorse.
     */
    Shader(const Shader&) = delete;
    /**
     * Vieta l’assegnazione per copia per preservare la proprietà esclusiva delle risorse.
     */
    Shader& operator=(const Shader&) = delete;

    /**
     * Attiva il programma per il disegno e la scrittura delle uniform.
     */
    void use() const;
    /** Restituisce la posizione della uniform nel programma collegato, oppure -1 se inattiva. */
    GLint findUniformLocation(const char* name) const;

    /** Aggiornano uniform già risolte dopo aver attivato il programma con use(). */
    void setMatrix(GLint location, const glm::mat4& matrix) const;
    void setVec3(GLint location, const glm::vec3& value) const;
    void setVec4(GLint location, const glm::vec4& value) const;
    void setVec2(GLint location, const glm::vec2& value) const;
    void setInt(GLint location, int value) const;
    void setFloat(GLint location, float value) const;

private:
    GLuint program_ = 0;
};
