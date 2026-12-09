#pragma once
#include "CameraController.h"
#include <glm/glm.hpp>
#include <vector>
#include "SceneObject.h"

/**
 * @class NavigationCameraController
 * @brief Controller per muoversi nella scena (es. WASD) con gestione delle collisioni.
 * A differenza del FreeLook (che vola), questo è pensato per muoversi tra gli oggetti.
 */
class NavigationCameraController : public CameraController {
public:
    NavigationCameraController(Camera& cam, float startX, float startY);
    ~NavigationCameraController() override = default;

    // --- Strategy Pattern ---

    // Gestisce tastiera e collisioni con gli oggetti della scena
    void handleInput(Window& window, float deltaTime, const std::vector<SceneObject>& objects) override;

    // Gestisce la rotazione della visuale col mouse
    void handleMouse(Window& window, float xpos, float ypos) override;

    // Gestisce lo zoom (o cambio velocità)
    void handleScroll(float yoffset) override;

private:
    float lastX;
    float lastY;
    bool firstMouse;

    // Verifica se la nuova posizione proposta interseca la Bounding Box di un oggetto
    bool checkCollision(const glm::vec3& newPos, const std::vector<SceneObject>& objects);
};