#include "Engine.h"
#include <iostream>
#include <vector>
#include <limits>

#include "ImGuiManager.h"
#include "CameraController.h"
#include "FreeLookCameraController.h"
#include "OrbitCameraController.h"
#include "NavigationCameraController.h"
#include "Mesh.h"
#include "Window.h"
#include "Camera.h"
#include "ShaderManager.h"
#include "Shader.h"
#include "Timer.h"
#include "Texture.h"
#include "TextureManager.h"
#include "ShapeGenerator.h"
#include "SkyBox.h"
#include "Light.h"
#include "Renderer.h"
#include "SceneObject.h"

Engine::~Engine() = default;

void Engine::init() {
	// 1. Init Window
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
	glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

	window = std::make_shared<Window>(1000, 800);
	renderer = std::make_unique<Renderer>();

	// Cursore visibile all'avvio per poter usare i menu
	glfwSetInputMode(window->getGLFWWindow(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);

	// 2. Init GUI
	ImGuiManager::init(*window);

	// 3. Init OpenGL
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		throw std::runtime_error("Failed to initialize GLAD");
	}
	glEnable(GL_DEPTH_TEST);

	// 4. Init Camera
	camera = std::make_shared<Camera>(glm::vec3(0.0f, 0.0f, 3.0f), glm::vec3(0.0f, 1.0f, 0.0f), -90.0f, 0.0f);

	// Default: FreeLook
	float centerX = window->getWidth() / 2.0f;
	float centerY = window->getHeight() / 2.0f;
	cameraController = std::make_unique<FreeLookCameraController>(*camera, centerX, centerY);
	currentMode = MODE_FREELOOK; // Imposta lo stato iniziale

	window->setScrollCallback([this](double x, double y) {
		// Questo codice verrà eseguito dentro Window::scroll_callback_dispatch

		// Controllo ImGui
		if (ImGui::GetIO().WantCaptureMouse) return;

		if (this->cameraController) {
			this->cameraController->handleScroll((float)y);
		}
		});

	// 5. Shader
	ShaderManager::load("basic", "base_vertex.glsl", "base_fragment.glsl");
	ShaderManager::load("phong", "phong_vertex.glsl", "phong_fragment.glsl");
	ShaderManager::load("gourand", "gourand_vertex.glsl", "gourand_fragment.glsl");
	ShaderManager::load("skybox", "skybox_vertex.glsl", "skybox_fragment.glsl");
	ShaderManager::load("reflection", "reflection_vertex.glsl", "reflection_fragment.glsl");
	debugLineMesh = ShapeGenerator::createLine();
	// 6. Setup Luci (NUOVO SISTEMA)
	// Creiamo la Luce 1
	Light light1;
	light1.type = DIRECTIONAL;
	light1.position = glm::vec3(-2.0f, 2.0f, 2.0f);
	light1.diffuse = glm::vec3(1.0f, 1.0f, 1.0f);
	light1.ambient = light1.diffuse * 0.1f;
	light1.specular = glm::vec3(1.0f, 1.0f, 1.0f);
	light1.constant = 1.0f;
	light1.linear = 0.09f;
	light1.quadratic = 0.032f;
	light1.active = true;
	lightManager.addLight(light1);

	std::vector<std::string> faces = {
		"skybox_right.png",
		"skybox_left.png",
		"skybox_top.png",
		"skybox_bottom.png",
		"skybox_front.png",
		"skybox_back.png"
	};

	skybox = std::make_unique<SkyBox>(faces);


	// Caricamento della texture
	TextureManager::load("Rame", "copper.jpg");
	TextureManager::load("Pietra", "stone.jpg");
	TextureManager::load("Bianco", "white_grunge.jpg");
	TextureManager::load("Bianco-Rosso", "white_red_grunge.jpg");
	TextureManager::load("Legno", "wood.jpg");
	TextureManager::load("Rosa con gradiente", "dreamy_gradient.jpg");

	sceneManager.loadLevel(objects);
	
	SceneObject plane;
	plane.name = "Piano";
	plane.mesh = ShapeGenerator::createPlane(100.0f, 100.0f, 10.0f);
	plane.position = glm::vec3(0.0f, -1.0f, 0.0f);
	plane.scale = glm::vec3(1.0f, 1.0f, 1.0f);
	plane.textureName = "Bianco";
	plane.texture = TextureManager::get(plane.textureName);
	plane.shadingType = SHADING_PHONG; // Imposta il tipo di shading
	plane.material.shininess = 32.0f; // Imposta la lucentezza del materiale
	plane.animType = ANIM_WAVE;
	plane.animSpeed = 1.0f;
    MaterialUtils::setMaterialDefault(plane.material);
	objects.push_back(plane);

	SceneObject houseObj;
	houseObj.name = "Casa";
	houseObj.isModel = true;
	houseObj.useMaterialOverride = false;

	houseObj.model = std::make_shared<Model>("mesh/house.obj");

	houseObj.position = glm::vec3(40.0f, -1.0f, 40.0f);
	houseObj.scale = glm::vec3(1.0f);
	houseObj.rotationAxis = glm::vec3(0.0f, 1.0f, 0.0f);
	houseObj.rotationAngle = 0.0f;
	houseObj.shadingType = SHADING_PHONG;
	// Aggiunta alla lista degli oggetti da renderizzare
	objects.push_back(houseObj);

	auto shader = ShaderManager::get("phong");
	shader->bind();
	Timer::init();
}

