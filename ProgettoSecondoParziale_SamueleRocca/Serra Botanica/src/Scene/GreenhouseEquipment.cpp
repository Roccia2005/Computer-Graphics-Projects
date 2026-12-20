#include "GreenhouseBuilder.h"
#include "GreenhouseBuilderDetail.h"
#include <array>
#include <cmath>
#include <string>

namespace {
constexpr glm::vec3 legnoBanco(0.61f, 0.40f, 0.24f);
constexpr glm::vec3 legnoRipianoInferiore = legnoBanco * 0.88f;
constexpr glm::vec3 legnoStaccionata(0.52f, 0.32f, 0.18f);
constexpr glm::vec3 legnoPali(0.43f, 0.25f, 0.13f);
}

std::size_t GreenhouseBuilder::creaStaccionata(
    Scene& scene, std::size_t cubeGeometry, float lunghezza, bool conPaloFinale)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});
    constexpr float altezza = 1.10f;
    constexpr float mezzoPalo = greenhouse_detail::semispessorePaloStaccionata;
    const auto id = scene.addObject("Modulo staccionata");
    const auto aggiungiPalo = [&](float x) {
        greenhouse_detail::aggiungiCuboColorato(scene, id, cubeGeometry, "Palo",
            {x, altezza * 0.5f, 0.0f}, {mezzoPalo, altezza * 0.5f, mezzoPalo}, legnoPali);
    };

    aggiungiPalo(0.0f);
    if (conPaloFinale) aggiungiPalo(lunghezza);

    for (const float quota : {0.40f, 0.82f}) {
        greenhouse_detail::aggiungiCuboColorato(scene, id, cubeGeometry, "Asse",
            {lunghezza * 0.5f, quota, 0.0f}, {lunghezza * 0.5f - 0.04f, 0.07f, 0.038f},
            legnoStaccionata);
    }

    const float fineCollisione = lunghezza + (conPaloFinale ? mezzoPalo : 0.0f);
    scene.object(id).addCollisionBox({-mezzoPalo, 0.0f, -mezzoPalo},
                                    {fineCollisione, altezza, mezzoPalo});
    return id;
}

std::size_t GreenhouseBuilder::creaCancelletto(Scene& scene, std::size_t cubeGeometry, float lunghezza)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});
    constexpr glm::vec3 ferro(0.16f, 0.15f, 0.13f);
    constexpr float semispessoreCerniera = 0.056f;
    const auto id = scene.addObject("Cancelletto del campo");
    for (const float quota : {0.32f, 0.86f}) {
        greenhouse_detail::aggiungiCuboColorato(scene, id, cubeGeometry, "Asse",
            {lunghezza * 0.5f, quota, 0.0f}, {lunghezza * 0.5f, 0.065f, 0.035f}, legnoStaccionata);
        greenhouse_detail::aggiungiCuboColorato(scene, id, cubeGeometry, "Cerniera",
            {0.0f, quota, 0.0f}, {0.045f, 0.032f, semispessoreCerniera}, ferro);
    }
    for (const float x : {0.04f, lunghezza - 0.04f}) {
        greenhouse_detail::aggiungiCuboColorato(scene, id, cubeGeometry, "Montante",
            {x, 0.59f, 0.0f}, {0.04f, 0.35f, 0.042f}, legnoPali);
    }
    greenhouse_detail::aggiungiSegmentoColorato(scene, id, cubeGeometry, "Rinforzo diagonale",
        {0.04f, 0.32f, 0.0f}, {lunghezza - 0.04f, 0.86f, 0.0f}, 0.027f, legnoStaccionata);
    scene.object(id).addCollisionBox({0.0f, 0.0f, -semispessoreCerniera},
                                    {lunghezza, 0.94f, semispessoreCerniera});
    return id;
}

