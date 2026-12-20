#pragma once
#include <glm/glm.hpp>
class Camera {
public:
    glm::vec3 position{0,4,18};
    glm::vec3 target{0,0,0};
    glm::vec3 up{0,1,0};
    float fovDegrees=45.0f;
    /**
     * @return Matrice di vista orientata dalla posizione della camera verso il bersaglio.
     */
    glm::mat4 view() const;
    /**
     * @param aspect Rapporto tra larghezza e altezza del framebuffer.
     * @return Matrice prospettica calcolata con il campo visivo verticale in gradi.
     */
    glm::mat4 projection(float aspect) const;
    /**
     * @param destination Nuova posizione della camera.
     *
     * Trasla insieme la camera e il bersaglio per conservare la direzione dello sguardo.
     */
    void setPosition(const glm::vec3& destination);
    /**
     * @param deltaX Spostamento orizzontale del mouse.
     * @param deltaY Spostamento verticale del mouse.
     * @param sensitivity Radianti di rotazione per unità di movimento del mouse.
     *
     * Ruota lo sguardo limitando l’inclinazione per evitare la verticale.
     */
    void rotateFreeLook(float deltaX, float deltaY, float sensitivity);
    /**
     * @param forward Distanza lungo la direzione di avanzamento.
     * @param right Distanza verso destra.
     * @return Spostamento sul piano XZ indipendente dall’inclinazione dello sguardo.
     *
     * Converte il movimento relativo alla camera in coordinate mondo.
     */
    glm::vec2 horizontalDisplacement(float forward, float right) const;
    /**
     * @param destination Nuove coordinate X e Z.
     *
     * Sposta la camera sul piano XZ mantenendo quota e orientamento.
     */
    void setHorizontalPosition(const glm::vec2& destination);
};
