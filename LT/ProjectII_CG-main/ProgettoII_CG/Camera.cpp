#include "Camera.h"
#include "Window.h"

// Costruttore: Inizializza posizione e angoli, poi calcola i vettori direzionali
Camera::Camera(glm::vec3 position, glm::vec3 up, float yaw, float pitch)
	: front(glm::vec3(0.0f, 0.0f, -1.0f)), movementSpeed(SPEED), mouseSensitivity(SENSITIVITY), zoom(ZOOM)
{
	this->position = position;
	this->worldUp = up;
	this->yaw = yaw;
	this->pitch = pitch;
	updateCameraVectors();
}

// Genera la View Matrix usando l'algoritmo LookAt.
// Trasforma le coordinate dal "World Space" al "View Space" (dal punto di vista della camera).
glm::mat4 Camera::getViewMatrix() {
	return glm::lookAt(position, position + front, up);
}

// Gestisce il movimento di base aggiornando la posizione vettoriale
void Camera::processKeyboard(CameraMovement direction, float deltaTime) {
	float velocity = movementSpeed * deltaTime;
	if (direction == FORWARD)
		position += front * velocity;
	if (direction == BACKWARD)
		position -= front * velocity;
	if (direction == LEFT)
		position -= right * velocity;
	if (direction == RIGHT)
		position += right * velocity;
	if (direction == UP)
		position += worldUp * velocity;
	if (direction == DOWN)
		position -= worldUp * velocity;
}

// Aggiorna gli angoli di Eulero (Yaw e Pitch) basandosi sul delta del mouse
void Camera::processMouseMovement(float xoffset, float yoffset, GLboolean constrainPitch) {
	xoffset *= mouseSensitivity;
	yoffset *= mouseSensitivity;

	yaw += xoffset;
	pitch += yoffset;

	// Clamping del Pitch: impedisce alla camera di ribaltarsi se guardi troppo in alto/basso
	// (evita il problema del Gimbal Lock)
	if (constrainPitch) {
		if (pitch > 89.0f)
			pitch = 89.0f;
		if (pitch < -89.0f)
			pitch = -89.0f;
	}

	// Dopo aver cambiato gli angoli, ricalcoliamo i vettori Front/Right/Up
	updateCameraVectors();
}

// Elabora lo zoom modificando il Field of View (FOV)
void Camera::processMouseScroll(float yoffset) {
	zoom -= (float)yoffset;
	if (zoom < 1.0f) zoom = 1.0f;
	if (zoom > 45.0f) zoom = 45.0f;
}

// --- RAYCASTING (Mouse Picking) ---
// Questo metodo proietta un punto 2D (mouse) in un raggio 3D nel mondo.
// Segue la pipeline grafica al contrario: Screen -> NDC -> Clip -> Eye -> World.
glm::vec3 Camera::getRayFromMouse(float mouseX, float mouseY, int screenWidth, int screenHeight, glm::mat4 projection) {

	// 1. Normalized Device Coordinates (NDC)
	// Trasforma le coordinate pixel (0 to width) in range [-1, 1]
	float x = (2.0f * mouseX) / screenWidth - 1.0f;
	float y = 1.0f - (2.0f * mouseY) / screenHeight; // Invertiamo Y (OpenGL ha Y in basso per le texture, in alto per NDC)
	float z = 1.0f; // 1.0f significa "fondo" del clip space, vogliamo un raggio che entra nello schermo

	glm::vec3 ray_nds = glm::vec3(x, y, z);

	// 2. Homogeneous Clip Coordinates
	glm::vec4 ray_clip = glm::vec4(ray_nds.x, ray_nds.y, -1.0, 1.0);

	// 3. Eye Space (Inverse Projection)
	// Annulliamo la prospettiva
	glm::vec4 ray_eye = glm::inverse(projection) * ray_clip;
	ray_eye = glm::vec4(ray_eye.x, ray_eye.y, -1.0, 0.0); // Z punta avanti (-1 in OpenGL), W=0 indica un vettore direzione (non un punto)

	// 4. World Space (Inverse View)
	// Annulliamo la rotazione/traslazione della camera per ottenere coordinate Mondo assolute
	glm::mat4 viewMatrix = getViewMatrix();
	glm::vec3 ray_wor = glm::vec3(glm::inverse(viewMatrix) * ray_eye);

	return glm::normalize(ray_wor);
}

float Camera::getZoom() { return zoom; }
glm::vec3 Camera::getPosition() { return position; }

glm::mat4 Camera::getProjection(float aspectRatio) {
	if (aspectRatio <= 0.0f) aspectRatio = 1.0f;
	if (near <= 0.0f) near = 0.1f;
	if (far <= near) far = 100.0f;
	return glm::perspective(glm::radians(zoom), aspectRatio, near, far);
}

// Simula dove sarebbe la camera nel prossimo frame (per collision detection)
glm::vec3 Camera::getProposedPosition(CameraMovement direction, float deltaTime) {
	float velocity = movementSpeed * deltaTime;
	glm::vec3 proposedPosition = position;

	if (direction == FORWARD) proposedPosition += front * velocity;
	if (direction == BACKWARD) proposedPosition -= front * velocity;
	if (direction == LEFT) proposedPosition -= right * velocity;
	if (direction == RIGHT) proposedPosition += right * velocity;
	if (direction == UP) proposedPosition += worldUp * velocity;
	if (direction == DOWN) proposedPosition -= worldUp * velocity;

	return proposedPosition;
}

// Matematica degli Angoli di Eulero -> Vettore Direzione
void Camera::updateCameraVectors() {
	// Calcolo coordinate sferiche
	glm::vec3 newFront;
	newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	newFront.y = sin(glm::radians(pitch));
	newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	front = glm::normalize(newFront);

	// Ricalcolo vettori ortogonali (Prodotto Vettoriale / Cross Product)
	right = glm::normalize(glm::cross(front, worldUp));
	up = glm::normalize(glm::cross(right, front));
}