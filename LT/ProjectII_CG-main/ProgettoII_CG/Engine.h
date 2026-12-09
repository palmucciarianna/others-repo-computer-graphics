#pragma once
#include <memory>
#include <vector>
#include <glm/glm.hpp>

#include "CameraController.h"
#include "SceneObject.h"
#include "SkyBox.h"
#include "LightManager.h"
#include "Renderer.h"
#include "ShadingType.h"
#include "SceneManager.h"

// Forward declarations
class Window;
class Camera;
class Mesh;
class Texture;

// Stati possibili per la modalità di controllo camera
enum CameraMode {
	MODE_FREELOOK,   // WASD + Mouse look (FPS)
	MODE_ORBIT,      // Rotazione attorno a un punto
	MODE_NAVIGATION  // Altre modalità
};

class Engine {
private:
	// Finestra GLFW (gestita tramite shared_ptr)
	std::shared_ptr<Window> window;

	// --- Componenti 3D Core ---
	std::shared_ptr<Camera> camera;               // La camera attiva
	std::unique_ptr<CameraController> cameraController; // Il "cervello" che muove la camera corrente

	std::vector<SceneObject> objects;             // Lista di oggetti nella scena
	std::unique_ptr<SkyBox> skybox;               // Sfondo cubemap
	std::unique_ptr<Renderer> renderer;           // Classe responsabile delle chiamate OpenGL
	std::shared_ptr<Mesh> debugLineMesh;          // Mesh per debug (es. visualizzare raggi/griglie)

	// --- Gestione Stati ---
	CameraMode currentMode = MODE_FREELOOK;

	// --- GESTIONE LUCI ---
	// Manager centralizzato per luci puntiformi, direzionali e spot
	LightManager lightManager;

	// Manager per caricamento/salvataggio scene
	SceneManager sceneManager;

	// --- Selezione e Materiali ---
	SceneObject* selectedObject = nullptr; // Puntatore all'oggetto correntemente selezionato (picking)
	float materialShininess = 32.0f;       // Parametro globale speculare (default)

	bool useBlinnPhong = false;            // Toggle per cambiare modello di illuminazione (Phong vs Blinn-Phong)

public:
	Engine() = default;
	~Engine();

	// Avvia il Game Loop principale
	void run();

	// Cambia la modalità della camera (reinizializza il CameraController appropriato)
	void setCameraMode(CameraMode mode);

	// Getter per l'interfaccia GUI (ImGui necessita di accedere ai dati delle luci)
	LightManager& getLightManager() { return lightManager; }

private:
	// Inizializzazione OpenGL, Window, ImGui e risorse
	void init();

	// Polling degli eventi di input
	void processInput();

	// Logica di gioco (fisica, movimenti) indipendente dal frame rate grazie a 'delta'
	void update(float delta);

	// Disegno della scena
	void render();

	// Logica per selezionare un oggetto 3D cliccandoci sopra (Raycasting)
	void handleObjectSelection(float mouseX, float mouseY);
};