#pragma once

struct GLFWwindow;
struct LightingSettings;
class Camera;

class GuiLayer {
public:
    /**
     * @param window Finestra GLFW della visita.
     *
     * Inizializza il contesto ImGui e i backend GLFW e OpenGL.
     */
    explicit GuiLayer(GLFWwindow* window);
    /**
     * Arresta i backend e distrugge il contesto ImGui.
     */
    ~GuiLayer();

    /**
     * Vieta la copia per evitare il doppio rilascio delle risorse.
     */
    GuiLayer(const GuiLayer&) = delete;
    /**
     * Vieta l’assegnazione per copia per preservare la proprietà esclusiva delle risorse.
     */
    GuiLayer& operator=(const GuiLayer&) = delete;

    /**
     * Avvia un fotogramma ImGui prima della costruzione dei pannelli.
     */
    void beginFrame();
    /**
     * @param lighting Configurazione delle luci e dei modelli di illuminazione.
     * @param skyboxAvailable Vero se tutte le facce della cubemap sono disponibili.
     *
     * Mostra le opzioni grafiche e aggiorna le impostazioni di illuminazione selezionate.
     */
    void drawSettings(LightingSettings& lighting, bool skyboxAvailable);
    /**
     * @param lighting Configurazione delle luci e dei modelli di illuminazione.
     * @param camera Camera della visita.
     * @param aspect Rapporto tra larghezza e altezza del framebuffer.
     *
     * Proietta le luci visibili sullo schermo e disegna le etichette quando richiesto.
     */
    void drawLightMarkers(const LightingSettings& lighting, const Camera& camera, float aspect) const;
    /**
     * Mostra le associazioni dei tasti e la frequenza dei fotogrammi.
     */
    static void drawVisitControls();
    /**
     * Conclude il fotogramma ImGui e disegna l’interfaccia sopra la scena.
     */
    void render();

    /**
     * @return Vero se è selezionato il disegno dei soli bordi.
     */
    bool wireframe() const { return wireframe_; }
    /**
     * @return Vero se è attiva la visualizzazione delle texture diffuse.
     */
    bool showTextures() const { return showTextures_; }
    /**
     * @return Vero se l’utente ha richiesto la visualizzazione del cielo.
     */
    bool showCubemap() const { return showCubemap_; }

private:
    bool wireframe_ = false;
    bool showTextures_ = true;
    bool showCubemap_ = true;
    bool showLightMarkers_ = false;
};
