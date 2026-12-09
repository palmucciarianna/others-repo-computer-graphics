#include "Renderer.h"
#include "VertexArray.h"
#include "IndexBuffer.h"
#include "Shader.h"
#include <iostream>

void Renderer::init() const {
	// Abilita il Z-Buffer: i pixel più vicini coprono quelli lontani
	glEnable(GL_DEPTH_TEST);

	// Backface Culling: non disegnare i triangoli che guardano indietro (ottimizzazione)
	glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
}

void Renderer::setWireframeMode(bool enabled) const {
	if (enabled) {
		glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
		glDisable(GL_CULL_FACE); // In wireframe vogliamo vedere "attraverso", quindi niente culling
	}
	else {
		glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
		glEnable(GL_CULL_FACE);
	}
}

// Cuore del rendering
void Renderer::draw(const VertexArray& va, const IndexBuffer& ib, const Shader& shader, const GLenum mode) const {
	// Assicura che tutto lo stato necessario sia attivo
	shader.bind();
	va.bind();
	ib.bind();

	// Disegna usando gli indici (più efficiente di glDrawArrays)
	// ib.getCount() è il numero di indici, NON di triangoli (es. 6 per un quad)
	glDrawElements(mode, ib.getCount(), GL_UNSIGNED_INT, nullptr);
}