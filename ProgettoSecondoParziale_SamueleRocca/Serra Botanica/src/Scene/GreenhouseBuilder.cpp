#include "GreenhouseBuilder.h"
#include "GreenhouseBuilderDetail.h"
#include "ObjLoader.h"
#include "ShapeGenerator.h"
#include "TextureLibrary.h"
#include <array>
#include <cmath>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <utility>

namespace {
constexpr float semiprofonditaSerra = 2.0f * greenhouse_detail::semidimensioniPavimento.z;
constexpr float centroCampoZ = -27.0f;
constexpr glm::vec2 semidimensioniCampo(3.0f, 8.5f);
constexpr float ingressoCampoZ = centroCampoZ + semidimensioniCampo.y;
constexpr float lunghezzaViale = -semiprofonditaSerra - ingressoCampoZ;
constexpr float quotaPrato = -0.035f;
constexpr float quotaCampo = -0.015f;

void portaPernoAllaBase(Object& modello) {
    auto perno = modello.pivot();
    perno.y = 0.0f;
    modello.setPivot(perno);
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param cubo Indice della geometria del cubo.
 * @param sfera Indice della geometria della sfera.
 * @param cilindro Indice della geometria del cilindro.
 * @param triangolo Indice della geometria del prisma triangolare.
 * @return Sorgenti luminose in coordinate mondo.
 *
 * Posiziona campate, pareti, porte e lampade delle due sale.
 */
std::vector<Downlight> creaStrutturaSerra(
    Scene& scene, std::size_t cubo, std::size_t sfera, std::size_t cilindro, std::size_t triangolo)
{
    GreenhouseBuilder::creaPavimentoSerra(scene, cubo);
    constexpr int numeroCampate = 8;
    constexpr float passo = 2.0f * semiprofonditaSerra / numeroCampate;
    constexpr float semialtezzaParete = greenhouse_detail::altezzaGronda * 0.5f;
    constexpr glm::vec3 semidimensioniParete(
        passo * 0.5f, semialtezzaParete, greenhouse_detail::semispessoreTelaioPannello);
    constexpr float dislivello = greenhouse_detail::altezzaColmo - greenhouse_detail::altezzaGronda;
    const float larghezzaFalda = std::hypot(greenhouse_detail::semilarghezzaSerra, dislivello);
    const float inclinazioneFalda = glm::degrees(std::atan2(dislivello, greenhouse_detail::semilarghezzaSerra));
    for (int i = 0; i <= numeroCampate; ++i) {
        const float z = -semiprofonditaSerra + i * passo;
        const bool haRaccordi = i < numeroCampate;
        scene.object(GreenhouseBuilder::creaCampataSerra(scene, cubo, haRaccordi))
            .setTRS({0.0f, 0.0f, z}, glm::vec3(0.0f), {1.0f, 1.0f, passo * 0.5f});
        if (!haRaccordi) break;

        const float centroZ = z + passo * 0.5f;
        for (const float lato : {-1.0f, 1.0f}) {
            auto& pannelloLaterale = scene.object(GreenhouseBuilder::creaPannelloVetrato(
                scene, cubo, passo - 0.10f, greenhouse_detail::altezzaGronda - 0.06f));
            pannelloLaterale.setTRS({lato * greenhouse_detail::semilarghezzaSerra, semialtezzaParete, centroZ},
                                    {0.0f, 90.0f, 0.0f});
            pannelloLaterale.addCollisionBox(-semidimensioniParete, semidimensioniParete);
            scene.object(GreenhouseBuilder::creaPannelloVetrato(scene, cubo, larghezzaFalda - 0.05f, passo - 0.10f))
                .setTRS({lato * greenhouse_detail::semilarghezzaSerra * 0.5f,
                         greenhouse_detail::altezzaGronda + dislivello * 0.5f, centroZ},
                        {90.0f, 0.0f, -lato * inclinazioneFalda});
        }
    }

    for (const float lato : {-1.0f, 1.0f}) {
        const glm::vec3 posizione(0.0f, 0.0f, lato * semiprofonditaSerra);
        const glm::vec3 rotazione(0.0f, lato > 0.0f ? 0.0f : 180.0f, 0.0f);
        scene.object(GreenhouseBuilder::creaFacciataSerra(scene, cubo, triangolo)).setTRS(posizione, rotazione);
        scene.object(GreenhouseBuilder::creaPortaSerra(scene, cubo)).setTRS(posizione, rotazione);
    }

    constexpr float distanzaLampadaDalCentro = 3.5f;
    constexpr float sottoDiffusore =
        greenhouse_detail::quotaLocaleDiffusore - greenhouse_detail::semispessoreDiffusore - 0.01f;
    std::vector<Downlight> luci;
    for (float z : {distanzaLampadaDalCentro, -distanzaLampadaDalCentro}) {
        const glm::vec3 posizioneLampada(0.0f, greenhouse_detail::altezzaColmo, z);
        scene.object(GreenhouseBuilder::creaLampadaSerra(scene, cilindro, sfera)).setTRS(posizioneLampada);
        luci.push_back({posizioneLampada + glm::vec3(0.0f, sottoDiffusore, 0.0f)});
    }
    GreenhouseBuilder::creaDivisorioSerra(scene, cubo, triangolo);
    return luci;
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param textures Archivio condiviso delle texture.
 * @param percorso Percorso del modello OBJ.
 * @return Indice dell’oggetto oppure nessun valore se il caricamento fallisce.
 *
 * Segnala gli errori di importazione e permette di proseguire con gli altri modelli.
 */
std::optional<std::size_t> caricaModello(Scene& scene, TextureLibrary& textures, const char* percorso)
{
    try {
        return ObjLoader::loadInto(scene, textures, percorso);
    } catch (const std::runtime_error& errore) {
        std::cerr << "Caricamento di " << percorso << ": " << errore.what() << '\n';
        return std::nullopt;
    }
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param textures Archivio condiviso delle texture.
 *
 * Posiziona la pianta importata e imposta la soglia alfa delle foglie.
 */
void aggiungiPiantaInVaso(Scene& scene, TextureLibrary& textures)
{
    const auto id = caricaModello(scene, textures, "models/potted_plant/potted_plant_02_4k.obj");
    if (!id) return;

    auto& pianta = scene.object(*id);
    pianta.setTRS({3.55f, 0.0f, 2.95f}, {0.0f, -20.0f, 0.0f});
    pianta.addCollisionBox({-0.237f, 0.0f, -0.235f}, {0.237f, 0.337f, 0.235f});
    for (auto& parte : pianta.instances) {
        if (parte.materialName == "potted_plant_02_leaves") {
            parte.material.alphaCutoff = 0.5f;
        }
    }
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param textures Archivio condiviso delle texture.
 * @param cubo Indice della geometria del cubo.
 * @param sfera Indice della geometria della sfera.
 * @param cilindro Indice della geometria del cilindro.
 * @param vaso Indice della geometria del vaso.
 * @param imbuto Indice della geometria dell’imbuto.
 * @param lama Indice della geometria della lama.
 * @param foglia Indice della geometria della foglia.
 * @param cilindroPiante Indice del cilindro usato per gli steli.
 *
 * Distribuisce i fiori nell’aiuola e sui banchi e dispone gli attrezzi da rinvaso.
 */
void allestisciSalaFiorita(
    Scene& scene, TextureLibrary& textures, std::size_t cubo, std::size_t sfera, std::size_t cilindro,
    std::size_t vaso, std::size_t imbuto, std::size_t lama, std::size_t foglia, std::size_t cilindroPiante)
{
    const glm::vec3 aiuola(-2.70f, 0.0f, 3.45f);
    scene.object(GreenhouseBuilder::creaAiuola(scene, cubo)).setTRS(aiuola);
    scene.object(GreenhouseBuilder::creaFelce(scene, cilindroPiante, foglia))
        .setTRS(aiuola + glm::vec3(0.0f, GreenhouseBuilder::quotaTerriccioAiuola, 0.0f));

    constexpr glm::vec3 coloriPetali[] = {
        {0.98f, 0.96f, 0.88f}, {0.97f, 0.57f, 0.73f}, {0.98f, 0.80f, 0.32f}
    };
    for (int i = 0; i < 10; ++i) {
        const glm::vec3 posizione = aiuola + glm::vec3(
            i % 2 == 0 ? -0.65f : 0.65f, GreenhouseBuilder::quotaTerriccioAiuola, -1.20f + (i / 2) * 0.60f);
        scene.object(GreenhouseBuilder::creaMargherita(scene, cilindroPiante, foglia, sfera, coloriPetali[i % 3]))
            .setTRS(posizione, {0.0f, 17.0f * i, 0.0f}, glm::vec3(0.85f + 0.10f * (i % 3)));
    }

    const glm::vec3 bancoFiori(3.55f, 0.0f, 4.65f);
    scene.object(GreenhouseBuilder::creaBancoFiori(scene, cubo)).setTRS(bancoFiori);
    for (int i = 0; i < 4; ++i) {
        const glm::vec3 posizione = bancoFiori + glm::vec3(0.0f, greenhouse_detail::quotaBancoFiori, -0.75f + i * 0.50f);
        scene.object(GreenhouseBuilder::creaVaso(scene, vaso, cilindro)).setTRS(posizione);
        scene.object(GreenhouseBuilder::creaMargherita(scene, cilindroPiante, foglia, sfera, coloriPetali[i % 3]))
            .setTRS(posizione + glm::vec3(0.0f, greenhouse_detail::quotaTerriccioVaso, 0.0f), {-18.0f, 30.0f * i, 0.0f});
    }

    const glm::vec3 bancoAttrezzi(3.15f, 0.0f, 1.65f);
    scene.object(GreenhouseBuilder::creaBancoRinvaso(scene, cubo)).setTRS(bancoAttrezzi);
    scene.object(GreenhouseBuilder::creaAnnaffiatoio(scene, cilindro))
        .setTRS(bancoAttrezzi + glm::vec3(0.70f, GreenhouseBuilder::quotaPianoRinvaso, 0.14f),
                {0.0f, 25.0f, 0.0f});
    scene.object(GreenhouseBuilder::creaForbicioneGiardiniere(scene, cubo, cilindro, lama))
        .setTRS(bancoAttrezzi + glm::vec3(0.09f, GreenhouseBuilder::quotaPianoRinvaso, 0.04f),
                {0.0f, -27.0f, 0.0f});
    scene.object(GreenhouseBuilder::creaImbuto(scene, imbuto))
        .setTRS(bancoAttrezzi + glm::vec3(0.80f, GreenhouseBuilder::quotaPianoRinvaso, -0.27f));
    aggiungiPiantaInVaso(scene, textures);
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param textures Archivio condiviso delle texture.
 *
 * Importa una pianta e ne distribuisce le copie sui due lati del sentiero.
 */
void piantaMais(Scene& scene, TextureLibrary& textures)
{
    const auto primaPianta = caricaModello(scene, textures, "models/corn-plant/corn-plant.obj");
    if (!primaPianta) return;

    auto& modelloMais = scene.object(*primaPianta);
    portaPernoAllaBase(modelloMais);
    modelloMais.addCollisionBox({-0.22f, 0.0f, -0.22f}, {0.22f, 2.0f, 0.22f});
    constexpr int piantePerFila = 12;
    constexpr float passo = 2.0f * semidimensioniCampo.y / piantePerFila;
    constexpr float distanzaDalSentiero =
        (semidimensioniCampo.x + greenhouse_detail::semilarghezzaSentiero) * 0.5f;
    for (int fila = 0; fila < 2; ++fila) {
        const float x = fila == 0 ? -distanzaDalSentiero : distanzaDalSentiero;
        for (int i = 0; i < piantePerFila; ++i) {
            const auto id = fila == 0 && i == 0 ? *primaPianta : scene.duplicateObject(*primaPianta);
            auto& mais = scene.object(id);
            mais.name = "Mais " + std::to_string(fila + 1) + "." + std::to_string(i + 1);
            mais.setTRS({x, quotaCampo, centroCampoZ - semidimensioniCampo.y + (i + 0.5f) * passo},
                        {0.0f, 15.0f + 37.0f * (i + fila), 0.0f},
                        glm::vec3(0.65f + 0.025f * (i % 3)));
        }
    }
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param textures Archivio condiviso delle texture.
 *
 * Posiziona il modello del ratto all’ingresso del campo.
 */
void aggiungiRatto(Scene& scene, TextureLibrary& textures)
{
    const auto id = caricaModello(scene, textures, "models/street_rat/street_rat.obj");
    if (!id) return;

    auto& ratto = scene.object(*id);
    portaPernoAllaBase(ratto);
    ratto.setTRS({-1.35f, quotaCampo, ingressoCampoZ - 0.85f},
                 {0.0f, -55.0f, 0.0f}, glm::vec3(1.8f));
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param cubo Indice della geometria del cubo.
 * @param vaso Indice della geometria del vaso.
 * @param sfera Indice della geometria della sfera.
 * @param cilindro Indice della geometria del cilindro.
 * @param foglia Indice della geometria della foglia.
 * @param cilindroPiante Indice del cilindro usato per gli steli.
 *
 * Dispone gli scaffali lungo le pareti e alterna le specie nei vasi.
 */
void allestisciSalaScaffali(Scene& scene, std::size_t cubo, std::size_t vaso,
                           std::size_t sfera, std::size_t cilindro, std::size_t foglia, std::size_t cilindroPiante)
{
    constexpr glm::vec3 legno(0.59f, 0.39f, 0.24f);
    constexpr glm::vec3 coloriVasi[] = {
        {0.63f, 0.35f, 0.23f}, {0.23f, 0.46f, 0.57f}, {0.77f, 0.71f, 0.59f}
    };
    constexpr float scalePiante[] = {0.50f, 0.46f, 0.33f};
    constexpr glm::vec3 mezzeMisure(0.43f, 0.95f, 0.87f);
    constexpr float semispessore = 0.035f;
    for (float lato : {-1.0f, 1.0f}) {
        for (int i = 0; i < 3; ++i) {
            const glm::vec3 base(lato * 3.55f, 0.0f, -1.35f - 2.10f * i);
            const auto id = scene.addObject("Scaffale a quattro scomparti");
            auto& scaffale = scene.object(id);
            scaffale.setTRS(base);
            scaffale.addCollisionBox({-mezzeMisure.x, 0.0f, -mezzeMisure.z},
                                     {mezzeMisure.x, 2.0f * mezzeMisure.y, mezzeMisure.z});

            for (float quota : {0.12f, mezzeMisure.y, 2.0f * mezzeMisure.y - semispessore}) {
                greenhouse_detail::aggiungiCuboColorato(scene, id, cubo, "Ripiano",
                    {0.0f, quota, 0.0f}, {mezzeMisure.x, semispessore, mezzeMisure.z}, legno);
            }
            for (float z : {-mezzeMisure.z + semispessore, 0.0f, mezzeMisure.z - semispessore}) {
                greenhouse_detail::aggiungiCuboColorato(scene, id, cubo, "Pannello verticale",
                    {0.0f, mezzeMisure.y, z},
                    {mezzeMisure.x, mezzeMisure.y, semispessore}, legno);
            }

            for (int ripiano = 0; ripiano < 2; ++ripiano) {
                const float quota = (ripiano == 0 ? 0.12f : mezzeMisure.y) + semispessore;
                for (int scomparto = 0; scomparto < 2; ++scomparto) {
                    const int tipo = (i + 2 * ripiano + scomparto + (lato > 0.0f ? 1 : 0)) % 3;
                    const float scalaVaso = 0.85f + tipo * 0.12f;
                    const glm::vec3 posizione = base + glm::vec3(0.0f, quota, scomparto == 0 ? -0.42f : 0.42f);
                    auto& contenitore = scene.object(GreenhouseBuilder::creaVaso(scene, vaso, cilindro));
                    contenitore.instances.front().color = coloriVasi[tipo];
                    contenitore.setTRS(posizione, glm::vec3(0.0f), glm::vec3(scalaVaso));

                    std::size_t pianta;
                    if (tipo == 0) {
                        pianta = GreenhouseBuilder::creaMargherita(scene, cilindroPiante, foglia, sfera);
                    } else if (tipo == 1) {
                        pianta = GreenhouseBuilder::creaAgave(scene, foglia);
                    } else {
                        pianta = GreenhouseBuilder::creaFelce(scene, cilindroPiante, foglia);
                    }
                    scene.object(pianta).setTRS(
                        posizione + glm::vec3(0.0f, scalaVaso * greenhouse_detail::quotaTerriccioVaso, 0.0f),
                        {0.0f, 31.0f * (i + scomparto), 0.0f}, glm::vec3(scalePiante[tipo]));
                }
            }
        }
    }
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param cubo Indice della geometria del cubo.
 *
 * Collega i moduli della staccionata e orienta il cancelletto in posizione aperta.
 */
void recintaCampo(Scene& scene, std::size_t cubo)
{
    constexpr float lato = semidimensioniCampo.x + 0.16f;
    constexpr float estremita = semidimensioniCampo.y + 0.13f;
    constexpr float apertura = greenhouse_detail::semilarghezzaSentiero + 0.09f;
    constexpr int campateLaterali = 8;
    constexpr float passo = 2.0f * estremita / campateLaterali;
    constexpr float lunghezzaTestata = lato - apertura;
    constexpr float mezzoPalo = greenhouse_detail::semispessorePaloStaccionata;
    constexpr float lunghezzaAnta = 2.0f * (apertura - mezzoPalo) - 0.04f;

    const auto posizionaModulo = [&](float x, float z, float angolo, float lunghezza, bool ultimo = false) {
        const auto id = GreenhouseBuilder::creaStaccionata(scene, cubo, lunghezza, ultimo);
        scene.object(id).setTRS({x, quotaPrato, centroCampoZ + z}, {0.0f, angolo, 0.0f});
    };

    posizionaModulo(-apertura, estremita, 180.0f, lunghezzaTestata);
    for (int i = 0; i < campateLaterali; ++i) {
        posizionaModulo(-lato, estremita - i * passo, 90.0f, passo);
    }
    constexpr int campateFondo = 3;
    constexpr float passoFondo = 2.0f * lato / campateFondo;
    for (int i = 0; i < campateFondo; ++i) {
        posizionaModulo(-lato + i * passoFondo, -estremita, 0.0f, passoFondo);
    }
    for (int i = 0; i < campateLaterali; ++i) {
        posizionaModulo(lato, -estremita + i * passo, -90.0f, passo);
    }
    posizionaModulo(lato, estremita, 180.0f, lunghezzaTestata, true);

    const auto id = GreenhouseBuilder::creaCancelletto(scene, cubo, lunghezzaAnta);
    scene.object(id).setTRS({-apertura, quotaPrato, centroCampoZ + estremita + mezzoPalo},
                            {0.0f, -90.0f, 0.0f});
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param textures Archivio condiviso delle texture.
 *
 * Posiziona il trattore e distribuisce le copie del fascio di paglia.
 */
void aggiungiTrattoreEPaglia(Scene& scene, TextureLibrary& textures)
{
    constexpr glm::vec3 posizioneTrattore(6.5f, quotaPrato, ingressoCampoZ - 1.7f);
    if (const auto id = caricaModello(scene, textures, "models/tractor/tractor.obj")) {
        auto& trattore = scene.object(*id);
        trattore.name = "Trattore";
        portaPernoAllaBase(trattore);
        trattore.setTRS(posizioneTrattore, {0.0f, -10.0f, 0.0f}, glm::vec3(0.85f));
        trattore.addCollisionBox({-1.19f, 0.0f, -2.36f}, {1.19f, 3.03f, 2.36f});
    }

    const auto paglia = caricaModello(scene, textures, "models/plant-fiber-bundle/plant-fiber-bundle.obj");
    if (!paglia) return;
    portaPernoAllaBase(scene.object(*paglia));

    constexpr std::array<glm::vec3, 7> posizioniPaglia{{
        {-0.72f, 0.0f, 2.52f}, {-1.00f, 0.0f, 3.0f}, {-0.30f, 0.0f, 3.05f},
        {0.36f, 0.0f, 2.66f}, {0.63f, 0.0f, 3.24f}, {-0.45f, 0.04f, 2.67f},
        {0.0f, 0.0f, 3.42f}
    }};
    for (std::size_t i = 0; i < posizioniPaglia.size(); ++i) {
        const auto id = i == 0 ? *paglia : scene.duplicateObject(*paglia);
        auto& fascio = scene.object(id);
        fascio.name = "Paglia " + std::to_string(i + 1);
        fascio.setTRS(posizioneTrattore + posizioniPaglia[i], {0.0f, 18.0f + 37.0f * i, 0.0f},
                      glm::vec3(1.15f + 0.15f * (i % 3)));
    }
}

/**
 * @param scene Scena che contiene gli oggetti e le geometrie.
 * @param textures Archivio condiviso delle texture.
 * @param cubo Indice della geometria del cubo.
 * @param sfera Indice della geometria della sfera.
 * @param cilindro Indice della geometria del cilindro.
 * @param foglia Indice della geometria della foglia.
 *
 * Prepara prato, sentieri, coltivazioni e filari di agrumi.
 */
void allestisciEsterno(Scene& scene, TextureLibrary& textures, std::size_t cubo, std::size_t sfera,
                       std::size_t cilindro, std::size_t foglia)
{
    constexpr glm::vec2 semidimensioniPrato(27.0f, 32.0f);
    const auto geometriaPrato = scene.addGeometry(ShapeGenerator::terrain(semidimensioniPrato));
    const auto prato = scene.addObject("Prato");
    auto& terreno = greenhouse_detail::aggiungiParteColorata(
        scene, prato, geometriaPrato, "Prato e colline", {0.26f, 0.42f, 0.17f});
    terreno.material.specularColor = glm::vec3(0.0f);
    terreno.material.fogFlatHalfSize = semidimensioniPrato;
    if (auto texture = textures.loadOrWarn("textures/prato-verde.png")) {
        terreno.material.diffuseTexture = std::move(texture);
        terreno.material.tintDiffuseTexture = false;

        const auto& geometria = scene.geometry(geometriaPrato);
        const glm::vec3 dimensioni = geometria.boundsMax() - geometria.boundsMin();
        constexpr float latoRipetizione = 2.0f;
        terreno.material.uvTiling = glm::vec2(dimensioni.x, dimensioni.z) / latoRipetizione;
    }
    auto& superficie = scene.object(prato);
    superficie.setTRS({0.0f, quotaPrato, -12.0f});
    constexpr float x = semidimensioniPrato.x;
    constexpr float z = semidimensioniPrato.y;
    superficie.addCollisionBox({-x - 1.0f, 0.0f, -z}, {-x, 2.0f, z});
    superficie.addCollisionBox({x, 0.0f, -z}, {x + 1.0f, 2.0f, z});
    superficie.addCollisionBox({-x, 0.0f, -z - 1.0f}, {x, 2.0f, -z});
    superficie.addCollisionBox({-x, 0.0f, z}, {x, 2.0f, z + 1.0f});

    const auto campo = scene.addObject("Campo di mais");
    const auto indiceViale = GreenhouseBuilder::creaPavimentoTerra(
        scene, textures, cubo, campo, {0.0f, centroCampoZ}, semidimensioniCampo, lunghezzaViale);
    scene.object(campo).setTRS({0.0f, quotaCampo, 0.0f});

    constexpr float fineSentieroIngresso = GreenhouseBuilder::zPartenzaVisita;
    constexpr float semilunghezzaIngresso = (fineSentieroIngresso - semiprofonditaSerra) * 0.5f;
    auto fasciaIngresso = scene.object(campo).instances[indiceViale];
    fasciaIngresso.name = "Terra battuta all'ingresso";
    auto posizioneIngresso = fasciaIngresso.position();
    auto scalaIngresso = fasciaIngresso.scale();
    fasciaIngresso.material.uvTiling.y *= semilunghezzaIngresso / scalaIngresso.z;
    posizioneIngresso.z = semiprofonditaSerra + semilunghezzaIngresso;
    scalaIngresso.z = semilunghezzaIngresso;
    fasciaIngresso.setTRS(posizioneIngresso, fasciaIngresso.rotation(), scalaIngresso);
    auto& ingresso = scene.object(scene.addObject("Sentiero d'ingresso"));
    ingresso.setTRS({0.0f, quotaCampo, 0.0f});
    ingresso.instances.push_back(std::move(fasciaIngresso));

    recintaCampo(scene, cubo);
    piantaMais(scene, textures);
    aggiungiRatto(scene, textures);
    aggiungiTrattoreEPaglia(scene, textures);

    const auto arancio = GreenhouseBuilder::creaAgrume(scene, cilindro, sfera, foglia);
    constexpr int alberiPerFila = 4;
    constexpr float passoAlberi = lunghezzaViale / alberiPerFila;
    for (const float lato : {-1.0f, 1.0f}) {
        for (int i = 0; i < alberiPerFila; ++i) {
            const auto id = lato < 0.0f && i == 0 ? arancio : scene.duplicateObject(arancio);
            scene.object(id).setTRS({lato * 2.25f, quotaPrato, -semiprofonditaSerra - (i + 0.5f) * passoAlberi},
                                    {0.0f, lato * 32.0f + i * 53.0f, 0.0f}, glm::vec3(1.32f + (i % 2) * 0.10f));
        }
    }
}
}

std::vector<Downlight> GreenhouseBuilder::creaScenaSerra(
    Scene& scene, std::size_t cubo, std::size_t sfera, std::size_t cilindro)
{
    greenhouse_detail::verificaGeometrie(scene, {cubo, sfera, cilindro});

    const auto triangolo = scene.addGeometry(ShapeGenerator::triangle());
    const auto vaso = scene.addGeometry(ShapeGenerator::pot());
    const auto imbuto = scene.addGeometry(ShapeGenerator::funnel());
    const auto lama = scene.addGeometry(ShapeGenerator::blade());
    const auto foglia = scene.addGeometry(ShapeGenerator::leaf());
    const auto sferaPiante = scene.addGeometry(ShapeGenerator::sphere(28, 14));
    const auto cilindroPiante = scene.addGeometry(ShapeGenerator::cylinder(28));

    TextureLibrary textures;
    auto luci = creaStrutturaSerra(scene, cubo, sfera, cilindro, triangolo);
    allestisciSalaFiorita(scene, textures, cubo, sferaPiante, cilindro, vaso, imbuto, lama, foglia, cilindroPiante);
    allestisciSalaScaffali(scene, cubo, vaso, sferaPiante, cilindro, foglia, cilindroPiante);
    allestisciEsterno(scene, textures, cubo, sferaPiante, cilindroPiante, foglia);
    return luci;
}
