#include "GreenhouseBuilder.h"
#include "GreenhouseBuilderDetail.h"
#include "TextureLibrary.h"
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <cmath>
#include <string>

namespace {
constexpr glm::vec3 verdeAzzurroVetro(0.35f, 0.69f, 0.65f);
constexpr float semilarghezzaVanoPorta = 1.05f;
constexpr float altezzaVanoPorta = 2.40f;

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param objectId Indice dell’oggetto a cui aggiungere le parti.
 * @param geometryId Indice della geometria della parte.
 * @param nome Nome della parte.
 * @return Istanza della lastra appena aggiunta.
 *
 * Applica al vetro un’opacità ridotta e disabilita l’illuminazione del materiale.
 */
Instance& aggiungiVetro(Scene& scene, std::size_t objectId, std::size_t geometryId, const std::string& nome)
{
    auto& parte = greenhouse_detail::aggiungiParteColorata(scene, objectId, geometryId, nome, verdeAzzurroVetro);
    parte.material.opacity = 0.13f;
    parte.material.lighting = false;
    return parte;
}
}

void GreenhouseBuilder::creaPavimentoSerra(Scene& scene, std::size_t cubeGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});

    const std::size_t pavimentoId = scene.addObject("Pavimento serra");
    creaPavimentoPiastrellato(scene, cubeGeometry, pavimentoId, {0.0f, greenhouse_detail::semidimensioniPavimento.z});
    creaPavimentoPiastrellato(scene, cubeGeometry, pavimentoId, {0.0f, -greenhouse_detail::semidimensioniPavimento.z});
}

std::size_t GreenhouseBuilder::creaCampataSerra(Scene& scene, std::size_t cubeGeometry, bool raccordi)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});

    constexpr float semiprofondita = 1.0f;
    constexpr float semispessoreTelaio = 0.065f;
    constexpr float semispessoreRaccordo = 0.045f;
    constexpr float dislivelloFalda = greenhouse_detail::altezzaColmo - greenhouse_detail::altezzaGronda;
    const float inclinazioneFalda = glm::degrees(std::atan2(dislivelloFalda, greenhouse_detail::semilarghezzaSerra));
    const float semilunghezzaFalda = std::hypot(greenhouse_detail::semilarghezzaSerra, dislivelloFalda) * 0.5f;
    const glm::vec3 colmo(0.0f, greenhouse_detail::altezzaColmo, 0.0f);
    const std::size_t campataId = scene.addObject("Campata serra");

    const auto aggiungiProfilo = [&](const std::string& nome, const glm::vec3& centro,
                                    const glm::vec3& semidimensioni, float rotazioneZ = 0.0f) {
        auto& profilo = greenhouse_detail::aggiungiParteColorata(scene, campataId, cubeGeometry, nome, greenhouse_detail::verdeTelaio);
        profilo.setTRS(centro, {0.0f, 0.0f, rotazioneZ}, semidimensioni);
    };

    const auto aggiungiRaccordo = [&](const std::string& nome, const glm::vec3& attacco) {
        if (!raccordi) return;
        aggiungiProfilo(nome, attacco + glm::vec3(0.0f, 0.0f, semiprofondita),
                        {semispessoreRaccordo, semispessoreRaccordo, semiprofondita});
    };

    for (const float lato : {-1.0f, 1.0f}) {
        const std::string suffisso = lato < 0.0f ? " SX" : " DX";
        const glm::vec3 gronda(lato * greenhouse_detail::semilarghezzaSerra, greenhouse_detail::altezzaGronda, 0.0f);
        const glm::vec3 centroFalda = (gronda + colmo) * 0.5f;
        aggiungiProfilo("Montante" + suffisso, {gronda.x, greenhouse_detail::altezzaGronda * 0.5f, 0.0f},
                        {semispessoreTelaio, greenhouse_detail::altezzaGronda * 0.5f, semispessoreTelaio});
        aggiungiProfilo("Trave falda" + suffisso, centroFalda,
                        {semilunghezzaFalda, semispessoreTelaio, semispessoreTelaio},
                        -lato * inclinazioneFalda);
        aggiungiRaccordo("Raccordo laterale basso" + suffisso, {gronda.x, 1.03f, 0.0f});
        aggiungiRaccordo("Raccordo laterale alto" + suffisso, {gronda.x, 2.16f, 0.0f});
        aggiungiRaccordo("Raccordo di gronda" + suffisso, gronda);
        aggiungiRaccordo("Raccordo di falda" + suffisso, centroFalda);
    }
    aggiungiRaccordo("Raccordo di colmo", colmo);

    return campataId;
}

