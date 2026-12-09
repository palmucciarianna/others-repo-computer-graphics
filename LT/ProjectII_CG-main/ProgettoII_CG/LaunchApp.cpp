#include "LaunchApp.h"

#include <stdexcept>

#include "Engine.h"

int main() {
	if (!glfwInit()) {
		throw std::runtime_error("Failed to initialize GLFW");
	}
	std::shared_ptr<Engine> engine = std::make_unique<Engine>();
	engine->run();
	glfwTerminate();
	return 0;
}