void Engine::run() {
	init();
	if (!window) return;

	while (window->windowIsOpen()) {
		Timer::update();
		processInput();

		// Input Mouse (Passalo al controller SOLO se la GUI non lo cattura)
		if (!ImGuiManager::wantCaptureMouse()) {
			double xpos, ypos;
			glfwGetCursorPos(window->getGLFWWindow(), &xpos, &ypos);
			cameraController->handleMouse(*window, (float)xpos, (float)ypos);
		}

		update(Timer::getDeltaTime());
		render();

		window->pollEvents();
	}
}

void Engine::processInput() {
	// Se siamo sopra un menu, non muovere la camera coi tasti
	if (ImGuiManager::wantCaptureMouse()) return;

	cameraController->handleInput(*window, Timer::getDeltaTime(), objects); //Le collisioni funzionano solo con la free look, orbit si suppone che prende da molto lontano la scena

	if (glfwGetKey(window->getGLFWWindow(), GLFW_KEY_ESCAPE) == GLFW_PRESS)
		glfwSetWindowShouldClose(window->getGLFWWindow(), true);

	if (currentMode == MODE_NAVIGATION && glfwGetKey(window->getGLFWWindow(), GLFW_KEY_LEFT_ALT) == GLFW_PRESS) {
		glfwSetInputMode(window->getGLFWWindow(), GLFW_CURSOR, GLFW_CURSOR_NORMAL);
	}
}

