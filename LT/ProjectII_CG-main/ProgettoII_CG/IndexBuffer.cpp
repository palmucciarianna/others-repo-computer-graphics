#include "IndexBuffer.h"

IndexBuffer::IndexBuffer(const void* data, unsigned int count, GLenum usage)
	: count(count) {
	// 1. Genera un ID buffer
	glGenBuffers(1, &rendererID);
	// 2. Seleziona il buffer
	bind();
	// 3. Carica i dati in VRAM
	// Nota: size è count * sizeof(unsigned int) perché gli indici standard sono uint32
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, count * sizeof(unsigned int), data, usage);
}

IndexBuffer::~IndexBuffer() {
	glDeleteBuffers(1, &rendererID);
}

void IndexBuffer::bind() const {
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, rendererID);
}

void IndexBuffer::unbind() const {
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

unsigned int IndexBuffer::getCount() const {
	return count;
}