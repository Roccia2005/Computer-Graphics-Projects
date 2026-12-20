#pragma once
#include "Scene.h"
#include "TextureLibrary.h"
#include <string>

class ObjLoader {
public:
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param textures Archivio condiviso delle texture.
     * @param filename Percorso del file da caricare.
     * @return Indice del modello aggiunto alla scena.
     *
     * Importa le mesh triangolari con Assimp, conserva le trasformazioni dei nodi e centra il perno
     * dell’oggetto.
     */
    static std::size_t loadInto(Scene& scene, TextureLibrary& textures,
                                const std::string& filename);
};