std::size_t GreenhouseBuilder::creaBancoFiori(Scene& scene, std::size_t cubeGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});

    constexpr float profondita = 1.10f;
    constexpr float semilunghezza = 1.05f;
    constexpr float semispessoreAssi = 0.04f;
    constexpr float semialtezzaGambe = greenhouse_detail::quotaBancoFiori * 0.5f - semispessoreAssi;
    constexpr float quotaRipiano = 0.25f;
    constexpr float semispessoreRipiano = 0.0325f;
    constexpr int numeroAssi = 5;
    constexpr float fugaAssi = 0.006f;
    constexpr float passoAssi = (profondita + fugaAssi) / numeroAssi;
    constexpr glm::vec3 nessunaRotazione(0.0f);

    const std::size_t bancoId = scene.addObject("Banco fiori");
    const float semiprofondita = profondita * 0.5f;
    scene.object(bancoId).addCollisionBox(
        {-semiprofondita, 0.0f, -semilunghezza},
        {semiprofondita, greenhouse_detail::quotaBancoFiori, semilunghezza});
    int gamba = 0;
    for (const float x : {-0.475f, 0.475f}) {
        for (const float z : {-0.945f, 0.945f}) {
            greenhouse_detail::aggiungiParteColorata(scene, bancoId, cubeGeometry,
                                                    "Gamba " + std::to_string(++gamba), greenhouse_detail::verdeTelaio)
                .setTRS({x, semialtezzaGambe, z}, nessunaRotazione, {0.045f, semialtezzaGambe, 0.045f});
        }
    }

    for (int asse = 0; asse < numeroAssi; ++asse) {
        const int indiceCentrato = asse - numeroAssi / 2;
        const glm::vec3 coloreAsse = legnoBanco * (1.0f + 0.035f * indiceCentrato);
        greenhouse_detail::aggiungiParteColorata(scene, bancoId, cubeGeometry, "Asse " + std::to_string(asse + 1), coloreAsse)
            .setTRS({indiceCentrato * passoAssi, greenhouse_detail::quotaBancoFiori - semispessoreAssi, 0.0f}, nessunaRotazione,
                    {(passoAssi - fugaAssi) * 0.5f, semispessoreAssi, semilunghezza});
    }
    greenhouse_detail::aggiungiParteColorata(scene, bancoId, cubeGeometry, "Ripiano inferiore", legnoRipianoInferiore)
        .setTRS({0.0f, quotaRipiano - semispessoreRipiano, 0.0f}, nessunaRotazione,
                {0.46f, semispessoreRipiano, 0.98f});

    return bancoId;
}

std::size_t GreenhouseBuilder::creaBancoRinvaso(Scene& scene, std::size_t cubeGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});

    constexpr float quotaPiano = quotaPianoRinvaso;
    constexpr glm::vec2 semidimensioniPiano(1.15f, 0.45f);
    constexpr float semispessorePiano = 0.045f;
    constexpr float semialtezzaGambe = quotaPiano * 0.5f - semispessorePiano;
    constexpr float semiprofilo = 0.045f;
    constexpr float xGamba = 1.02f;
    constexpr float zGamba = 0.32f;
    constexpr float quotaTraverse = quotaPiano - 2.0f * semispessorePiano - semiprofilo;
    constexpr float xVaschetta = -0.65f;
    constexpr float semilarghezzaVaschetta = 0.36f;
    constexpr float semiprofonditaVaschetta = 0.25f;
    constexpr float semispessoreFondo = 0.013f;
    constexpr float semispessoreSponda = 0.015f;
    constexpr float semialtezzaSponda = 0.032f;
    constexpr float quotaSponde = quotaPiano + 2.0f * semispessoreFondo + semialtezzaSponda;
    constexpr glm::vec3 terracotta(0.61f, 0.31f, 0.23f);
    constexpr glm::vec3 coloreFondo(0.29f, 0.22f, 0.16f);

    const std::size_t bancoId = scene.addObject("Banco rinvaso");
    scene.object(bancoId).addCollisionBox(
        {-semidimensioniPiano.x, 0.0f, -semidimensioniPiano.y},
        {semidimensioniPiano.x, quotaPiano, semidimensioniPiano.y});

    int gamba = 0;
    for (const float lato : {-1.0f, 1.0f}) {
        const float x = lato * xGamba;
        const float z = lato * zGamba;
        const std::string suffisso = lato < 0.0f ? " SX" : " DX";
        const glm::vec3 dimensioniGamba(semiprofilo, semialtezzaGambe, semiprofilo);
        greenhouse_detail::aggiungiCuboColorato(scene, bancoId, cubeGeometry, "Gamba " + std::to_string(++gamba),
                            {x, semialtezzaGambe, -zGamba}, dimensioniGamba);
        greenhouse_detail::aggiungiCuboColorato(scene, bancoId, cubeGeometry, "Gamba " + std::to_string(++gamba),
                            {x, semialtezzaGambe, zGamba}, dimensioniGamba);
        greenhouse_detail::aggiungiCuboColorato(scene, bancoId, cubeGeometry, "Traversa laterale" + suffisso,
                            {x, quotaTraverse, 0.0f}, {semiprofilo, semiprofilo, zGamba - semiprofilo});
        greenhouse_detail::aggiungiCuboColorato(scene, bancoId, cubeGeometry,
                            lato < 0.0f ? "Traversa posteriore" : "Traversa anteriore",
                            {0.0f, quotaTraverse, z}, {xGamba - semiprofilo, semiprofilo, semiprofilo});
    }
    greenhouse_detail::aggiungiCuboColorato(scene, bancoId, cubeGeometry, "Piano da lavoro",
                        {0.0f, quotaPiano - semispessorePiano, 0.0f},
                        {semidimensioniPiano.x, semispessorePiano, semidimensioniPiano.y}, legnoBanco);
    greenhouse_detail::aggiungiCuboColorato(scene, bancoId, cubeGeometry, "Ripiano inferiore",
                        {0.0f, 0.25f, 0.0f}, {1.06f, 0.03f, 0.36f}, legnoRipianoInferiore);
    greenhouse_detail::aggiungiCuboColorato(scene, bancoId, cubeGeometry, "Fondo vaschetta",
                        {xVaschetta, quotaPiano + semispessoreFondo, 0.0f},
                        {semilarghezzaVaschetta, semispessoreFondo, semiprofonditaVaschetta}, coloreFondo);

    for (const float lato : {-1.0f, 1.0f}) {
        greenhouse_detail::aggiungiCuboColorato(scene, bancoId, cubeGeometry, lato < 0.0f ? "Sponda SX" : "Sponda DX",
                            {xVaschetta + lato * (semilarghezzaVaschetta - semispessoreSponda), quotaSponde, 0.0f},
                            {semispessoreSponda, semialtezzaSponda, semiprofonditaVaschetta}, terracotta);
        greenhouse_detail::aggiungiCuboColorato(scene, bancoId, cubeGeometry,
                            lato < 0.0f ? "Sponda posteriore" : "Sponda anteriore",
                            {xVaschetta, quotaSponde, lato * (semiprofonditaVaschetta - semispessoreSponda)},
                            {semilarghezzaVaschetta - 2.0f * semispessoreSponda, semialtezzaSponda, semispessoreSponda},
                            terracotta);
    }

    return bancoId;
}

