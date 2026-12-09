#pragma once
#include <vector>

// Forward declaration per evitare inclusioni circolari e ridurre tempi di compilazione
class Window;
class Camera;
struct SceneObject;

/**
 * @class CameraController
 * @brief Interfaccia base (classe astratta) per diverse logiche di controllo della camera.
 */
class CameraController {
protected:
    Camera* camera = nullptr; // Puntatore raw alla camera (non posseduto, solo referenziato)

public:
    CameraController(Camera& cam);
    virtual ~CameraController() = default;

    // Cambia la camera controllata da questo controller
    void attachCamera(Camera& camera);

    // --- Metodi virtuali puri (devono essere implementati dalle classi derivate) ---

    // Gestisce l'input da tastiera o gamepad ogni frame
    virtual void handleInput(Window& window, float deltaTime, const std::vector<SceneObject>& objects) = 0;

    // Gestisce il movimento del mouse
    virtual void handleMouse(Window& window, float xpos, float ypos) = 0;

    // Gestisce lo scroll
    virtual void handleScroll(float yoffset) = 0;
};