std::size_t GreenhouseBuilder::creaPannelloVetrato(
    Scene& scene, std::size_t cubeGeometry, float larghezza, float altezza)
{
    if (!std::isfinite(larghezza) || !std::isfinite(altezza) || larghezza <= 0.0f || altezza <= 0.0f) {
        throw std::invalid_argument("Larghezza e altezza del pannello devono essere finite e positive");
    }
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});

    constexpr float semispessoreTelaio = greenhouse_detail::semispessoreTelaioPannello;
    constexpr float semispessoreVetro = 0.008f;
    const float larghezzaProfilo = std::min(0.06f, std::min(larghezza, altezza) * 0.1f);
    const float semiprofilo = larghezzaProfilo * 0.5f;
    const float semilarghezza = larghezza * 0.5f;
    const float semialtezza = altezza * 0.5f;
    const float semilarghezzaInterna = semilarghezza - larghezzaProfilo;
    const float semialtezzaInterna = semialtezza - larghezzaProfilo;
    const float centroMontante = semilarghezza - semiprofilo;
    const float centroTraverso = semialtezza - semiprofilo;
    const glm::vec3 montante(semiprofilo, semialtezza, semispessoreTelaio);
    const glm::vec3 traverso(semilarghezzaInterna, semiprofilo, semispessoreTelaio);
    const glm::vec3 nessunaRotazione(0.0f);

    const std::size_t pannelloId = scene.addObject("Pannello vetrato");
    aggiungiVetro(scene, pannelloId, cubeGeometry, "Vetro")
        .setTRS(glm::vec3(0.0f), nessunaRotazione, {semilarghezzaInterna, semialtezzaInterna, semispessoreVetro});
    greenhouse_detail::aggiungiParteColorata(scene, pannelloId, cubeGeometry, "Montante SX", greenhouse_detail::verdeTelaio)
        .setTRS({-centroMontante, 0.0f, 0.0f}, nessunaRotazione, montante);
    greenhouse_detail::aggiungiParteColorata(scene, pannelloId, cubeGeometry, "Montante DX", greenhouse_detail::verdeTelaio)
        .setTRS({centroMontante, 0.0f, 0.0f}, nessunaRotazione, montante);
    greenhouse_detail::aggiungiParteColorata(scene, pannelloId, cubeGeometry, "Traverso inferiore", greenhouse_detail::verdeTelaio)
        .setTRS({0.0f, -centroTraverso, 0.0f}, nessunaRotazione, traverso);
    greenhouse_detail::aggiungiParteColorata(scene, pannelloId, cubeGeometry, "Traverso superiore", greenhouse_detail::verdeTelaio)
        .setTRS({0.0f, centroTraverso, 0.0f}, nessunaRotazione, traverso);

    return pannelloId;
}

