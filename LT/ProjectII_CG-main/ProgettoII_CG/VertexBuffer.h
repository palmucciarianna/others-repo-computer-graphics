#pragma once
#include <glad/glad.h>

/**
 * @class VertexBuffer
 * @brief Wrapper per OpenGL Array Buffer (VBO).
 * * Contiene i dati grezzi dei vertici (byte array).
 * Non sa "cosa" contenga (float, int, struct), sa solo quanto è grande.
 * La struttura dei dati viene definita successivamente dal VertexArray e VertexBufferLayout.
 */
class VertexBuffer {
private:
	unsigned int rendererID;
public:
	VertexBuffer() = default;

	/**
	 * @brief Crea il buffer dei vertici.
	 * @param data Puntatore ai dati grezzi.
	 * @param size Dimensione totale in BYTES (non numero di vertici!).
	 * @param usage Hint per il driver (GL_STATIC_DRAW o GL_DYNAMIC_DRAW).
	 */
	VertexBuffer(const void* data, unsigned int size, GLenum usage = GL_STATIC_DRAW);
	~VertexBuffer();

	void bind() const;
	void unbind() const;

	unsigned int getId() const;
};