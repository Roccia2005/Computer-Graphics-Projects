#include "GreenhouseBuilder.h"
#include "GreenhouseBuilderDetail.h"
#include <array>
#include <cmath>
#include <string>

namespace {
constexpr glm::vec3 marroneTerriccio(0.28f, 0.17f, 0.10f);
constexpr float angoloAureo = 2.399963f;
}

std::size_t GreenhouseBuilder::creaAiuola(Scene& scene, std::size_t cubeGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});

    constexpr float semilarghezza = 1.10f;
    constexpr float semilunghezza = 1.60f;
    constexpr float semialtezza = 0.25f;
    constexpr float semispessoreBordo = 0.075f;
    constexpr float semispessoreTerriccio = 0.03f;
    constexpr float semilarghezzaInterna = semilarghezza - 2.0f * semispessoreBordo;
    constexpr float semilunghezzaInterna = semilunghezza - 2.0f * semispessoreBordo;
    constexpr glm::vec3 terracotta(0.65f, 0.32f, 0.22f);
    constexpr glm::vec3 nessunaRotazione(0.0f);

    const std::size_t aiuolaId = scene.addObject("Aiuola");
    scene.object(aiuolaId).addCollisionBox(
        {-semilarghezza, 0.0f, -semilunghezza},
        {semilarghezza, 2.0f * semialtezza, semilunghezza});
    for (const float lato : {-1.0f, 1.0f}) {
        greenhouse_detail::aggiungiParteColorata(scene, aiuolaId, cubeGeometry,
                             lato < 0.0f ? "Bordo sinistro" : "Bordo destro", terracotta)
            .setTRS({lato * (semilarghezza - semispessoreBordo), semialtezza, 0.0f}, nessunaRotazione,
                    {semispessoreBordo, semialtezza, semilunghezza});
        greenhouse_detail::aggiungiParteColorata(scene, aiuolaId, cubeGeometry,
                             lato < 0.0f ? "Bordo posteriore" : "Bordo anteriore", terracotta)
            .setTRS({0.0f, semialtezza, lato * (semilunghezza - semispessoreBordo)}, nessunaRotazione,
                    {semilarghezzaInterna, semialtezza, semispessoreBordo});
    }
    greenhouse_detail::aggiungiParteColorata(scene, aiuolaId, cubeGeometry, "Terriccio", marroneTerriccio)
        .setTRS({0.0f, quotaTerriccioAiuola - semispessoreTerriccio, 0.0f}, nessunaRotazione,
                {semilarghezzaInterna, semispessoreTerriccio, semilunghezzaInterna});

    return aiuolaId;
}

std::size_t GreenhouseBuilder::creaVaso(Scene& scene, std::size_t potGeometry, std::size_t cylinderGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {potGeometry, cylinderGeometry});

    constexpr float raggioVaso = 0.165f;
    constexpr float raggioTerriccio = 0.81f * raggioVaso;
    constexpr float semispessoreTerriccio = 0.004f;
    constexpr glm::vec3 ceramicaBlu(0.23f, 0.46f, 0.57f);
    constexpr glm::vec3 origine(0.0f);

    const std::size_t vasoId = scene.addObject("Vaso");
    auto& ceramica = greenhouse_detail::aggiungiParteColorata(
        scene, vasoId, potGeometry, "Ceramica", ceramicaBlu);
    ceramica.setTRS(origine, origine, {raggioVaso, greenhouse_detail::altezzaVaso, raggioVaso});
    ceramica.material.specularColor = glm::vec3(0.85f);
    ceramica.material.shininess = 28.0f;

    auto& terriccio = greenhouse_detail::aggiungiParteColorata(
        scene, vasoId, cylinderGeometry, "Terriccio", marroneTerriccio);
    terriccio.setTRS({0.0f, greenhouse_detail::quotaTerriccioVaso - semispessoreTerriccio, 0.0f}, origine,
                     {raggioTerriccio, semispessoreTerriccio, raggioTerriccio});
    terriccio.material.specularColor = glm::vec3(0.02f);

    return vasoId;
}

