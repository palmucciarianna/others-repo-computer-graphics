#pragma once
#include <memory>
#include <vector>
#include <glm/glm.hpp>
#include "Mesh.h"

class ShapeGenerator {
public:
    // Genera una sfera (Radius, numero di settori orizzontali e verticali)
    static std::shared_ptr<Mesh> createSphere(float radius, int sectorCount, int stackCount);

    // Genera un cilindro (Raggio base, Raggio cima, Altezza). 
    // Se topRadius = 0, diventa un CONO.
    static std::shared_ptr<Mesh> createCylinder(float baseRadius, float topRadius, float height, int sectorCount, int stackCount);

    // Genera un toro (Ciambella)
    static std::shared_ptr<Mesh> createTorus(float mainRadius, float tubeRadius, int mainSegments, int tubeSegments);

    // Genera un cubo (utile per rimpiazzare la creazione manuale nell'Engine)
    static std::shared_ptr<Mesh> createCube();

    // Genera un Piano orizzontale (pavimento)
    // width/depth: dimensioni
    // textureRepeat: quante volte ripetere la texture (tiling)
    static std::shared_ptr<Mesh> createPlane(float width, float depth, float textureRepeat = 1.0f);

    // Genera una Piramide a base quadrata
    static std::shared_ptr<Mesh> createPyramid();

	// Genera una linea 3D (da 0,0,0 a 1,0,0)
    static std::shared_ptr<Mesh> createLine();
};