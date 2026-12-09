#pragma once
#include <glad/glad.h>

/**
 * @class IndexBuffer
 * @brief Wrapper per OpenGL Element Array Buffer (EBO/IBO).
 * * Memorizza solo indici (interi non negativi) che puntano ai vertici nel VertexBuffer.
 * Permette di riutilizzare i vertici condivisi (es. in un cubo, ogni vertice è condiviso da 3 facce).
 */
class IndexBuffer {
private:
	unsigned int rendererID; // ID interno di OpenGL
	unsigned int count;      // Numero totale di indici (NON bytes)
public:
	IndexBuffer() = default;

	/**
	 * @brief Crea e riempie il buffer degli indici.
	 * @param data Puntatore ai dati (array di unsigned int).
	 * @param count Numero totale di indici (es. 6 per un quad).
	 * @param usage Hint per il driver (es. GL_STATIC_DRAW se i dati non cambiano).
	 */
	IndexBuffer(const void* data, unsigned int count, GLenum usage = GL_STATIC_DRAW);
	~IndexBuffer();

	/** @brief Binda il buffer come GL_ELEMENT_ARRAY_BUFFER corrente. */
	void bind() const;

	/** @brief Sbinda il buffer (binda 0). */
	void unbind() const;

	/** @brief Restituisce il numero di indici (necessario per glDrawElements). */
	unsigned int getCount() const;
};