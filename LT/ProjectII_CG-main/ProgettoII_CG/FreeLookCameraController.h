#pragma once
#include <glm/glm.hpp>
#include "CameraController.h"

/**
 * @class FreeLookCameraController
 * @brief Implementa controlli stile FPS (WASD + Mouse Look).
 */
class FreeLookCameraController : public CameraController {
private:
	float lastX, lastY;                     // Ultima posizione nota del cursore (per calcolare il delta)
	bool firstMouse;                        // Flag per evitare scatti al primo ingresso del mouse nella finestra
	bool isMiddleMouseButtonPressed = false;// Stato del tasto centrale (opzionale per funzionalità extra)

public:
	FreeLookCameraController(Camera& cam, float startX, float startY);
	~FreeLookCameraController() override = default;

	// Override dei metodi puri: implementazione specifica FPS
	void handleInput(Window& window, float deltaTime, const std::vector<SceneObject>& objects) override;
	void handleMouse(Window& window, float xpos, float ypos) override;
	void handleScroll(float yoffset) override;

private:
	// Controlla se la 'newPos' compenetra la bounding box degli oggetti nella scena
	bool checkCollision(const glm::vec3& newPos, const std::vector<SceneObject>& objects);
};