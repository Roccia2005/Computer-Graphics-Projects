#pragma once
#include "Texture2D.h"
#include <memory>
#include <string>
#include <unordered_map>

class TextureLibrary {
public:
    /**
     * @param filename Percorso del file da caricare.
     * @return Texture condivisa. Un errore di lettura genera un’eccezione.
     *
     * Normalizza il percorso e riutilizza la risorsa finché esiste un proprietario.
     */
    std::shared_ptr<Texture2D> load(const std::string& filename);
    /**
     * @param filename Percorso del file da caricare.
     * @return Texture condivisa oppure puntatore nullo in caso di errore.
     *
     * Segnala gli errori di caricamento sul flusso di errore e permette di usare il solo colore del
     * materiale.
     */
    std::shared_ptr<Texture2D> loadOrWarn(const std::string& filename);
private:
    std::unordered_map<std::string,std::weak_ptr<Texture2D>> cache_;
};
