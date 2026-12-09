#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Direzioni possibili per il movimento della camera
enum CameraMovement {
	FORWARD,
	BACKWARD,
	LEFT,
	RIGHT,
	UP,
	DOWN
};

// Costanti globali per i valori predefiniti della camera
const float YAW = -90.0f;       // Rotazione asse Y (guardare a destra/sinistra)
const float PITCH = 0.0f;       // Rotazione asse X (guardare su/giù)
const float SPEED = 2.5f;       // Velocità di movimento base
const float SENSITIVITY = 0.1f; // Sensibilità del mouse
const float ZOOM = 45.0f;       // Field of View (FOV)

/**
 * @class Camera
 * @brief Gestisce i vettori di orientamento, la posizione e la generazione delle matrici di vista/proiezione.
 * Non gestisce direttamente l'input, ma fornisce i metodi per alterare il suo stato.
 */
class Camera {
public:
	// Costruttore con vettori
	Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch);

	// Restituisce la matrice LookAt per trasformare le coordinate mondo in coordinate vista
	glm::mat4 getViewMatrix();

	// Elabora l'input da tastiera (calcola la nuova posizione basata sulla velocità)
	void processKeyboard(CameraMovement direction, float deltaTime);

	// Elabora il movimento del mouse per aggiornare Yaw e Pitch (rotazione visuale)
	void processMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch = true);

	// Elabora la rotella del mouse per lo zoom (modifica il FOV)
	void processMouseScroll(float yoffset);

	// Genera un raggio 3D (Raycasting) dalla posizione del mouse sullo schermo verso il mondo 3D
	// Utile per il "Picking" (selezione degli oggetti)
	glm::vec3 getRayFromMouse(float mouseX, float mouseY, int screenWidth, int screenHeight, glm::mat4 projectionMatrix);

	// Getters
	float getZoom();
	glm::vec3 getPosition();

	// Calcola la matrice di proiezione prospettica in base all'aspect ratio corrente
	glm::mat4 getProjection(float aspectRatio);

	// Calcola dove si troverebbe la camera SE si muovesse (utile per collision detection preventiva)
	glm::vec3 getProposedPosition(CameraMovement direction, float deltaTime);

	// Setters diretti
	void setPosition(glm::vec3 newPosition) { position = newPosition; }
	void setFront(glm::vec3 newFront) { front = newFront; }
	void setUp(glm::vec3 newUp) { up = newUp; }
	void setRight(glm::vec3 newRight) { right = newRight; }

	// Aggiorna manualmente gli angoli di Eulero (es. per reset o controller orbitali)
	void setYawPitch(float newYaw, float newPitch) {
		yaw = newYaw;
		pitch = newPitch;
	}

private:
	// Ricalcola i vettori Front, Right e Up basandosi sugli angoli Yaw e Pitch aggiornati
	void updateCameraVectors();

	// Attributi della camera
	glm::vec3 position;
	glm::vec3 front;
	glm::vec3 up;
	glm::vec3 right;
	glm::vec3 worldUp;

	// Angoli di Eulero
	float yaw;
	float pitch;

	// Opzioni camera
	float movementSpeed;
	float mouseSensitivity;
	float zoom;

	// Piani di clipping
	float near = 0.1f;
	float far = 100.0f;
};