std::size_t GreenhouseBuilder::creaMargherita(
    Scene& scene, std::size_t cylinderGeometry, std::size_t leafGeometry, std::size_t sphereGeometry,
    const glm::vec3& colorePetali)
{
    greenhouse_detail::verificaGeometrie(scene, {cylinderGeometry, leafGeometry, sphereGeometry});

    constexpr float altezzaStelo = 0.33f;
    constexpr float raggioCorona = 0.061f;
    constexpr int numeroPetali = 7;
    constexpr float passoPetali = 360.0f / numeroPetali;
    constexpr glm::vec3 verdeStelo(0.19f, 0.42f, 0.16f);
    constexpr glm::vec3 verdeFoglia(0.25f, 0.53f, 0.20f);
    constexpr glm::vec3 gialloCentro(0.96f, 0.71f, 0.14f);
    constexpr glm::vec3 nessunaRotazione(0.0f);

    const std::size_t margheritaId = scene.addObject("Margherita");
    greenhouse_detail::aggiungiParteColorata(scene, margheritaId, cylinderGeometry, "Stelo", verdeStelo)
        .setTRS({0.0f, altezzaStelo * 0.5f, 0.0f}, nessunaRotazione, {0.007f, altezzaStelo * 0.5f, 0.007f});
    greenhouse_detail::aggiungiParteColorata(scene, margheritaId, leafGeometry, "Foglia SX", verdeFoglia)
        .setTRS({0.0f, 0.12f, 0.0f}, {0.0f, 16.0f, 55.0f}, {0.028f, 0.115f, 0.017f});
    greenhouse_detail::aggiungiParteColorata(scene, margheritaId, leafGeometry, "Foglia DX", verdeFoglia)
        .setTRS({0.0f, 0.19f, 0.0f}, {0.0f, -12.0f, -48.0f}, {0.026f, 0.106f, 0.016f});

    for (int i = 0; i < numeroPetali; ++i) {
        const float angolo = 90.0f + i * passoPetali;
        const float radianti = glm::radians(angolo);
        const glm::vec3 centro(raggioCorona * std::cos(radianti),
                              altezzaStelo + raggioCorona * std::sin(radianti), 0.0f);
        greenhouse_detail::aggiungiParteColorata(scene, margheritaId, sphereGeometry, "Petalo " + std::to_string(i + 1), colorePetali)
            .setTRS(centro, {0.0f, 0.0f, angolo}, {0.051f, 0.025f, 0.012f});
    }
    greenhouse_detail::aggiungiParteColorata(scene, margheritaId, sphereGeometry, "Centro", gialloCentro)
        .setTRS({0.0f, altezzaStelo, 0.013f}, nessunaRotazione, glm::vec3(0.034f));

    return margheritaId;
}

