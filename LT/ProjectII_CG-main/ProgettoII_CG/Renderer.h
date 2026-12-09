#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

// Forward declarations
class VertexArray;
class IndexBuffer;
class Shader;

/**
 * @class Renderer
 * @brief Classe stateless (o quasi) che incapsula i comandi di rendering OpenGL.
 * Permette di disegnare mesh senza dover chiamare manualmente le funzioni GL grezze.
 */
class Renderer {
public:
	// Configura le opzioni globali di OpenGL (Depth Test, Culling, Blending)
	void init() const;

	// Imposta il colore di sfondo (glClearColor)
	void setClearColor(const glm::vec4& color) const;

	// Pulisce il buffer colore e profondità per il nuovo frame
	void clear() const;

	// Attiva/Disattiva la modalità Wireframe (linee vs riempimento)
	void setWireframeMode(bool enabled) const;

	// Attiva/Disattiva il Depth Test (fondamentale per scene 3D corrette)
	void setDepthTest(bool enabled) const;

	/**
	 * @brief Comando di disegno principale.
	 * 1. Binda lo Shader
	 * 2. Binda il VAO (geometria)
	 * 3. Binda l'IBO (indici)
	 * 4. Esegue glDrawElements
	 * @param mode Primitive (es. GL_TRIANGLES, GL_LINES)
	 */
	void draw(const VertexArray& va, const IndexBuffer& ib, const Shader& shader, const GLenum mode) const;
};