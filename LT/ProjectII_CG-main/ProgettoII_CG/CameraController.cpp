#include "CameraController.h"

CameraController::CameraController(Camera& cam) {
	attachCamera(cam);
}

// Dependency Injection: Il controller non possiede la camera, ne tiene solo un riferimento
void CameraController::attachCamera(Camera& camera) {
	this->camera = &camera;
}