std::size_t GreenhouseBuilder::creaPortaSerra(Scene& scene, std::size_t cubeGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});

    constexpr float semialtezzaVano = altezzaVanoPorta * 0.5f;
    constexpr float giocoTelaio = 0.008f;
    constexpr float semifuga = 0.016f;
    constexpr glm::vec3 montanteTelaio(0.0425f, semialtezzaVano, 0.055f);
    constexpr glm::vec3 traversoTelaio(semilarghezzaVanoPorta - 2.0f * montanteTelaio.x, 0.0425f, 0.055f);
    constexpr float semilarghezzaAnta = (traversoTelaio.x - giocoTelaio - semifuga) * 0.5f;
    constexpr float centroAntaY = semialtezzaVano - traversoTelaio.y;
    constexpr glm::vec3 montanteAnta(0.0275f, centroAntaY - giocoTelaio, 0.035f);
    constexpr glm::vec3 traversoAnta(semilarghezzaAnta - 2.0f * montanteAnta.x, 0.0425f, montanteAnta.z);
    constexpr glm::vec3 pannello(traversoAnta.x, montanteAnta.y - 2.0f * traversoAnta.y, 0.019f);

    const std::size_t portaId = scene.addObject("Porta serra");
    auto& porta = scene.object(portaId);

    greenhouse_detail::aggiungiCuboColorato(scene, portaId, cubeGeometry, "Traverso del telaio",
                        {0.0f, 2.0f * semialtezzaVano - traversoTelaio.y, 0.0f}, traversoTelaio);

    for (float lato : {-1.0f, 1.0f}) {
        const std::string suffisso = lato < 0.0f ? " SX" : " DX";
        const float xAnta = lato * (semifuga + semilarghezzaAnta);
        const float scartoMontante = lato * (semilarghezzaAnta - montanteAnta.x);
        const float scartoTraverso = montanteAnta.y - traversoAnta.y;
        const float xMontante = lato * (semilarghezzaVanoPorta - montanteTelaio.x);
        greenhouse_detail::aggiungiCuboColorato(scene, portaId, cubeGeometry, "Montante del telaio" + suffisso,
                            {xMontante, semialtezzaVano, 0.0f}, montanteTelaio);
        const std::size_t primaParteAnta = porta.instances.size();
        greenhouse_detail::aggiungiCuboColorato(scene, portaId, cubeGeometry, "Montante esterno anta" + suffisso,
                            {xAnta + scartoMontante, centroAntaY, 0.0f}, montanteAnta);
        greenhouse_detail::aggiungiCuboColorato(scene, portaId, cubeGeometry, "Montante centrale anta" + suffisso,
                            {xAnta - scartoMontante, centroAntaY, 0.0f}, montanteAnta);
        greenhouse_detail::aggiungiCuboColorato(scene, portaId, cubeGeometry, "Traverso inferiore anta" + suffisso,
                            {xAnta, centroAntaY - scartoTraverso, 0.0f}, traversoAnta);
        greenhouse_detail::aggiungiCuboColorato(scene, portaId, cubeGeometry, "Traverso superiore anta" + suffisso,
                            {xAnta, centroAntaY + scartoTraverso, 0.0f}, traversoAnta);
        aggiungiVetro(scene, portaId, cubeGeometry, "Pannello anta" + suffisso)
            .setTRS({xAnta, centroAntaY, 0.0f}, glm::vec3(0.0f), pannello);
        greenhouse_detail::aggiungiCuboColorato(scene, portaId, cubeGeometry, "Maniglia" + suffisso,
                            {lato * 0.126f, 1.04f, 0.04f},
                            {0.022f, 0.105f, 0.026f}, {0.78f, 0.60f, 0.27f});
        const glm::vec3 cerniera(xAnta + lato * semilarghezzaAnta, 0.0f, 0.0f);
        const glm::mat4 rotazione = glm::rotate(glm::translate(glm::mat4(1.0f), cerniera),
            glm::radians(90.0f * lato), glm::vec3(0.0f, 1.0f, 0.0f));
        const glm::mat4 apertura = glm::translate(rotazione, -cerniera);
        for (std::size_t i = primaParteAnta; i < porta.instances.size(); ++i) {
            porta.instances[i].sourceTransform = apertura;
        }
        porta.addCollisionBox(
            {xMontante - montanteTelaio.x, 0.0f, -montanteTelaio.z},
            {xMontante + montanteTelaio.x, altezzaVanoPorta, montanteTelaio.z});
        porta.addCollisionBox(
            {cerniera.x - montanteAnta.z, 0.0f, 0.0f},
            {cerniera.x + montanteAnta.z, 2.0f * centroAntaY, 2.0f * semilarghezzaAnta});
    }

    return portaId;
}