void Engine::update(float delta) {
	static bool mousePressed = false;
	if (glfwGetMouseButton(window->getGLFWWindow(), GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
		if (!mousePressed && !ImGuiManager::wantCaptureMouse()) {
			double x, y;
			glfwGetCursorPos(window->getGLFWWindow(), &x, &y);
			handleObjectSelection((float)x, (float)y); // <--- CHIAMA IL PICKING
			mousePressed = true;
		}
	}
	else {
		mousePressed = false;
	}

	static float timeAccumulator = 0.0f;
	timeAccumulator += delta;

	for (auto& obj : objects) {

		// Salva la posizione iniziale al primo update per le animazioni che usano "sin/cos"
		if (!obj.startPosSet) {
			obj.startPosition = obj.position;
			obj.startPosSet = true;
		}

		switch (obj.animType) {
			// --- ROTAZIONI ---
		case ANIM_ROTATE_Y:
			obj.rotationAngle += 50.0f * obj.animSpeed * delta;
			obj.rotationAxis = glm::vec3(0.0f, 1.0f, 0.0f);
			break;
		case ANIM_ROTATE_X:
			obj.rotationAngle += 50.0f * obj.animSpeed * delta;
			obj.rotationAxis = glm::vec3(1.0f, 0.0f, 0.0f);
			break;
		case ANIM_ROTATE_Z:
			obj.rotationAngle += 50.0f * obj.animSpeed * delta;
			obj.rotationAxis = glm::vec3(0.0f, 0.0f, 1.0f);
			break;

			// --- TRASLAZIONI (Posizione) ---
		case ANIM_PINGPONG_X:
			// Va avanti e indietro sull'asse X rispetto alla posizione iniziale
			obj.position.x = obj.startPosition.x + sin(timeAccumulator * obj.animSpeed) * 3.0f;
			break;
		case ANIM_JUMP:
			// Salto su Y
			obj.position.y = obj.startPosition.y + abs(sin(timeAccumulator * obj.animSpeed));
			break;
		}
		// Gli altri sono implementati negli shader
	}
}

void Engine::render() {
	glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	float aspectRatio = (float)window->getWidth() / (float)window->getHeight();
	glm::mat4 projection = camera->getProjection(aspectRatio);
	glm::mat4 view = camera->getViewMatrix();
	glm::vec3 viewPos = camera->getPosition();

	// 1. RENDER SOLIDO (Oggetti con Texture/Luci)
	for (auto& obj : objects) {
		std::shared_ptr<Shader> shader;

		if (obj.shadingType == SHADING_PHONG) {
			shader = ShaderManager::get("phong");
		}
		else if (obj.shadingType == SHADING_GOURAND) {
			shader = ShaderManager::get("gourand");
		}
		else if (obj.shadingType == SHADING_REFLECTION) { 
			shader = ShaderManager::get("reflection");
		}

		if(shader) {
			shader->bind();
			float time = (float)glfwGetTime();
			// Global Uniforms
			shader->setUniform1i("u_UseBlinn", useBlinnPhong ? 1 : 0);
			shader->setUniformMat4f("projection", projection);
			shader->setUniformMat4f("view", view);
			shader->setUniform3f("viewPos", viewPos);
			shader->setUniform1f("u_Time", time);
			shader->setUniform1i("u_AnimationType", (int)obj.animType);
			// Lights
			lightManager.uploadToShader(shader);

			// Model Matrix
			glm::mat4 model = glm::mat4(1.0f);
			model = glm::scale(model, obj.scale);

			if (obj.rotationAngle != 0.0f && glm::length(obj.rotationAxis) > 0.0f) {
				model = glm::rotate(model, glm::radians(obj.rotationAngle), obj.rotationAxis);
			}

			model = glm::translate(model, obj.position);
			shader->setUniformMat4f("model", model);

			// Textures & Materials
			glActiveTexture(GL_TEXTURE0);
			if (obj.texture) obj.texture->bind(0);
			shader->setUniform1i("u_Texture", 0);

			glActiveTexture(GL_TEXTURE1);
			glBindTexture(GL_TEXTURE_CUBE_MAP, skybox->getTextureID());
			shader->setUniform1i("skybox", 1);

			shader->setUniform1f("reflectivity", obj.reflectivity);

			// Draw
			if (obj.isModel && obj.model) {
				ObjectMaterial* matOverride = obj.useMaterialOverride ? &obj.material : nullptr;
				obj.model->draw(*renderer, *shader, model, obj.texture, matOverride);
			}
			else {
				shader->setUniform3f("material.ambient", obj.material.ambient);
				shader->setUniform3f("material.diffuse", obj.material.diffuse);
				shader->setUniform3f("material.specular", obj.material.specular);
				shader->setUniform1f("material.shininess", obj.material.shininess);
				obj.mesh->draw(*renderer, *shader);
			}
		}
	}

	// 2. RENDER WIREFRAME (Linee)
	for (auto& obj : objects) {
		if (obj.showWireframe) {
			glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
			glDisable(GL_CULL_FACE);

			auto lineShader = ShaderManager::get("basic");
			lineShader->bind();

			lineShader->setUniformMat4f("projection", projection);
			lineShader->setUniformMat4f("view", view);

			glm::mat4 modelMatrix = glm::mat4(1.0f);
			modelMatrix = glm::translate(modelMatrix, obj.position);

			// --- ROTAZIONE ---
			if (obj.rotationAngle != 0.0f && glm::length(obj.rotationAxis) > 0.0f) {
				modelMatrix = glm::rotate(modelMatrix, glm::radians(obj.rotationAngle), obj.rotationAxis);
			}

			modelMatrix = glm::scale(modelMatrix, obj.scale);
			lineShader->setUniformMat4f("model", modelMatrix);
			lineShader->setUniform4f("u_Color", glm::vec4(1, 1, 1, 1)); // Bianco

			if (obj.isModel && obj.model) {
				// Passiamo lineShader per disegnare solo la geometria
				obj.model->draw(*renderer, *lineShader, modelMatrix);
			}
			else if (obj.mesh) {
				obj.mesh->draw(*renderer, *lineShader);
			}

			glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		}
	}

	// 3. RENDER ANCORE (Assi XYZ)
	auto debugShader = ShaderManager::get("basic");
	if (debugShader) {
		debugShader->bind();
		debugShader->setUniformMat4f("projection", projection);
		debugShader->setUniformMat4f("view", view);
		glDisable(GL_DEPTH_TEST);

		for (auto& obj : objects) {
			if (obj.showAnchor) {
				// Matrice base (Posizione + Rotazione dell'oggetto)
				glm::mat4 modelBase = glm::translate(glm::mat4(1.0f), obj.position);

				// --- ROTAZIONE ---
				if (obj.rotationAngle != 0.0f && glm::length(obj.rotationAxis) > 0.0f) {
					modelBase = glm::rotate(modelBase, glm::radians(obj.rotationAngle), obj.rotationAxis);
				}

				// Nota: Non scaliamo le ancore con l'oggetto, altrimenti diventano minuscole o enormi

				// Asse X (Rosso)
				debugShader->setUniformMat4f("model", modelBase);
				debugShader->setUniform4f("u_Color", glm::vec4(1, 0, 0, 1));
				debugLineMesh->draw(*renderer, *debugShader);

				// Asse Y (Verde)
				glm::mat4 modelY = glm::rotate(modelBase, glm::radians(90.0f), glm::vec3(0, 0, 1));
				debugShader->setUniformMat4f("model", modelY);
				debugShader->setUniform4f("u_Color", glm::vec4(0, 1, 0, 1));
				debugLineMesh->draw(*renderer, *debugShader);

				// Asse Z (Blu)
				glm::mat4 modelZ = glm::rotate(modelBase, glm::radians(-90.0f), glm::vec3(0, 1, 0));
				debugShader->setUniformMat4f("model", modelZ);
				debugShader->setUniform4f("u_Color", glm::vec4(0, 0, 1, 1));
				debugLineMesh->draw(*renderer, *debugShader);
			}
		}
		glEnable(GL_DEPTH_TEST);
	}

	if (skybox) skybox->draw(view, projection);

	// --- GUI ---
	ImGuiManager::beginFrame();
	ImGuiManager::drawSceneHierarchy(objects, selectedObject);
	ImGuiManager::drawIlluminationPanel(useBlinnPhong);

	bool isOrbit = (currentMode == MODE_ORBIT);
	ImGuiManager::drawCameraMenu(this, isOrbit);

	ImGuiManager::addShapeFromSelection(objects, selectedObject);
	ImGuiManager::drawStats(Timer::getDeltaTime());
	ImGuiManager::renderLightControls(lightManager);
	ImGuiManager::renderObjectProperties(selectedObject);
	ImGuiManager::endFrame();

	window->updateWindow();
}

// Restituisce true se il raggio colpisce la sfera
bool checkRaySphereIntersection(glm::vec3 rayOrigin, glm::vec3 rayDir, glm::vec3 sphereCenter, float sphereRadius) {
	glm::vec3 oc = rayOrigin - sphereCenter;
	float b = glm::dot(oc, rayDir);
	float c = glm::dot(oc, oc) - sphereRadius * sphereRadius;
	float h = b * b - c;

	if (h < 0.0f) return false; // Nessuna intersezione
	return true;
}

// Funzione principale di selezione
void Engine::handleObjectSelection(float mouseX, float mouseY) {
	// 1. Calcolo Aspect Ratio
	float aspectRatio = (float)window->getWidth() / (float)window->getHeight();
	glm::mat4 projection = camera->getProjection(aspectRatio);

	// 2. Recupero dimensioni logiche(Screen Coordinates)
	// Questo serve per mappare correttamente il mouse (mouseX/Y) che è in screen coords
	int winWidth, winHeight;
	glfwGetWindowSize(window->getGLFWWindow(), &winWidth, &winHeight);

	// 3. Otteniamo il raggio
	glm::vec3 rayOrigin = camera->getPosition();
	glm::vec3 rayDir = camera->getRayFromMouse(mouseX, mouseY, winWidth, winHeight, projection);

	SceneObject* hitObj = nullptr;
	float minDistance = std::numeric_limits<float>::max();

	// Controlliamo tutti gli oggetti
	for (auto& obj : objects) {
		float radius = (obj.scale.x + obj.scale.y + obj.scale.z) / 3.0f * 1.2f;

		glm::vec3 oc = obj.position - rayOrigin;
		float t = glm::dot(oc, rayDir);
		if (t > 0) { // Importante: controlla che l'oggetto sia DAVANTI alla camera
			glm::vec3 p = rayOrigin + rayDir * t;
			float distanceToCenter = glm::length(obj.position - p);

			if (distanceToCenter < radius) {
				float distFromCamera = glm::distance(rayOrigin, obj.position);
				if (distFromCamera < minDistance) {
					minDistance = distFromCamera;
					hitObj = &obj;
				}
			}
		}
	}

	selectedObject = hitObj;
}

void Engine::setCameraMode(CameraMode mode) {
	if (currentMode == mode) return;

	float w = (float)window->getWidth();
	float h = (float)window->getHeight();
	GLFWwindow* nativeWin = window->getGLFWWindow();

	// Resetta input mode al default prima di cambiare
	glfwSetInputMode(nativeWin, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

	if (mode == MODE_ORBIT) {
		cameraController = std::make_unique<OrbitCameraController>(*camera, glm::vec3(0), 10.0f, w / 2, h / 2);
	}
	else if (mode == MODE_FREELOOK) {
		cameraController = std::make_unique<FreeLookCameraController>(*camera, w / 2, h / 2);
	}
	else if (mode == MODE_NAVIGATION) {
		cameraController = std::make_unique<NavigationCameraController>(*camera, w / 2, h / 2);
		// Nascondiamo il cursore e lo blocchiamo al centro
		glfwSetInputMode(nativeWin, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	}

	currentMode = mode;
}