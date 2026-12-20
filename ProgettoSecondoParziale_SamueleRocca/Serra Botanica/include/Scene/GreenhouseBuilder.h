#pragma once
#include "LightingSettings.h"
#include <cstddef>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

class Scene;
class TextureLibrary;

class GreenhouseBuilder {
public:
    static constexpr float zPartenzaVisita = 14.0f;
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param sphereGeometry Indice della geometria della sfera.
     * @param cylinderGeometry Indice della geometria del cilindro.
     * @return Luci sotto i diffusori, a partire dalla sala di ingresso.
     *
     * Allestisce le due sale, il viale e il campo e importa i modelli esterni disponibili.
     */
    static std::vector<Downlight> creaScenaSerra(
        Scene& scene, std::size_t cubeGeometry, std::size_t sphereGeometry,
        std::size_t cylinderGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     *
     * Riunisce le superfici piastrellate delle due sale in un unico oggetto.
     */
    static void creaPavimentoSerra(Scene& scene, std::size_t cubeGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param raccordi Vero per includere i raccordi del telaio.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Costruisce i montanti e i profili inclinati di una campata.
     */
    static std::size_t creaCampataSerra(Scene& scene, std::size_t cubeGeometry, bool raccordi);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param larghezza Larghezza esterna positiva del pannello.
     * @param altezza Altezza esterna positiva del pannello.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Racchiude una lastra trasparente in un telaio dimensionato sul pannello.
     */
    static std::size_t creaPannelloVetrato(
        Scene& scene, std::size_t cubeGeometry, float larghezza, float altezza);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Monta il telaio e le ante aperte lasciando libero il passaggio.
     */
    static std::size_t creaPortaSerra(Scene& scene, std::size_t cubeGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param triangleGeometry Indice della geometria del prisma triangolare.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Costruisce la parete esterna vetrata con il vano della porta.
     */
    static std::size_t creaFacciataSerra(
        Scene& scene, std::size_t cubeGeometry, std::size_t triangleGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param triangleGeometry Indice della geometria del prisma triangolare.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Crea la parete vetrata di separazione tra le due sale.
     */
    static std::size_t creaDivisorioSerra(
        Scene& scene, std::size_t cubeGeometry, std::size_t triangleGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cylinderGeometry Indice della geometria del cilindro.
     * @param sphereGeometry Indice della geometria della sfera.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Assembla la sospensione e il diffusore della lampada.
     */
    static std::size_t creaLampadaSerra(
        Scene& scene, std::size_t cylinderGeometry, std::size_t sphereGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Delimita il terriccio con quattro bordi e registra l’ingombro dell’aiuola.
     */
    static std::size_t creaAiuola(Scene& scene, std::size_t cubeGeometry);
    static constexpr float quotaTerriccioAiuola = 0.45f;
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param potGeometry Indice della geometria del vaso.
     * @param cylinderGeometry Indice della geometria del cilindro.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Abbina il vaso alla superficie del terriccio.
     */
    static std::size_t creaVaso(Scene& scene, std::size_t potGeometry, std::size_t cylinderGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cylinderGeometry Indice della geometria del cilindro.
     * @param leafGeometry Indice della geometria della foglia.
     * @param sphereGeometry Indice della geometria della sfera.
     * @param colorePetali Colore RGB dei petali.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Dispone petali e foglie attorno allo stelo della margherita.
     */
    static std::size_t creaMargherita(
        Scene& scene, std::size_t cylinderGeometry, std::size_t leafGeometry, std::size_t sphereGeometry,
        const glm::vec3& colorePetali = glm::vec3(0.98f, 0.96f, 0.88f));
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cylinderGeometry Indice della geometria del cilindro.
     * @param leafGeometry Indice della geometria della foglia.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Distribuisce le foglioline lungo le fronde della felce.
     */
    static std::size_t creaFelce(Scene& scene, std::size_t cylinderGeometry, std::size_t leafGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param leafGeometry Indice della geometria della foglia.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Orienta le foglie a rosetta attorno alla base dell’agave.
     */
    static std::size_t creaAgave(Scene& scene, std::size_t leafGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cylinderGeometry Indice della geometria del cilindro.
     * @param sphereGeometry Indice della geometria della sfera.
     * @param leafGeometry Indice della geometria della foglia.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Compone tronco, chioma e frutti dell’agrume.
     */
    static std::size_t creaAgrume(
        Scene& scene, std::size_t cylinderGeometry, std::size_t sphereGeometry, std::size_t leafGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Costruisce il banco per i vasi con un piano di assi.
     */
    static std::size_t creaBancoFiori(Scene& scene, std::size_t cubeGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Assembla il piano di lavoro, la vaschetta e i sostegni del banco.
     */
    static std::size_t creaBancoRinvaso(Scene& scene, std::size_t cubeGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param lunghezza Lunghezza del modulo lungo l’asse X locale.
     * @param conPaloFinale Vero per chiudere il modulo con un secondo palo.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Monta i pali e le due traverse di un tratto di recinzione.
     */
    static std::size_t creaStaccionata(
        Scene& scene, std::size_t cubeGeometry, float lunghezza, bool conPaloFinale = false);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param lunghezza Lunghezza del modulo lungo l’asse X locale.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Costruisce l’anta del recinto con traverse e rinforzo diagonale.
     */
    static std::size_t creaCancelletto(Scene& scene, std::size_t cubeGeometry, float lunghezza);
    static constexpr float quotaPianoRinvaso = 1.0f;
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cylinderGeometry Indice della geometria del cilindro.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Compone il corpo, il beccuccio e il manico dell’annaffiatoio.
     */
    static std::size_t creaAnnaffiatoio(Scene& scene, std::size_t cylinderGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param funnelGeometry Indice della geometria dell’imbuto.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Aggiunge l’imbuto usando la superficie di rivoluzione condivisa.
     */
    static std::size_t creaImbuto(Scene& scene, std::size_t funnelGeometry);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param cylinderGeometry Indice della geometria del cilindro.
     * @param bladeGeometry Indice della geometria della lama.
     * @return Indice del nuovo oggetto nella scena.
     *
     * Assembla lame, impugnature e perno delle forbici da giardinaggio.
     */
    static std::size_t creaForbicioneGiardiniere(
        Scene& scene, std::size_t cubeGeometry, std::size_t cylinderGeometry, std::size_t bladeGeometry);

    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param objectId Indice dell’oggetto a cui aggiungere le parti.
     * @param centroXZ Centro della superficie sul piano XZ.
     * @return Indice della prima parte aggiunta all’oggetto.
     *
     * Aggiunge il sottofondo e le file di piastrelle di una sala.
     */
    static std::size_t creaPavimentoPiastrellato(
        Scene& scene, std::size_t cubeGeometry, std::size_t objectId, const glm::vec2& centroXZ);
    /**
     * @param scene Scena che contiene gli oggetti e le geometrie.
     * @param textures Archivio condiviso delle texture.
     * @param cubeGeometry Indice della geometria del cubo.
     * @param objectId Indice dell’oggetto a cui aggiungere le parti.
     * @param centroXZ Centro della superficie sul piano XZ.
     * @param semidimensioniXZ Metà della larghezza e della profondità del campo.
     * @param prolungamentoSentiero Estensione del sentiero verso Z positivo.
     * @return Indice della prima parte aggiunta all’oggetto.
     *
     * Affianca due strisce coltivabili al sentiero centrale e assegna le texture disponibili.
     */
    static std::size_t creaPavimentoTerra(
        Scene& scene, TextureLibrary& textures, std::size_t cubeGeometry, std::size_t objectId,
        const glm::vec2& centroXZ, const glm::vec2& semidimensioniXZ, float prolungamentoSentiero);
};
