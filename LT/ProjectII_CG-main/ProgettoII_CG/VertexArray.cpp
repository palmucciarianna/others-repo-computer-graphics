#include "VertexArray.h"
#include "VertexBuffer.h"
#include "VertexBufferLayout.h"

VertexArray::VertexArray() {
	glGenVertexArrays(1, &rendererID);
}

VertexArray::~VertexArray() {
	glDeleteVertexArrays(1, &rendererID);
}

void VertexArray::bind() const {
	glBindVertexArray(rendererID);
}

void VertexArray::unbind() const {
	glBindVertexArray(0);
}

void VertexArray::addBuffer(const VertexBuffer& vb, const VertexBufferLayout& layout) {
	bind();    // 1. Binda il VAO (chi riceve le configurazioni)
	vb.bind(); // 2. Binda il VBO (chi fornisce i dati)

	const auto& elements = layout.getElements();
	unsigned int offset = 0;

	// Itera su tutti gli attributi (es. 0=Pos, 1=TexCoord, 2=Normal)
	for (unsigned int i = 0; i < elements.size(); i++) {
		const auto& element = elements[i];

		// Abilita l'attributo indice 'i' nello shader
		glEnableVertexAttribArray(i);

		// Configura il puntatore:
		// - i: indice attributo
		// - count: componenti (es. 3)
		// - type: tipo (es. GL_FLOAT)
		// - normalized: normalizzazione
		// - stride: grandezza vertice intero (calcolata dal layout)
		// - offset: dove inizia questo attributo dentro il vertice
		glVertexAttribPointer(i,
			element.count,
			element.type,
			element.normalized,
			layout.getStride(),
			(const void*)(uintptr_t)offset); // Cast sicuro per l'offset (aritmetica dei puntatori)

		// Avanza l'offset per il prossimo attributo
		offset += element.count * VertexBufferElement::getSizeOfType(element.type);
	}
}