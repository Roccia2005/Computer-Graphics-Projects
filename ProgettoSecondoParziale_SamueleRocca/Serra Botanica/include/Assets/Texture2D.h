#pragma once
#include <glad/glad.h>
#include <string>

class Texture2D {
public:
    /**
     * @param filename Percorso del file da caricare.
     *
     * Carica i pixel RGBA, crea la texture OpenGL e genera i livelli mipmap.
     */
    explicit Texture2D(const std::string& filename);
    /**
     * Rilascia la texture con il contesto OpenGL ancora attivo.
     */
    ~Texture2D();
    /**
     * Vieta la copia per evitare il doppio rilascio delle risorse.
     */
    Texture2D(const Texture2D&) = delete;
    /**
     * Vieta l’assegnazione per copia per preservare la proprietà esclusiva delle risorse.
     */
    Texture2D& operator=(const Texture2D&) = delete;
    /**
     * @param unit Indice dell’unità di texture, a partire da zero.
     *
     * Attiva l’unità indicata e vi associa la texture bidimensionale.
     */
    void bind(unsigned int unit=0) const;
private:
    GLuint id_ = 0;
};
