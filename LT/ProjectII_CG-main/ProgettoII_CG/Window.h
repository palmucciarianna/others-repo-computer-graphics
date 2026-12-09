#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <functional>

/**
 * @class Window
 * @brief Wrapper orientato agli oggetti per la gestione della finestra GLFW e del contesto OpenGL.
 * * Questa classe nasconde la complessità dell'inizializzazione di GLFW e GLAD,
 * e gestisce il ciclo di vita della finestra (apertura, aggiornamento, chiusura).
 */
class Window {
public:
	// Costruttore principale: Inizializza GLFW, crea la finestra e carica i puntatori OpenGL con GLAD
	Window(int width, int height);

	// Distruttore: Termina GLFW e pulisce le risorse
	~Window();

	// Costruttore di default (raramente usato se non per inizializzazioni differite)
	Window();

	// Restituisce false se l'utente ha cliccato la "X" o premuto ESC (se mappato)
	bool windowIsOpen();

	// Esegue lo "Swap Buffers": scambia il buffer di retro (dove abbiamo disegnato)
	// con quello frontale (quello che vede l'utente). Essenziale per evitare flickering.
	void updateWindow();

	// Chiede al sistema operativo se ci sono eventi pendenti (tastiera, mouse, resize)
	void pollEvents();

	// Ridimensiona forzatamente la finestra
	void setSize(int width, int height);

	// Getters
	GLFWwindow* getGLFWWindow() const { return window; } // Accesso al puntatore raw per ImGui o funzioni native
	int getWidth() const { return width; }
	int getHeight() const { return height; }

	// --- NUOVO SISTEMA CALLBACK ---

	// Definiamo un alias per una funzione che accetta due double (xoffset, yoffset) e non ritorna nulla.
	// std::function ci permette di passare lambda, metodi di classe o funzioni libere.
	using ScrollCallbackFn = std::function<void(double, double)>;

	/**
	 * @brief Registra la funzione da chiamare quando avviene uno scroll.
	 * Questo permette alla classe Engine di iniettare la sua logica dentro la classe Window
	 * senza che Window debba conoscere Engine (disaccoppiamento).
	 */
	void setScrollCallback(const ScrollCallbackFn& callback) {
		m_ScrollCallback = callback;
	}

private:
	GLFWwindow* window;
	int width, height;

	// Qui memorizziamo la funzione che l'Engine ci ha passato
	ScrollCallbackFn m_ScrollCallback;

	// --- CALLBACK STATICI ---

	// Gestisce il ridimensionamento della finestra (aggiorna glViewport)
	static void framebuffer_size_callback(GLFWwindow* window, int width, int height);

	// Riceve l'evento da GLFW e lo smista alla funzione m_ScrollCallback dell'istanza corretta
	static void scroll_callback_dispatch(GLFWwindow* window, double xoffset, double yoffset);
};