namespace {
/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param cubeGeometry Indice della geometria del cubo.
 * @param triangleGeometry Indice della geometria del prisma triangolare.
 * @param nome Nome della parete.
 * @return Indice della parete nella scena.
 *
 * Compone i pannelli laterali e il timpano lasciando libero il vano centrale.
 */
std::size_t creaPareteVetrata(
    Scene& scene, std::size_t cubeGeometry, std::size_t triangleGeometry, const char* nome)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry, triangleGeometry});

    constexpr float altezzaBasamento = 0.66f;
    constexpr float semispessoreBasamento = 0.12f;
    constexpr float semiprofilo = 0.045f;
    constexpr float semispessoreVetro = 0.008f;
    constexpr float centroLaterale = (greenhouse_detail::semilarghezzaSerra + semilarghezzaVanoPorta) * 0.5f;
    constexpr float semilarghezzaLaterale = (greenhouse_detail::semilarghezzaSerra - semilarghezzaVanoPorta) * 0.5f;
    constexpr float semilarghezzaVetroLaterale = semilarghezzaLaterale - 2.0f * semiprofilo;
    constexpr float bordoGronda = greenhouse_detail::altezzaGronda - semiprofilo;
    constexpr float bordoVetroLaterale = altezzaBasamento + 2.0f * semiprofilo;
    constexpr float bordoVetroCentrale = altezzaVanoPorta + 2.0f * semiprofilo;
    constexpr glm::vec3 coloreBasamento(0.43f, 0.45f, 0.39f);

    const std::size_t pareteId = scene.addObject(nome);
    auto& parete = scene.object(pareteId);
    const auto impostaRettangolo = [](Instance& parte, float x, float base, float cima,
                                     float semilarghezza, float semispessore) {
        parte.setTRS({x, (base + cima) * 0.5f, 0.0f}, glm::vec3(0.0f),
                     {semilarghezza, (cima - base) * 0.5f, semispessore});
    };
    const auto aggiungiRettangolo = [&](const std::string& nome, float x, float base, float cima,
                                       float semilarghezza, float semispessore,
                                       const glm::vec3& colore = greenhouse_detail::verdeTelaio) -> Instance& {
        auto& parte = greenhouse_detail::aggiungiParteColorata(scene, pareteId, cubeGeometry, nome, colore);
        impostaRettangolo(parte, x, base, cima, semilarghezza, semispessore);
        return parte;
    };

    for (const float lato : {-1.0f, 1.0f}) {
        const std::string suffisso = lato < 0.0f ? " SX" : " DX";
        const float x = lato * centroLaterale;
        parete.addCollisionBox(
            {x - semilarghezzaLaterale, 0.0f, -semispessoreBasamento},
            {x + semilarghezzaLaterale, greenhouse_detail::altezzaGronda, semispessoreBasamento});
        auto& basamento = aggiungiRettangolo("Basamento" + suffisso, x, 0.0f, altezzaBasamento,
                                             semilarghezzaLaterale, semispessoreBasamento, coloreBasamento);
        basamento.material.specularColor = glm::vec3(0.0f);
        aggiungiRettangolo("Montante esterno" + suffisso, lato * (greenhouse_detail::semilarghezzaSerra - semiprofilo),
                           altezzaBasamento, bordoGronda, semiprofilo, semiprofilo);
        aggiungiRettangolo("Montante del vano" + suffisso, lato * (semilarghezzaVanoPorta + semiprofilo),
                           altezzaBasamento, bordoGronda, semiprofilo, semiprofilo);
        aggiungiRettangolo("Traverso laterale" + suffisso, x, altezzaBasamento, bordoVetroLaterale,
                           semilarghezzaVetroLaterale, semiprofilo);
        impostaRettangolo(aggiungiVetro(scene, pareteId, cubeGeometry, "Vetro laterale" + suffisso),
                          x, bordoVetroLaterale, bordoGronda, semilarghezzaVetroLaterale, semispessoreVetro);
    }

    parete.addCollisionBox(
        {-semilarghezzaVanoPorta, altezzaVanoPorta, -semiprofilo},
        {semilarghezzaVanoPorta, greenhouse_detail::altezzaGronda, semiprofilo});
    aggiungiRettangolo("Traverso sopra la porta", 0.0f, altezzaVanoPorta, bordoVetroCentrale,
                       semilarghezzaVanoPorta, semiprofilo);
    impostaRettangolo(aggiungiVetro(scene, pareteId, cubeGeometry, "Vetro sopra la porta"),
                      0.0f, bordoVetroCentrale, bordoGronda, semilarghezzaVanoPorta, semispessoreVetro);
    aggiungiRettangolo("Traverso di gronda", 0.0f, bordoGronda, greenhouse_detail::altezzaGronda + semiprofilo,
                       greenhouse_detail::semilarghezzaSerra, semiprofilo);
    aggiungiVetro(scene, pareteId, triangleGeometry, "Vetro del timpano")
        .setTRS({0.0f, greenhouse_detail::altezzaGronda, 0.0f}, glm::vec3(0.0f),
                {greenhouse_detail::semilarghezzaSerra, greenhouse_detail::altezzaColmo - greenhouse_detail::altezzaGronda, 1.0f});

    return pareteId;
}
}