std::size_t GreenhouseBuilder::creaFelce(Scene& scene, std::size_t cylinderGeometry, std::size_t leafGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cylinderGeometry, leafGeometry});

    constexpr int numeroFronde = 13;
    constexpr int segmentiPerFronda = 10;
    constexpr int primaCoppia = 3;
    constexpr glm::vec3 verdeStelo(0.24f, 0.39f, 0.15f);
    constexpr glm::vec3 verdiFoglie[] = {{0.29f, 0.47f, 0.20f}, {0.35f, 0.54f, 0.24f}, {0.41f, 0.59f, 0.28f}};

    const std::size_t felceId = scene.addObject("Felce");
    for (int fronda = 0; fronda < numeroFronde; ++fronda) {
        const float azimut = fronda * angoloAureo;
        const glm::vec3 radiale(std::cos(azimut), 0.0f, -std::sin(azimut));
        const glm::vec3 trasversale(-radiale.z, 0.0f, radiale.x);
        const float estensione = 0.66f + (fronda % 4) * 0.13f;
        const float altezza = 0.98f + (fronda % 3) * 0.18f;
        const std::string nomeFronda = "Fronda " + std::to_string(fronda + 1);
        glm::vec3 precedente(0.0f);

        for (int segmento = 1; segmento <= segmentiPerFronda; ++segmento) {
            const float t = static_cast<float>(segmento) / segmentiPerFronda;
            const glm::vec3 punto = radiale * (estensione * t * t)
                                   + glm::vec3(0.0f, altezza * t * (1.71f - 0.73f * t), 0.0f);
            const float raggio = glm::mix(0.011f, 0.0045f, t);
            const std::string numero = std::to_string(segmento);
            greenhouse_detail::aggiungiSegmentoColorato(scene, felceId, cylinderGeometry, nomeFronda + " - Segmento " + numero,
                                    precedente, punto, raggio, verdeStelo, 0.001f);
            precedente = punto;

            if (segmento < primaCoppia) continue;

            const float versoPunta = static_cast<float>(segmento - primaCoppia) / (segmentiPerFronda - primaCoppia);
            const float lunghezza = glm::mix(0.32f, 0.075f, versoPunta);
            const glm::vec3& verdeFoglia = verdiFoglie[(fronda + segmento) % 3];
            for (const float lato : {-1.0f, 1.0f}) {
                const glm::vec3 direzioneFoglia = lunghezza * (trasversale * lato + radiale * 0.36f
                                                              + glm::vec3(0.0f, 0.15f, 0.0f));
                const std::string nomeFoglia = nomeFronda + " - Fogliolina " + numero + (lato < 0.0f ? " SX" : " DX");
                greenhouse_detail::aggiungiParteColorata(scene, felceId, leafGeometry, nomeFoglia, verdeFoglia)
                    .setTRS(punto, greenhouse_detail::rotazioneLungoY(direzioneFoglia),
                            {lunghezza * 0.17f, glm::length(direzioneFoglia), lunghezza * 0.055f});
            }
        }
    }

    for (auto& parte : scene.object(felceId).instances)
        parte.instancingGroup = InstancingGroup::Fern;
    return felceId;
}

std::size_t GreenhouseBuilder::creaAgave(Scene& scene, std::size_t leafGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {leafGeometry});

    constexpr int numeroFoglie = 13;
    constexpr int foglieEsterne = 8;
    constexpr glm::vec3 colori[] = {
        {0.22f, 0.43f, 0.31f}, {0.27f, 0.49f, 0.38f},
        {0.30f, 0.52f, 0.45f}, {0.34f, 0.56f, 0.50f}
    };

    const std::size_t agaveId = scene.addObject("Agave");
    for (int foglia = 0; foglia < numeroFoglie; ++foglia) {
        const bool esterna = foglia < foglieEsterne;
        const float azimut = foglia * angoloAureo;
        const float raggioBase = esterna ? 0.024f : 0.010f;
        const glm::vec3 base(-raggioBase * std::sin(azimut), 0.0f, -raggioBase * std::cos(azimut));
        const float inclinazione = (esterna ? -59.0f : -24.0f) + 2.0f * ((foglia % 5) - 2);
        const float variazioneScala = 0.96f + 0.025f * (foglia % 4);
        const glm::vec3 dimensioni = variazioneScala * (esterna ? glm::vec3(0.077f, 0.60f, 0.062f)
                                                               : glm::vec3(0.058f, 0.69f, 0.047f));
        greenhouse_detail::aggiungiParteColorata(scene, agaveId, leafGeometry, "Foglia " + std::to_string(foglia + 1), colori[foglia % 4])
            .setTRS(base, {inclinazione, glm::degrees(azimut), 0.0f}, dimensioni);
    }

    return agaveId;
}