std::size_t GreenhouseBuilder::creaAnnaffiatoio(Scene& scene, std::size_t cylinderGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cylinderGeometry});

    constexpr float altezzaCorpo = 0.205f;
    constexpr float raggioCorpo = 0.115f;
    constexpr float semialtezzaBordo = 0.011f;
    constexpr float quotaBocca = altezzaCorpo + 2.0f * semialtezzaBordo;
    constexpr glm::vec3 coloreCorpo(0.23f, 0.47f, 0.42f);
    constexpr glm::vec3 coloreManico(0.12f, 0.29f, 0.26f);
    constexpr glm::vec3 coloreDiffusore(0.76f, 0.64f, 0.34f);
    constexpr glm::vec3 nessunaRotazione(0.0f);
    constexpr glm::vec3 attaccoBeccuccio(0.087f, 0.075f, 0.0f);
    constexpr glm::vec3 gomito(0.155f, 0.112f, 0.0f);
    constexpr glm::vec3 punta(0.224f, 0.188f, 0.0f);
    constexpr std::array<glm::vec3, 7> puntiManico{{
        {-0.106f, 0.065f, 0.0f}, {-0.145f, 0.083f, 0.0f}, {-0.174f, 0.129f, 0.0f},
        {-0.172f, 0.181f, 0.0f}, {-0.145f, 0.227f, 0.0f}, {-0.098f, 0.242f, 0.0f}, {-0.058f, 0.193f, 0.0f}
    }};

    const std::size_t annaffiatoioId = scene.addObject("Annaffiatoio");
    constexpr float estensioneSegmento = 0.0015f;

    greenhouse_detail::aggiungiParteColorata(scene, annaffiatoioId, cylinderGeometry, "Recipiente", coloreCorpo)
        .setTRS({0.0f, altezzaCorpo * 0.5f, 0.0f}, nessunaRotazione, {raggioCorpo, altezzaCorpo * 0.5f, raggioCorpo});
    greenhouse_detail::aggiungiParteColorata(scene, annaffiatoioId, cylinderGeometry, "Bordo imboccatura", coloreCorpo)
        .setTRS({0.0f, altezzaCorpo + semialtezzaBordo, 0.0f}, nessunaRotazione, {0.055f, semialtezzaBordo, 0.055f});
    greenhouse_detail::aggiungiParteColorata(scene, annaffiatoioId, cylinderGeometry, "Imboccatura", {0.065f, 0.12f, 0.11f})
        .setTRS({0.0f, quotaBocca, 0.0f}, nessunaRotazione, {0.044f, 0.001f, 0.044f});

    greenhouse_detail::aggiungiSegmentoColorato(scene, annaffiatoioId, cylinderGeometry, "Beccuccio alla base",
                            attaccoBeccuccio, gomito, 0.024f, coloreCorpo, estensioneSegmento);
    greenhouse_detail::aggiungiSegmentoColorato(scene, annaffiatoioId, cylinderGeometry, "Beccuccio inclinato",
                            gomito, punta, 0.016f, coloreCorpo, estensioneSegmento);
    greenhouse_detail::aggiungiParteColorata(scene, annaffiatoioId, cylinderGeometry, "Diffusore", coloreDiffusore)
        .setTRS(punta, greenhouse_detail::rotazioneLungoY(punta - gomito), {0.035f, 0.009f, 0.035f});

    for (std::size_t i = 1; i < puntiManico.size(); ++i) {
        greenhouse_detail::aggiungiSegmentoColorato(scene, annaffiatoioId, cylinderGeometry, "Manico " + std::to_string(i),
                                puntiManico[i - 1], puntiManico[i], 0.011f, coloreManico, estensioneSegmento);
    }

    return annaffiatoioId;
}