std::size_t GreenhouseBuilder::creaFacciataSerra(
    Scene& scene, std::size_t cubeGeometry, std::size_t triangleGeometry)
{
    return creaPareteVetrata(scene, cubeGeometry, triangleGeometry, "Facciata serra");
}

std::size_t GreenhouseBuilder::creaDivisorioSerra(
    Scene& scene, std::size_t cubeGeometry, std::size_t triangleGeometry)
{
    return creaPareteVetrata(scene, cubeGeometry, triangleGeometry, "Divisorio serra");
}

std::size_t GreenhouseBuilder::creaLampadaSerra(
    Scene& scene, std::size_t cylinderGeometry, std::size_t sphereGeometry)
{
    greenhouse_detail::verificaGeometrie(scene, {cylinderGeometry, sphereGeometry});

    constexpr float semilunghezzaStelo = 0.185f;
    constexpr float raggioParalume = 0.29f;
    constexpr float raggioDiffusore = 0.243f;
    constexpr glm::vec3 avorioDiffusore(0.96f, 0.91f, 0.77f);
    constexpr glm::vec3 nessunaRotazione(0.0f);

    const std::size_t lampadaId = scene.addObject("Lampada serra");
    greenhouse_detail::aggiungiParteColorata(scene, lampadaId, cylinderGeometry, "Stelo", greenhouse_detail::verdeTelaio)
        .setTRS({0.0f, -semilunghezzaStelo, 0.0f}, nessunaRotazione,
                {0.013f, semilunghezzaStelo, 0.013f});
    greenhouse_detail::aggiungiParteColorata(scene, lampadaId, sphereGeometry, "Paralume", greenhouse_detail::verdeTelaio)
        .setTRS({0.0f, -0.455f, 0.0f}, nessunaRotazione, {raggioParalume, 0.105f, raggioParalume});
    auto& diffusore = greenhouse_detail::aggiungiParteColorata(
        scene, lampadaId, sphereGeometry, "Diffusore", avorioDiffusore);
    diffusore.setTRS({0.0f, greenhouse_detail::quotaLocaleDiffusore, 0.0f}, nessunaRotazione,
                     {raggioDiffusore, greenhouse_detail::semispessoreDiffusore, raggioDiffusore});
    diffusore.material.lighting = false;

    return lampadaId;
}

std::size_t GreenhouseBuilder::creaPavimentoPiastrellato(
    Scene& scene, std::size_t cubeGeometry, std::size_t objectId, const glm::vec2& centroXZ)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});

    constexpr int colonne = 20;
    constexpr int righe = 14;
    const auto gruppoPiastrelle = centroXZ.y > 0.0f
        ? InstancingGroup::FlowerRoomTiles : InstancingGroup::ShelfRoomTiles;
    constexpr float spessorePiastrella = 0.012f;
    constexpr float fuga = 0.008f;
    constexpr float passoX = 2.0f * greenhouse_detail::semidimensioniPavimento.x / colonne;
    constexpr float passoZ = 2.0f * greenhouse_detail::semidimensioniPavimento.z / righe;
    constexpr glm::vec3 semidimensioniPiastrella(
        (passoX - fuga) * 0.5f, spessorePiastrella * 0.5f, (passoZ - fuga) * 0.5f);
    constexpr glm::vec3 tonalita[] = {
        {0.66f, 0.71f, 0.70f}, {0.63f, 0.68f, 0.67f},
        {0.69f, 0.73f, 0.71f}, {0.65f, 0.69f, 0.68f}
    };

    const std::size_t parteId = scene.object(objectId).instances.size();
    auto& sottofondo = greenhouse_detail::aggiungiParteColorata(
        scene, objectId, cubeGeometry, "Sottofondo e fughe", {0.41f, 0.43f, 0.42f});
    sottofondo.setTRS({centroXZ.x, -greenhouse_detail::semidimensioniPavimento.y - spessorePiastrella * 0.5f, centroXZ.y},
                      glm::vec3(0.0f),
                      {greenhouse_detail::semidimensioniPavimento.x,
                       greenhouse_detail::semidimensioniPavimento.y - spessorePiastrella * 0.5f,
                       greenhouse_detail::semidimensioniPavimento.z});
    sottofondo.material.specularColor = glm::vec3(0.03f);

    for (int riga = 0; riga < righe; ++riga) {
        for (int colonna = 0; colonna < colonne; ++colonna) {
            const float x = centroXZ.x - greenhouse_detail::semidimensioniPavimento.x + (colonna + 0.5f) * passoX;
            const float z = centroXZ.y - greenhouse_detail::semidimensioniPavimento.z + (riga + 0.5f) * passoZ;
            const auto colore = tonalita[(colonna + 3 * riga + (colonna * riga) % 7) % 4];
            auto& piastrella = greenhouse_detail::aggiungiParteColorata(
                scene, objectId, cubeGeometry,
                "Piastrella " + std::to_string(riga + 1) + "-" + std::to_string(colonna + 1), colore);
            piastrella.setTRS({x, -semidimensioniPiastrella.y, z},
                              glm::vec3(0.0f), semidimensioniPiastrella);
            piastrella.material.specularColor = glm::vec3(0.10f);
            piastrella.instancingGroup = gruppoPiastrelle;
        }
    }
    return parteId;
}

