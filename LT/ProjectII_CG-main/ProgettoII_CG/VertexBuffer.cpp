#include "VertexBuffer.h"
#include "IndexBuffer.h"

VertexBuffer::VertexBuffer(const void* data, unsigned int size, GLenum usage) {
	glGenBuffers(1, &rendererID);
	bind();
	// Carica i dati. Qui usiamo 'size' direttamente perché è già in bytes.
	glBufferData(GL_ARRAY_BUFFER, size, data, usage);
}

VertexBuffer::~VertexBuffer() {
	glDeleteBuffers(1, &rendererID);
}

void VertexBuffer::bind() const {
	glBindBuffer(GL_ARRAY_BUFFER, rendererID);
}

void VertexBuffer::unbind() const {
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

unsigned int VertexBuffer::getId() const {
	return rendererID;
}