std::size_t GreenhouseBuilder::creaImbuto(Scene& scene, std::size_t funnelGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {funnelGeometry});

    constexpr float raggioImbuto = 0.09f;
    constexpr float altezzaImbuto = 0.20f;
    constexpr glm::vec3 plasticaArancione(0.94f, 0.52f, 0.15f);

    const std::size_t imbutoId = scene.addObject("Imbuto");
    greenhouse_detail::aggiungiParteColorata(scene, imbutoId, funnelGeometry, "Imbuto", plasticaArancione)
        .setTRS(glm::vec3(0.0f), glm::vec3(0.0f), {raggioImbuto, altezzaImbuto, raggioImbuto});
    return imbutoId;
}

std::size_t GreenhouseBuilder::creaForbicioneGiardiniere(
    Scene& scene, std::size_t cubeGeometry, std::size_t cylinderGeometry, std::size_t bladeGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry, cylinderGeometry, bladeGeometry});

    constexpr float lunghezzaLama = 0.265f;
    constexpr float lunghezzaManico = 0.325f;
    constexpr float lunghezzaImpugnatura = 0.135f;
    constexpr float sovrapposizioneLama = 0.026f;
    constexpr float semiapertura = 10.0f;
    constexpr float semispessoreLama = 0.003f;
    constexpr float raggioImpugnatura = 0.020f;
    constexpr float quotaPerno = raggioImpugnatura + semispessoreLama;
    constexpr glm::vec3 acciaio(0.69f, 0.72f, 0.74f);
    constexpr glm::vec3 coloreImpugnatura(0.11f, 0.15f, 0.13f);
    constexpr glm::vec3 colorePerno(0.48f, 0.51f, 0.54f);

    const std::size_t forbicioneId = scene.addObject("Forbicione giardiniere");
    for (const float lato : {-1.0f, 1.0f}) {
        const float angolo = lato * semiapertura;
        const float radianti = glm::radians(angolo);
        const glm::vec3 direzione(std::sin(radianti), 0.0f, std::cos(radianti));
        const glm::vec3 fulcro(0.0f, quotaPerno + lato * semispessoreLama, 0.0f);
        const glm::vec3 rotazione(0.0f, angolo, 0.0f);
        const std::string suffisso = lato < 0.0f ? " SX" : " DX";

        greenhouse_detail::aggiungiParteColorata(scene, forbicioneId, bladeGeometry, "Lama" + suffisso, acciaio)
            .setTRS(fulcro, rotazione, {0.025f, semispessoreLama, lunghezzaLama});
        greenhouse_detail::aggiungiParteColorata(scene, forbicioneId, cubeGeometry, "Manico" + suffisso, greenhouse_detail::verdeTelaio)
            .setTRS(fulcro - direzione * ((lunghezzaManico - sovrapposizioneLama) * 0.5f), rotazione,
                    {0.011f, 0.005f, (lunghezzaManico + sovrapposizioneLama) * 0.5f});
        greenhouse_detail::aggiungiParteColorata(scene, forbicioneId, cylinderGeometry, "Impugnatura" + suffisso, coloreImpugnatura)
            .setTRS(fulcro - direzione * (lunghezzaManico - lunghezzaImpugnatura * 0.5f), greenhouse_detail::rotazioneLungoY(direzione),
                    {raggioImpugnatura, lunghezzaImpugnatura * 0.5f, raggioImpugnatura});
    }
    greenhouse_detail::aggiungiParteColorata(scene, forbicioneId, cylinderGeometry, "Perno", colorePerno)
        .setTRS({0.0f, quotaPerno, 0.0f}, glm::vec3(0.0f), {0.022f, 0.012f, 0.022f});

    return forbicioneId;
}
