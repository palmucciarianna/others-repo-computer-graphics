#include "NavigationCameraController.h"
#include "Window.h"
#include "Camera.h"
#include <GLFW/glfw3.h>
#include <iostream>

NavigationCameraController::NavigationCameraController(Camera& cam, float startX, float startY)
    : CameraController(cam), lastX(startX), lastY(startY), firstMouse(true)
{
}

// Gestione mouse
void NavigationCameraController::handleMouse(Window& window, float xpos, float ypos) {
    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    camera->processMouseMovement(xoffset, yoffset);
}

void NavigationCameraController::handleScroll(float yoffset) {
    camera->processMouseScroll(yoffset);
}

// Logica di input specifica per la navigazione
void NavigationCameraController::handleInput(Window& window, float deltaTime, const std::vector<SceneObject>& objects) {
    glm::vec3 nextPos = camera->getPosition();

    // Calcolo della posizione futura
    if (glfwGetKey(window.getGLFWWindow(), GLFW_KEY_W) == GLFW_PRESS)
        nextPos = camera->getProposedPosition(FORWARD, deltaTime);
    if (glfwGetKey(window.getGLFWWindow(), GLFW_KEY_S) == GLFW_PRESS)
        nextPos = camera->getProposedPosition(BACKWARD, deltaTime);
    if (glfwGetKey(window.getGLFWWindow(), GLFW_KEY_A) == GLFW_PRESS)
        nextPos = camera->getProposedPosition(LEFT, deltaTime);
    if (glfwGetKey(window.getGLFWWindow(), GLFW_KEY_D) == GLFW_PRESS)
        nextPos = camera->getProposedPosition(RIGHT, deltaTime);

    // Movimento verticale manuale
    if (glfwGetKey(window.getGLFWWindow(), GLFW_KEY_SPACE) == GLFW_PRESS)
        nextPos += glm::vec3(0.0f, 1.0f, 0.0f) * 2.5f * deltaTime;
    if (glfwGetKey(window.getGLFWWindow(), GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
        nextPos -= glm::vec3(0.0f, 1.0f, 0.0f) * 2.5f * deltaTime;

	// Controllo delle collisioni prima di muovere
    if (!checkCollision(nextPos, objects)) {
        camera->setPosition(nextPos);
    }
}

bool NavigationCameraController::checkCollision(const glm::vec3& newPos, const std::vector<SceneObject>& objects) {
    float cameraRadius = 0.5f;

    for (const auto& obj : objects) {
        // Calcolo raggio oggetto con margine di sicurezza (1.0f)
        float objRadius = (obj.scale.x + obj.scale.y + obj.scale.z) / 3.0f;
        float distance = glm::distance(newPos, obj.position);

        if (distance < (cameraRadius + objRadius)) {
            return true;
        }
    }
    return false;
}