std::size_t GreenhouseBuilder::creaPavimentoTerra(
    Scene& scene, TextureLibrary& textures, std::size_t cubeGeometry, std::size_t objectId,
    const glm::vec2& centroXZ, const glm::vec2& semidimensioniXZ, float prolungamentoSentiero)
{
    greenhouse_detail::verificaGeometrie(scene, {cubeGeometry});

    constexpr float semilarghezzaSentiero = greenhouse_detail::semilarghezzaSentiero;
    const float semilarghezzaLaterale = (semidimensioniXZ.x - semilarghezzaSentiero) * 0.5f;
    const float distanzaLaterale = semilarghezzaSentiero + semilarghezzaLaterale;

    const auto terriccio = textures.loadOrWarn("textures/farm_soil_diff_1k.jpg");
    const auto ghiaia = textures.loadOrWarn("textures/gravelly_sand_diff_2k.jpg");

    const auto aggiungiFascia = [&](const char* nome, const glm::vec2& centro, const glm::vec2& semidimensioni,
                                   glm::vec3 colore, const std::shared_ptr<Texture2D>& texture) {
        auto& fascia = greenhouse_detail::aggiungiParteColorata(scene, objectId, cubeGeometry, nome, colore);
        constexpr float spessore = greenhouse_detail::semidimensioniPavimento.y;
        fascia.setTRS({centro.x, -spessore, centro.y}, glm::vec3(0.0f), {semidimensioni.x, spessore, semidimensioni.y});
        fascia.material.specularColor = glm::vec3(0.03f);
        if (texture) {
            constexpr float latoRipetizione = 0.5f;
            fascia.color = glm::vec3(1.0f);
            fascia.material.diffuseTexture = texture;
            fascia.material.uvTiling = 2.0f * semidimensioni / latoRipetizione;
        }
    };

    const std::size_t parteId = scene.object(objectId).instances.size();
    const float mezzoProlungamento = prolungamentoSentiero * 0.5f;
    aggiungiFascia("Sentiero in terra battuta", centroXZ + glm::vec2(0.0f, mezzoProlungamento),
                  {semilarghezzaSentiero, semidimensioniXZ.y + mezzoProlungamento}, {0.62f, 0.46f, 0.31f}, ghiaia);
    aggiungiFascia("Terra coltivabile SX", centroXZ - glm::vec2(distanzaLaterale, 0.0f),
                  {semilarghezzaLaterale, semidimensioniXZ.y}, {0.42f, 0.28f, 0.18f}, terriccio);
    aggiungiFascia("Terra coltivabile DX", centroXZ + glm::vec2(distanzaLaterale, 0.0f),
                  {semilarghezzaLaterale, semidimensioniXZ.y}, {0.42f, 0.28f, 0.18f}, terriccio);
    return parteId;
}
