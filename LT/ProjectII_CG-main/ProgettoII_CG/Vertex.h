#pragma once
#include <glm/glm.hpp>

/**
 * @struct Vertex
 * @brief Rappresenta un singolo punto nello spazio 3D.
 * Questa struct deve essere "impacchettata" (packed) correttamente per essere inviata al VBO.
 * L'ordine dei campi è cruciale: corrisponde all'offset nel VertexBufferLayout.
 */
struct Vertex {
	glm::vec3 position;  // Offset 0: Posizione (x, y, z)
	glm::vec3 normal;    // Offset 12 (3 float * 4 byte): Normale per l'illuminazione
	// glm::vec3 color;  // (Opzionale) Colore per vertice, spesso sostituito dalle texture
	glm::vec2 texCoords; // Offset 24: Coordinate UV (u, v) per mappare la texture
};