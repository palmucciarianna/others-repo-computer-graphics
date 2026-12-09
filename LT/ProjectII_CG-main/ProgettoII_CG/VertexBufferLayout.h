#pragma once
#include <vector>
#include <glad/glad.h>
#include <stdexcept>

/**
 * @struct VertexBufferElement
 * @brief Descrittore di un singolo attributo (es. Posizione o Colore).
 */
struct VertexBufferElement {
	unsigned int type;       // Tipo OpenGL (es. GL_FLOAT)
	unsigned int count;      // Numero di componenti (es. 3 per vec3)
	unsigned char normalized;// Se deve essere normalizzato (es. da 0-255 a 0.0-1.0)

	/** @brief Calcola la dimensione in byte del tipo specificato. */
	static unsigned int getSizeOfType(unsigned int type) {
		switch (type) {
		case GL_FLOAT: return 4;
		case GL_UNSIGNED_INT: return 4;
		case GL_UNSIGNED_BYTE: return 1;
		}
		return 0;
	}
};

/**
 * @class VertexBufferLayout
 * @brief Gestisce il layout della memoria per un VertexBuffer.
 * * Calcola automaticamente lo "Stride" (passo) tra un vertice e il successivo
 * basandosi sugli elementi aggiunti con push<T>().
 */
class VertexBufferLayout {
private:
	std::vector<VertexBufferElement> elements;
	unsigned int stride; // Dimensione totale di un singolo vertice in bytes
public:
	VertexBufferLayout() : stride(0) {}
	~VertexBufferLayout() = default;

	/**
	 * @brief Aggiunge un attributo al layout.
	 * Usa la specializzazione dei template per dedurre il tipo GL.
	 * @param count Numero di elementi (es. 3 per x,y,z).
	 */
	template<typename T>
	void push(unsigned int count) {
		// Default case: genera errore di compilazione o runtime se il tipo non è supportato
		static_assert(false, "Type not supported in VertexBufferLayout!");
	}

	// Specializzazioni (dichiarate qui o implementate nel cpp se la classe non è header-only)
	template<>
	void push<float>(unsigned int count);

	/* Se servissero altri tipi in futuro:
	template<> void push<unsigned int>(unsigned int count);
	template<> void push<unsigned char>(unsigned int count);
	*/

	const std::vector<VertexBufferElement>& getElements() const;
	unsigned int getStride() const;
};