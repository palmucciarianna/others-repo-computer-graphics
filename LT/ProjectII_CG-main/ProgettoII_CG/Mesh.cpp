#include "Mesh.h"
#include "Renderer.h"
#include "Shader.h"
#include "VertexArray.h"
#include "VertexBuffer.h"
#include "VertexBufferLayout.h"
#include "IndexBuffer.h"
#include <string>

// Costruttore semplice (senza texture list)
Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, GLenum drawMode)
	: vertices(vertices), indices(indices), drawMode(drawMode)
{
	setupMesh();
}

// Costruttore complesso (con texture list)
Mesh::Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, const std::vector<TextureInfo>& textures)
	: vertices(vertices), indices(indices), textures(textures), drawMode(GL_TRIANGLES)
{
	setupMesh();
}

/**
 * @brief Crea i buffer OpenGL e definisce il Layout dei dati.
 * Fondamentale: deve corrispondere alla struct Vertex definita in C++.
 */
void Mesh::setupMesh() {
	// 1. Crea Vertex Buffer (Dati grezzi)
	vbo = std::make_shared<VertexBuffer>(vertices.data(), vertices.size() * sizeof(Vertex));

	// 2. Definisci Layout (Come leggere i dati)
	// struct Vertex { vec3 pos; vec3 norm; vec2 tex; }
	VertexBufferLayout layout;
	layout.push<float>(3); // Position (byte 0-12)
	layout.push<float>(3); // Normal   (byte 12-24)
	layout.push<float>(2); // TexCoords (byte 24-32)

	// 3. Crea Vertex Array Object (VAO) e attacca il buffer
	vao = std::make_shared<VertexArray>();
	vao->addBuffer(*vbo, layout);

	// 4. Crea Index Buffer (Indici facce)
	ibo = std::make_shared<IndexBuffer>(indices.data(), indices.size());

	this->indexCount = indices.size();
}

void Mesh::draw(const Renderer& renderer, const Shader& shader) const {
	// --- Gestione Texture Multi-Slot (Per modelli complessi) ---
	// Assimp può avere più texture diffuse/specular. Le bindiamo in ordine.
	unsigned int diffuseNr = 1;
	unsigned int specularNr = 1;

	for (unsigned int i = 0; i < textures.size(); i++)
	{
		glActiveTexture(GL_TEXTURE0 + i); // Attiva slot i

		std::string number;
		std::string name = textures[i].type;

		if (name == "texture_diffuse") number = std::to_string(diffuseNr++);
		else if (name == "texture_specular") number = std::to_string(specularNr++);

		// Qui si dovrebbe settare l'uniform dello shader per dire "texture_diffuse1 sta nello slot i".
		// Per semplicità nel tuo engine corrente, gestiamo il fallback:
		if (i == 0) {
			// const_cast è brutto ma necessario se 'shader' è const e setUniform non lo è.
			// Idealmente setUniform dovrebbe essere const o shader non const.
			const_cast<Shader&>(shader).setUniform1i("u_Texture", 0);
		}

		// Bind effettivo
		if (textures[i].texture) {
			textures[i].texture->bind();
		}
	}

	// Chiamata di disegno finale
	renderer.draw(*vao, *ibo, shader, drawMode);

	// Pulizia stato (opzionale)
	glActiveTexture(GL_TEXTURE0);
}