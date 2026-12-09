#include "OrbitCameraController.h"
#include "Window.h"
#include "Camera.h"
#include <cmath>
#include <iostream>

OrbitCameraController::OrbitCameraController(Camera& cam, glm::vec3 target, float rad, float startX, float startY)
    : CameraController(cam), center(target), radius(rad), lastX(startX), lastY(startY),
    firstMouse(true), isDragging(false), yaw(0.0f), pitch(0.0f)
{
    updateCameraPosition();
}

// Input gestione stato
void OrbitCameraController::handleInput(Window& window, float deltaTime, const std::vector<SceneObject>& objects) {
    GLFWwindow* w = window.getGLFWWindow();

    if (glfwGetMouseButton(w, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        if (!isDragging) {
            glfwSetInputMode(w, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
            isDragging = true;
            firstMouse = true;
        }
    }
    else {
        if (isDragging) {
            glfwSetInputMode(w, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
            isDragging = false;
        }
    }
}

void OrbitCameraController::handleMouse(Window& window, float xpos, float ypos) {
    if (!isDragging) return;

    if (firstMouse) {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;
    lastX = xpos;
    lastY = ypos;

    xoffset *= 0.5f; // Sensibilità ridotta per precisione
    yoffset *= 0.5f;

    yaw -= xoffset;
    pitch += yoffset;

    // Evitiamo che la camera si capovolga
    if (pitch > 89.0f) pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    updateCameraPosition();
}

// Lo scroll qui cambia il raggio (distanza dal centro) invece del FOV
void OrbitCameraController::handleScroll(float yoffset) {
    radius -= yoffset;
    if (radius < 2.0f) radius = 2.0f;
    if (radius > 50.0f) radius = 50.0f;

    updateCameraPosition();
}

/**
 * @brief Calcola la posizione cartesiana da coordinate sferiche.
 * Formule:
 * x = r * cos(pitch) * sin(yaw)
 * y = r * sin(pitch)
 * z = r * cos(pitch) * cos(yaw)
 */
void OrbitCameraController::updateCameraPosition() {
    // 1. Posiziona la camera sulla superficie della sfera immaginaria
    float camX = center.x + radius * cos(glm::radians(pitch)) * sin(glm::radians(yaw));
    float camY = center.y + radius * sin(glm::radians(pitch));
    float camZ = center.z + radius * cos(glm::radians(pitch)) * cos(glm::radians(yaw));

    glm::vec3 newPos(camX, camY, camZ);
    camera->setPosition(newPos);

    // 2. Forza la camera a guardare verso il centro
    glm::vec3 frontDir = glm::normalize(center - newPos);
    camera->setFront(frontDir);

    // 3. Ricalcola i vettori ortogonali per mantenere la camera "dritta"
    glm::vec3 rightDir = glm::normalize(glm::cross(frontDir, glm::vec3(0, 1, 0)));
    camera->setRight(rightDir);

    glm::vec3 upDir = glm::normalize(glm::cross(rightDir, frontDir));
    camera->setUp(upDir);
}