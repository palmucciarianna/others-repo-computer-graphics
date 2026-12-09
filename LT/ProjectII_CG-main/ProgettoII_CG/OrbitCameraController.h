#pragma once
#include "CameraController.h"
#include <glm/glm.hpp>

/**
 * @class OrbitCameraController
 * @brief Controller stile "Turntable" o CAD.
 * La camera guarda sempre verso un punto centrale (target) e si muove su una sfera attorno ad esso.
 */
class OrbitCameraController : public CameraController {
private:
    glm::vec3 center; // Il punto focale (Target) attorno cui ruotare
    float radius;     // Raggio della sfera (distanza dal target)
    float yaw;        // Angolo azimutale (rotazione orizzontale attorno al target)
    float pitch;      // Angolo di elevazione (rotazione verticale)

    // Variabili per gestire il drag del mouse
    float lastX, lastY;
    bool firstMouse;
    bool isDragging; // True solo quando il tasto del mouse è premuto

public:
    OrbitCameraController(Camera& cam, glm::vec3 target, float radius, float startX, float startY);

    // --- Override metodi virtuali ---

    // In modalità orbita, la tastiera potrebbe spostare il 'center' invece della camera
    void handleInput(Window& window, float deltaTime, const std::vector<SceneObject>& objects) override;

    // Ruota attorno all'oggetto (modifica yaw/pitch)
    void handleMouse(Window& window, float xpos, float ypos) override;

    // Avvicina o allontana la camera dal centro (modifica radius)
    void handleScroll(float yoffset) override;

private:
    // Converte coordinate sferiche (yaw, pitch, radius) in coordinate cartesiane (x, y, z)
    // e aggiorna la posizione della camera.
    void updateCameraPosition();
};