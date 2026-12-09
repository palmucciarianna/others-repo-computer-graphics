#include "FreeLookCameraController.h"
#include "SceneObject.h"
#include "Window.h"
#include "Camera.h"

FreeLookCameraController::FreeLookCameraController(Camera& cam, float startX, float startY)
    : CameraController(cam), lastX(startX), lastY(startY), firstMouse(true) {
    this->attachCamera(cam);
}

void FreeLookCameraController::handleInput(Window& window, float deltaTime, const std::vector<SceneObject>& objects) {
    GLFWwindow* w = window.getGLFWWindow();

    // Toggle cursore con tasto centrale (per poter usare i menu ImGui senza muovere la camera)
    if (glfwGetMouseButton(w, GLFW_MOUSE_BUTTON_MIDDLE) == GLFW_PRESS) {
        if (!isMiddleMouseButtonPressed) {
            glfwSetInputMode(w, GLFW_CURSOR, GLFW_CURSOR_DISABLED); // Blocca mouse al centro
            isMiddleMouseButtonPressed = true;
            firstMouse = true;
        }
    }
    else {
        if (isMiddleMouseButtonPressed) {
            glfwSetInputMode(w, GLFW_CURSOR, GLFW_CURSOR_NORMAL); // Sblocca mouse
            isMiddleMouseButtonPressed = false;
        }
    }

    // Mappatura tasti -> Direzione
    struct KeyDir { int key; CameraMovement dir; };
    KeyDir keys[] = {
        {GLFW_KEY_W, FORWARD}, {GLFW_KEY_S, BACKWARD},
        {GLFW_KEY_A, LEFT},    {GLFW_KEY_D, RIGHT},
        {GLFW_KEY_E, UP},      {GLFW_KEY_Q, DOWN}
    };

    for (auto& kd : keys) {
        if (glfwGetKey(w, kd.key) == GLFW_PRESS) {
            // LOGICA COLLISIONI:
            // 1. Chiedi alla camera dove andrebbe SE si muovesse
            glm::vec3 nextPos = camera->getProposedPosition(kd.dir, deltaTime);

            // 2. Controlla se quella posizione futura compenetra un oggetto
            if (!checkCollision(nextPos, objects)) {
                // 3. Solo se è libero, applica il movimento reale
                camera->setPosition(nextPos);
            }
        }
    }
}

void FreeLookCameraController::handleMouse(Window& window, float xpos, float ypos) {
    // Ruota solo se siamo in modalità "cattura mouse"
    if (!isMiddleMouseButtonPressed) return;

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // Invertito (y coordinate range va dall'alto in basso)
    lastX = xpos;
    lastY = ypos;

    camera->processMouseMovement(xoffset, yoffset);
}

void FreeLookCameraController::handleScroll(float yoffset) {
    camera->processMouseScroll(yoffset);
}

// Rilevamento collisioni Sfera-Sfera (Semplificato)
bool FreeLookCameraController::checkCollision(const glm::vec3& newPos, const std::vector<SceneObject>& objects) {
    float cameraRadius = 0.5f; // "Hitbox" della camera

    for (const auto& obj : objects) {
        // Approssimazione: usiamo la media delle scale come raggio della sfera dell'oggetto
        float objRadius = (obj.scale.x + obj.scale.y + obj.scale.z) / 3.0f;

        float distance = glm::distance(newPos, obj.position);

        if (distance < (cameraRadius + objRadius)) {
            return true; // C'è collisione
        }
    }
    return false;
}