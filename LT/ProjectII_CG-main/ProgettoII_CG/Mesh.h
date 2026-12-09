#pragma once
#include <memory>
#include <vector>
#include <string>
#include <glad/glad.h>
#include "Vertex.h"
#include "Texture.h"

// Forward Declarations per ridurre dipendenze nell'header
class VertexArray;
class VertexBuffer;
class IndexBuffer;
class Shader;
class Renderer;

/**
 * @struct TextureInfo
 * @brief Associa una risorsa texture al suo utilizzo semantico (es. Diffuse vs Specular).
 * Usato principalmente dai modelli importati con Assimp.
 */
struct TextureInfo {
	std::shared_ptr<Texture> texture; // La risorsa caricata
	std::string type;                 // "texture_diffuse" o "texture_specular"
	std::string path;                 // Path file (per debug/cache)
};

/**
 * @class Mesh
 * @brief Rappresenta una geometria disegnabile.
 * Gestisce il ciclo di vita dei buffer OpenGL (VAO, VBO, IBO) e il disegno.
 */
class Mesh {
private:
	// Smart Pointers ai wrapper OpenGL (RAII: si distruggono da soli)
	std::shared_ptr<VertexBuffer> vbo;
	std::shared_ptr<VertexArray> vao;
	std::shared_ptr<IndexBuffer> ibo;

	unsigned int indexCount; // Numero di indici da disegnare
	GLenum drawMode;         // Es. GL_TRIANGLES, GL_LINES

public:
	// Dati geometrici CPU-side (utili se vogliamo modificarli a runtime o per collisioni)
	std::vector<Vertex>       vertices;
	std::vector<unsigned int> indices;
	std::vector<TextureInfo>  textures;

	// --- Costruttori ---

	/** * @brief Costruttore per primitive generate proceduralmente (es. Cubo, Sfera).
	 * Non richiede texture complesse (spesso ne usa solo una applicata esternamente).
	 */
	Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, GLenum drawMode = GL_TRIANGLES);

	/**
	 * @brief Costruttore per modelli caricati da file (Assimp).
	 * Include la lista delle texture materiali associate alla mesh.
	 */
	Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, const std::vector<TextureInfo>& textures);

	~Mesh() = default;

	/**
	 * @brief Configura shader e texture, poi chiama il renderer.
	 */
	void draw(const Renderer& renderer, const Shader& shader) const;

	inline unsigned int getIndexCount() const { return indexCount; }

private:
	// Inizializza VAO/VBO/IBO. Chiamato dai costruttori.
	void setupMesh();
};