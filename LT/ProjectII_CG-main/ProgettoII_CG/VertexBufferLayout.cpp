#include "VertexBufferLayout.h"

// Implementazione della specializzazione per float
template<>
void VertexBufferLayout::push<float>(unsigned int count) {
	elements.push_back({ GL_FLOAT, count, GL_FALSE });
	// Aggiorna lo stride sommando la grandezza del nuovo elemento
	stride += count * VertexBufferElement::getSizeOfType(GL_FLOAT);
}

const std::vector<VertexBufferElement>& VertexBufferLayout::getElements() const {
	return elements;
}

unsigned int VertexBufferLayout::getStride() const {
	return stride;
}