std::size_t GreenhouseBuilder::creaAgrume(
    Scene& scene, std::size_t cylinderGeometry, std::size_t sphereGeometry, std::size_t leafGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cylinderGeometry, sphereGeometry, leafGeometry});

    constexpr glm::vec3 corteccia(0.39f, 0.27f, 0.16f);
    constexpr glm::vec3 arancione(0.97f, 0.49f, 0.09f);
    constexpr glm::vec3 verdi[] = {{0.25f, 0.43f, 0.18f}, {0.30f, 0.50f, 0.21f}, {0.37f, 0.55f, 0.25f}};
    constexpr std::array<glm::vec3, 6> centriChioma{{
        {0.02f, 1.94f, 0.01f}, {-0.33f, 1.65f, 0.02f}, {0.35f, 1.60f, 0.05f},
        {0.19f, 1.53f, 0.31f}, {-0.22f, 1.57f, 0.32f}, {0.01f, 1.65f, -0.32f}
    }};
    constexpr std::array<glm::vec3, 8> posizioniFrutti{{
        {-0.61f, 1.55f, 0.18f}, {0.65f, 1.54f, 0.21f}, {0.31f, 1.46f, 0.63f}, {-0.16f, 1.52f, 0.66f},
        {0.20f, 1.75f, 0.52f}, {0.26f, 2.00f, 0.21f}, {-0.24f, 1.75f, -0.53f}, {0.22f, 1.53f, -0.57f}
    }};
    constexpr glm::vec3 nessunaRotazione(0.0f);
    constexpr glm::vec3 biforcazione(0.045f, 1.06f, 0.015f);
    const std::size_t agrumeId = scene.addObject("Agrume");

    struct SegmentoTronco {
        const char* nome;
        glm::vec3 inizio, fine;
        float raggio;
    };
    constexpr SegmentoTronco tronco[] = {
        {"Tronco", {0.0f, 0.0f, 0.0f}, {0.0f, 0.62f, 0.0f}, 0.08f},
        {"Tronco superiore", {0.0f, 0.60f, 0.0f}, biforcazione, 0.059f}
    };
    Aabb ingombro{tronco[0].inizio, tronco[0].inizio};
    for (const auto& segmento : tronco) {
        greenhouse_detail::aggiungiSegmentoColorato(scene, agrumeId, cylinderGeometry,
            segmento.nome, segmento.inizio, segmento.fine, segmento.raggio, corteccia);
        ingombro.min = glm::min(ingombro.min, glm::min(segmento.inizio, segmento.fine) - segmento.raggio);
        ingombro.max = glm::max(ingombro.max, glm::max(segmento.inizio, segmento.fine) + segmento.raggio);
    }
    scene.object(agrumeId).addCollisionBox(ingombro.min, ingombro.max);

    for (std::size_t i = 0; i < centriChioma.size(); ++i) {
        const glm::vec3& centro = centriChioma[i];
        const std::string numero = std::to_string(i + 1);
        greenhouse_detail::aggiungiSegmentoColorato(scene, agrumeId, cylinderGeometry, "Ramo " + numero,
                                biforcazione, centro, 0.031f, corteccia);
        greenhouse_detail::aggiungiParteColorata(scene, agrumeId, sphereGeometry, "Chioma " + numero, verdi[i % 3])
            .setTRS(centro, nessunaRotazione, {0.35f, 0.26f, 0.34f});

        for (int foglia = 0; foglia < 7; ++foglia) {
            const float angolo = foglia * angoloAureo + static_cast<float>(i);
            const glm::vec3 radiale(std::cos(angolo), 0.0f, std::sin(angolo));
            const float quota = ((foglia % 3) - 1) * 0.10f;
            const glm::vec3 base = centro + radiale * 0.26f + glm::vec3(0.0f, quota, 0.0f);
            const glm::vec3 direzione = radiale * 0.18f + glm::vec3(0.0f, quota * 0.55f, 0.0f);
            greenhouse_detail::aggiungiParteColorata(scene, agrumeId, leafGeometry,
                                 "Foglia " + numero + "." + std::to_string(foglia + 1), verdi[(i + foglia + 1) % 3])
                .setTRS(base, greenhouse_detail::rotazioneLungoY(direzione), {0.044f, glm::length(direzione), 0.027f});
        }
    }

    for (std::size_t i = 0; i < posizioniFrutti.size(); ++i) {
        const float raggio = 0.065f + 0.006f * static_cast<float>(i % 3);
        greenhouse_detail::aggiungiParteColorata(scene, agrumeId, sphereGeometry, "Frutto " + std::to_string(i + 1), arancione)
            .setTRS(posizioniFrutti[i], nessunaRotazione, glm::vec3(raggio));
    }

    return agrumeId;
}
