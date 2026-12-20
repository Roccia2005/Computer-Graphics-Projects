#pragma once

#include "Camera.h"
#include "NavigationCollision.h"
struct GLFWwindow;

class InputController {
public:
    /**
     * @param initialVisitCamera Vista da ripristinare all’inizio della visita.
     * @param body Intervallo verticale e raggio del visitatore.
     *
     * Memorizza la vista iniziale e le dimensioni usate per le collisioni.
     */
    InputController(const Camera& initialVisitCamera, VisitorBody body);

    /**
     * @param window Finestra GLFW della visita.
     * @param camera Camera della visita.
     * @param dt Tempo trascorso dal fotogramma precedente, in secondi.
     * @param obstacles Volumi di collisione in coordinate mondo.
     *
     * Gestisce il menu e la chiusura della finestra. Durante la visita aggiorna orientamento e
     * posizione della camera.
     */
    void update(GLFWwindow* window, Camera& camera, float dt, const std::vector<Aabb>& obstacles);
    /**
     * @param camera Camera della visita.
     * @return Vista corrente con la quota degli occhi aggiornata.
     *
     * Applica l’abbassamento degli occhi a una copia della camera.
     */
    Camera visitView(const Camera& camera) const;
    /**
     * @return Vero mentre il pannello delle impostazioni intercetta i comandi.
     */
    bool settingsOpen() const { return settingsOpen_; }

private:
    struct VisitState {
        bool previousCrouch = false;
        bool previousReset = false;
        bool crouched = false;
        bool mouseReady = false;
        bool wasUnfocused = false;
        double lastMouseX = 0.0;
        double lastMouseY = 0.0;
        float eyeOffset = 0.0f;
    };

    /**
     * @param window Finestra GLFW della visita.
     * @param camera Camera della visita.
     * @param dt Tempo trascorso dal fotogramma precedente, in secondi.
     * @param crouchPressed Vero alla pressione del comando per abbassarsi.
     * @param resetPressed Vero alla pressione del comando di ripristino.
     * @param obstacles Volumi di collisione in coordinate mondo.
     *
     * Applica i comandi di movimento, il ripristino e la transizione tra le due altezze dello
     * sguardo.
     */
    void updateVisit(GLFWwindow* window, Camera& camera, float dt,
                     bool crouchPressed, bool resetPressed, const std::vector<Aabb>& obstacles);

    const Camera initialVisitCamera_;
    const VisitorBody body_;
    VisitState visit_;
    bool previousTab_ = false;
    bool previousEscape_ = false;
    bool settingsOpen_ = false;
};
