#pragma once

#include "Scene.h"
#include <glm/glm.hpp>
#include <cmath>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <string>

namespace greenhouse_detail {
inline constexpr float semilarghezzaSerra = 4.65f;
inline constexpr glm::vec3 semidimensioniPavimento(semilarghezzaSerra, 0.06f, 3.5f);
inline constexpr float semilarghezzaSentiero = 1.0f;
inline constexpr float semispessorePaloStaccionata = 0.075f;
inline constexpr glm::vec3 verdeTelaio(0.12f, 0.26f, 0.21f);
inline constexpr float altezzaGronda = 3.25f;
inline constexpr float altezzaColmo = 4.65f;
inline constexpr float quotaLocaleDiffusore = -0.54f;
inline constexpr float semispessoreDiffusore = 0.05f;
inline constexpr float semispessoreTelaioPannello = 0.035f;
inline constexpr float quotaBancoFiori = 0.90f;
inline constexpr float altezzaVaso = 0.24f;
inline constexpr float quotaTerriccioVaso = altezzaVaso - 0.014f;

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param geometryIds Indici delle geometrie da verificare.
 *
 * Segnala con un’eccezione un indice inesistente prima di costruire l’oggetto.
 */
inline void verificaGeometrie(const Scene& scene, std::initializer_list<std::size_t> geometryIds)
{
    try {
        for (const std::size_t geometryId : geometryIds) {
            (void)scene.geometry(geometryId);
        }
    } catch (const std::out_of_range&) {
        throw std::out_of_range("Geometry inesistente");
    }
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param objectId Indice dell’oggetto a cui aggiungere le parti.
 * @param geometryId Indice della geometria della parte.
 * @param nome Nome della parte.
 * @param colore Colore RGB della parte.
 * @return Riferimento alla nuova parte, valido fino alla riallocazione delle istanze.
 *
 * Aggiunge un’istanza e ne imposta il colore di base.
 */
inline Instance& aggiungiParteColorata(Scene& scene, std::size_t objectId, std::size_t geometryId,
                               const std::string& nome, const glm::vec3& colore)
{
    const std::size_t parteId = scene.addPart(objectId, geometryId, nome);
    auto& parte = scene.object(objectId).instances[parteId];
    parte.color = colore;
    return parte;
}

/**
 * @param direzione Vettore verso cui orientare l’asse Y locale.
 * @return Angoli di Eulero in gradi che allineano l’asse Y alla direzione indicata.
 */
inline glm::vec3 rotazioneLungoY(const glm::vec3& direzione)
{
    const float inclinazione = std::atan2(-std::hypot(direzione.x, direzione.z), direzione.y);
    const float azimut = std::atan2(-direzione.x, -direzione.z);
    return glm::degrees(glm::vec3(inclinazione, azimut, 0.0f));
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param objectId Indice dell’oggetto a cui aggiungere le parti.
 * @param cubeGeometry Indice della geometria del cubo.
 * @param nome Nome della parte.
 * @param centro Centro del parallelepipedo.
 * @param semidimensioni Metà delle dimensioni lungo i tre assi.
 * @param colore Colore RGB della parte.
 * @return Riferimento alla parte appena inserita.
 *
 * Posiziona e scala un cubo senza ruotarlo.
 */
inline Instance& aggiungiCuboColorato(
    Scene& scene, std::size_t objectId, std::size_t cubeGeometry,
    const std::string& nome, const glm::vec3& centro,
    const glm::vec3& semidimensioni, const glm::vec3& colore = verdeTelaio)
{
    auto& parte = aggiungiParteColorata(scene, objectId, cubeGeometry, nome, colore);
    parte.setTRS(centro, glm::vec3(0.0f), semidimensioni);
    return parte;
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param objectId Indice dell’oggetto a cui aggiungere le parti.
 * @param geometryId Indice della geometria della parte.
 * @param nome Nome della parte.
 * @param inizio Primo estremo del segmento.
 * @param fine Secondo estremo del segmento.
 * @param semisezione Semidimensione della sezione trasversale.
 * @param colore Colore RGB della parte.
 * @param estensionePerEstremo Lunghezza aggiunta a ciascuna estremità.
 *
 * Orienta la geometria tra gli estremi e la estende simmetricamente lungo l’asse locale Y.
 */
inline void aggiungiSegmentoColorato(
    Scene& scene, std::size_t objectId, std::size_t geometryId,
    const std::string& nome, const glm::vec3& inizio, const glm::vec3& fine,
    float semisezione, const glm::vec3& colore, float estensionePerEstremo = 0.0f)
{
    const glm::vec3 direzione = fine - inizio;
    const float semilunghezza = glm::length(direzione) * 0.5f + estensionePerEstremo;
    aggiungiParteColorata(scene, objectId, geometryId, nome, colore)
        .setTRS((inizio + fine) * 0.5f, rotazioneLungoY(direzione),
                {semisezione, semilunghezza, semisezione});
}
}
