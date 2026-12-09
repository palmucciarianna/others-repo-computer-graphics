#include "Window.h"
#include <iostream>
#include <stdexcept>

// Costruttore parametrico
Window::Window(int width, int height) {
	this->width = width;
	this->height = height;

	// glfwInit chiamato una sola volta nel main

	// Creazione finestra OpenGL Core Profile
	window = glfwCreateWindow(this->width, this->height, "Progetto CG", NULL, NULL);
	if (!window) {
		glfwTerminate();
		throw std::runtime_error("Failed to create GLFW window");
	}
	glfwMakeContextCurrent(window);

	// Disabilita V-Sync (0) per massimi FPS, (1) per evitare tearing
	glfwSwapInterval(0);

	/**
	 * @brief BRIDGE C++ -> C
	 * GLFW è una libreria C e usa puntatori a funzione semplici per i callback.
	 * Non può chiamare direttamente metodi di una classe C++.
	 * Salviamo il puntatore 'this' dentro la finestra GLFW per recuperarlo nei callback statici.
	 */
	glfwSetWindowUserPointer(window, this);

	// Registra i callback statici (che useranno il pointer sopra)
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetScrollCallback(window, scroll_callback_dispatch);

	// Inizializza GLAD (Caricamento puntatori OpenGL)
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		throw std::runtime_error("Failed to initialize GLAD");
	}

	glViewport(0, 0, width, height);
}

// Costruttore di default (delega al parametrico)
Window::Window() : Window(800, 600) {
}

// Distruttore: Pulisce la finestra GLFW
Window::~Window() {
	if (window) {
		glfwDestroyWindow(window);
	}
}

bool Window::windowIsOpen() {
	return !glfwWindowShouldClose(window);
}

void Window::updateWindow() {
	// Gestione input immediato per chiusura
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
	// Scambia i buffer (Double Buffering) per mostrare il frame appena disegnato
	glfwSwapBuffers(window);
}

void Window::pollEvents() {
	glfwPollEvents();
}

void Window::setSize(int width, int height) {
	glfwSetWindowSize(this->window, width, height);
}

// --- CALLBACK STATICI ---

/**
 * @brief Gestisce il ridimensionamento della finestra.
 * Aggiorna glViewport e le variabili interne della classe.
 */
void Window::framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);

	// Recupera l'istanza corretta di Window tramite il UserPointer
	Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));

	if (win) {
		win->width = width;
		win->height = height;
	}
}

/**
 * @brief Dispatcher per lo scroll del mouse.
 * Smista l'evento alla std::function registrata dall'Engine (se presente).
 */
void Window::scroll_callback_dispatch(GLFWwindow* window, double xoffset, double yoffset) {
	Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));

	// Se l'istanza esiste e abbiamo una callback registrata dall'esterno (es. CameraController), chiamiamola
	if (win && win->m_ScrollCallback) {
		win->m_ScrollCallback(xoffset, yoffset);
	}
}