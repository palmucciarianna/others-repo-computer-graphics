#include "ShapeGenerator.h"
#include <cmath>
#include <vector>

const float PI = 3.14159265359f;

std::shared_ptr<Mesh> ShapeGenerator::createSphere(float radius, int sectorCount, int stackCount) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    float x, y, z, xy;
    float nx, ny, nz, lengthInv = 1.0f / radius;
    float s, t;

    float sectorStep = 2 * PI / sectorCount;
    float stackStep = PI / stackCount;
    float sectorAngle, stackAngle;

    for (int i = 0; i <= stackCount; ++i) {
        stackAngle = PI / 2 - i * stackStep;        // da pi/2 a -pi/2
        xy = radius * cosf(stackAngle);             // r * cos(u)
        y = radius * sinf(stackAngle);              // r * sin(u) (Up axis Y)

        for (int j = 0; j <= sectorCount; ++j) {
            sectorAngle = j * sectorStep;           // da 0 a 2pi

            // Posizione
            x = xy * cosf(sectorAngle);
            z = xy * sinf(sectorAngle);

            // Normale (sfera centrata in 0,0,0 -> normale = pos normalizzata)
            nx = x * lengthInv;
            ny = y * lengthInv;
            nz = z * lengthInv;

            // TexCoords
            s = (float)j / sectorCount;
            t = (float)i / stackCount;

            vertices.push_back({ glm::vec3(x, y, z), glm::vec3(nx, ny, nz), glm::vec2(s, t) });
        }
    }

    // Generazione Indici
    int k1, k2;
    for (int i = 0; i < stackCount; ++i) {
        k1 = i * (sectorCount + 1);
        k2 = k1 + sectorCount + 1;

        for (int j = 0; j < sectorCount; ++j, ++k1, ++k2) {
            if (i != 0) {
                indices.push_back(k1);
                indices.push_back(k2);
                indices.push_back(k1 + 1);
            }
            if (i != (stackCount - 1)) {
                indices.push_back(k1 + 1);
                indices.push_back(k2);
                indices.push_back(k2 + 1);
            }
        }
    }

    return std::make_shared<Mesh>(vertices, indices);
}

// Genera Cilindro (o Cono se topRadius è 0)
std::shared_ptr<Mesh> ShapeGenerator::createCylinder(float baseRadius, float topRadius, float height, int sectorCount, int stackCount) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    float sectorStep = 2 * PI / sectorCount;

    // 1) MANTELLO
    for (int i = 0; i <= stackCount; ++i)
    {
        float stackPct = (float)i / stackCount;
        float radius = baseRadius + (topRadius - baseRadius) * stackPct;
        float y = -height / 2.0f + height * stackPct;

        for (int j = 0; j <= sectorCount; ++j)
        {
            float angle = j * sectorStep;

            float x = radius * cosf(angle);
            float z = radius * sinf(angle);

            glm::vec3 normal = glm::normalize(glm::vec3(x, 0, z));

            float u = (float)j / sectorCount;
            float v = stackPct;

            vertices.push_back({ {x,y,z}, normal, {u,v} });
        }
    }

    // 2) INDICI MANTELLO
    for (int i = 0; i < stackCount; i++)
    {
        int k1 = i * (sectorCount + 1);
        int k2 = k1 + sectorCount + 1;

        for (int j = 0; j < sectorCount; j++, k1++, k2++)
        {
            indices.push_back(k1);
            indices.push_back(k1 + 1);
            indices.push_back(k2);

            indices.push_back(k2);
            indices.push_back(k1 + 1);
            indices.push_back(k2 + 1);
        }
    }

    // 3) BASE INFERIORE
    int baseCenterIndex = vertices.size();
    vertices.push_back({ {0, -height / 2, 0}, {0,-1,0}, {0.5f,0.5f} });

    for (int j = 0; j <= sectorCount; j++)
    {
        float angle = j * sectorStep;
        float x = baseRadius * cosf(angle);
        float z = baseRadius * sinf(angle);

        vertices.push_back({ {x, -height / 2, z}, {0,-1,0},
                             {(cosf(angle) + 1) * 0.5f, (sinf(angle) + 1) * 0.5f} });
    }

    for (int j = 0; j < sectorCount; j++)
    {
        indices.push_back(baseCenterIndex);
        indices.push_back(baseCenterIndex + j + 1);
        indices.push_back(baseCenterIndex + j + 2);
    }

    // 4) BASE SUPERIORE
    int topCenterIndex = vertices.size();
    vertices.push_back({ {0, height / 2, 0}, {0,1,0}, {0.5f,0.5f} });

    for (int j = 0; j <= sectorCount; j++)
    {
        float angle = j * sectorStep;
        float x = topRadius * cosf(angle);
        float z = topRadius * sinf(angle);

        vertices.push_back({ {x, height / 2, z}, {0,1,0},
                             {(cosf(angle) + 1) * 0.5f, (sinf(angle) + 1) * 0.5f} });
    }

    for (int j = 0; j < sectorCount; j++)
    {
        indices.push_back(topCenterIndex);
        indices.push_back(topCenterIndex + j + 2);
        indices.push_back(topCenterIndex + j + 1);
    }
    return std::make_shared<Mesh>(vertices, indices);
}

std::shared_ptr<Mesh> ShapeGenerator::createTorus(float mainRadius, float tubeRadius, int mainSegments, int tubeSegments) {
    std::vector<Vertex> vertices;
    std::vector<unsigned int> indices;

    for (int i = 0; i <= mainSegments; i++) {
        float theta = (float)i / mainSegments * 2 * PI;
        float cosTheta = cos(theta);
        float sinTheta = sin(theta);

        for (int j = 0; j <= tubeSegments; j++) {
            float phi = (float)j / tubeSegments * 2 * PI;
            float cosPhi = cos(phi);
            float sinPhi = sin(phi);

            // Distanza dal centro del tubo
            float r = mainRadius + tubeRadius * cosPhi;

            float x = r * cosTheta;
            float z = r * sinTheta; // Usiamo Z per il piano orizzontale
            float y = tubeRadius * sinPhi; // Y è up

            // Posizione
            glm::vec3 pos(x, y, z);

            // Normale: dal centro del tubo verso il vertice
            glm::vec3 centerToTube(mainRadius * cosTheta, 0, mainRadius * sinTheta);
            glm::vec3 normal = glm::normalize(pos - centerToTube);

            // UV
            glm::vec2 uv((float)i / mainSegments, (float)j / tubeSegments);

            vertices.push_back({ pos, normal, uv });
        }
    }

    // Indici
    for (int i = 0; i < mainSegments; i++) {
        for (int j = 0; j < tubeSegments; j++) {
            int current = i * (tubeSegments + 1) + j;
            int next = current + tubeSegments + 1;

            indices.push_back(current);
            indices.push_back(next);
            indices.push_back(current + 1);

            indices.push_back(next);
            indices.push_back(next + 1);
            indices.push_back(current + 1);
        }
    }

    return std::make_shared<Mesh>(vertices, indices);
}

std::shared_ptr<Mesh> ShapeGenerator::createCube() {
    std::vector<Vertex> vertices = {

        // Back face
        {{-0.5f,-0.5f,-0.5f},{0,0,-1},{0,0}},
        {{ 0.5f, 0.5f,-0.5f},{0,0,-1},{1,1}},
        {{ 0.5f,-0.5f,-0.5f},{0,0,-1},{1,0}},
        {{ 0.5f, 0.5f,-0.5f},{0,0,-1},{1,1}},
        {{-0.5f,-0.5f,-0.5f},{0,0,-1},{0,0}},
        {{-0.5f, 0.5f,-0.5f},{0,0,-1},{0,1}},

        // Front face
        {{-0.5f,-0.5f, 0.5f},{0,0,1},{0,0}},
        {{ 0.5f,-0.5f, 0.5f},{0,0,1},{1,0}},
        {{ 0.5f, 0.5f, 0.5f},{0,0,1},{1,1}},
        {{ 0.5f, 0.5f, 0.5f},{0,0,1},{1,1}},
        {{-0.5f, 0.5f, 0.5f},{0,0,1},{0,1}},
        {{-0.5f,-0.5f, 0.5f},{0,0,1},{0,0}},

        // Left face
        {{-0.5f, 0.5f, 0.5f},{-1,0,0},{1,0}},
        {{-0.5f, 0.5f,-0.5f},{-1,0,0},{1,1}},
        {{-0.5f,-0.5f,-0.5f},{-1,0,0},{0,1}},
        {{-0.5f,-0.5f,-0.5f},{-1,0,0},{0,1}},
        {{-0.5f,-0.5f, 0.5f},{-1,0,0},{0,0}},
        {{-0.5f, 0.5f, 0.5f},{-1,0,0},{1,0}},

        // Right face
        {{ 0.5f, 0.5f, 0.5f},{1,0,0},{1,0}},
        {{ 0.5f,-0.5f,-0.5f},{1,0,0},{0,1}},
        {{ 0.5f, 0.5f,-0.5f},{1,0,0},{1,1}},
        {{ 0.5f,-0.5f,-0.5f},{1,0,0},{0,1}},
        {{ 0.5f, 0.5f, 0.5f},{1,0,0},{1,0}},
        {{ 0.5f,-0.5f, 0.5f},{1,0,0},{0,0}},

        // Bottom face
        {{-0.5f,-0.5f,-0.5f},{0,-1,0},{0,1}},
        {{ 0.5f,-0.5f,-0.5f},{0,-1,0},{1,1}},
        {{ 0.5f,-0.5f, 0.5f},{0,-1,0},{1,0}},
        {{ 0.5f,-0.5f, 0.5f},{0,-1,0},{1,0}},
        {{-0.5f,-0.5f, 0.5f},{0,-1,0},{0,0}},
        {{-0.5f,-0.5f,-0.5f},{0,-1,0},{0,1}},

        // Top face
        {{-0.5f, 0.5f,-0.5f},{0,1,0},{0,1}},
        {{ 0.5f, 0.5f, 0.5f},{0,1,0},{1,0}},
        {{ 0.5f, 0.5f,-0.5f},{0,1,0},{1,1}},
        {{ 0.5f, 0.5f, 0.5f},{0,1,0},{1,0}},
        {{-0.5f, 0.5f,-0.5f},{0,1,0},{0,1}},
        {{-0.5f, 0.5f, 0.5f},{0,1,0},{0,0}}
    };

    std::vector<unsigned int> indices(vertices.size());
    for (int i = 0; i < vertices.size(); ++i) indices[i] = i;

    return std::make_shared<Mesh>(vertices, indices);
}


std::shared_ptr<Mesh> ShapeGenerator::createPlane(float width, float depth, float textureRepeat) {
    float w = width / 2.0f;
    float d = depth / 2.0f;

    std::vector<Vertex> vertices = {
        // Posizione            // Normale       // UV (ripetute)
        {{-w, 0.0f,  d}, {0.0f, 1.0f, 0.0f}, {0.0f,          textureRepeat}}, // Top-Left
        {{ w, 0.0f,  d}, {0.0f, 1.0f, 0.0f}, {textureRepeat, textureRepeat}}, // Top-Right
        {{ w, 0.0f, -d}, {0.0f, 1.0f, 0.0f}, {textureRepeat, 0.0f}},          // Bottom-Right
        {{-w, 0.0f, -d}, {0.0f, 1.0f, 0.0f}, {0.0f,          0.0f}}           // Bottom-Left
    };

    std::vector<unsigned int> indices = {
        0, 1, 2,
        2, 3, 0
    };

    return std::make_shared<Mesh>(vertices, indices);
}

std::shared_ptr<Mesh> ShapeGenerator::createPyramid() {
    std::vector<Vertex> vertices = {
        // BASE (Y = -0.5, Normale Giù 0,-1,0)
        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 0.0f}},
        {{ 0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},

        {{ 0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}, {1.0f, 1.0f}},
        {{-0.5f, -0.5f,  0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 1.0f}},
        {{-0.5f, -0.5f, -0.5f}, {0.0f, -1.0f, 0.0f}, {0.0f, 0.0f}},

        // LATI (Punta a 0, 0.5, 0)
        // Le normali laterali sono inclinate. Per una piramide 1x1, sono approx (0, 0.5, 1) normalizzato.
        // Normale Fronte (Z+) -> (0, 0.4472, 0.8944)
        {{-0.5f, -0.5f, 0.5f},  {0.0f, 0.4472f, 0.8944f}, {0.0f, 0.0f}}, // Base L
        {{ 0.5f, -0.5f, 0.5f},  {0.0f, 0.4472f, 0.8944f}, {1.0f, 0.0f}}, // Base R
        {{ 0.0f,  0.5f, 0.0f},  {0.0f, 0.4472f, 0.8944f}, {0.5f, 1.0f}}, // Punta

        // Normale Destra (X+) -> (0.8944, 0.4472, 0)
        {{ 0.5f, -0.5f, 0.5f},  {0.8944f, 0.4472f, 0.0f}, {0.0f, 0.0f}},
        {{ 0.5f, -0.5f,-0.5f},  {0.8944f, 0.4472f, 0.0f}, {1.0f, 0.0f}},
        {{ 0.0f,  0.5f, 0.0f},  {0.8944f, 0.4472f, 0.0f}, {0.5f, 1.0f}},

        // Normale Retro (Z-) -> (0, 0.4472, -0.8944)
        {{ 0.5f, -0.5f,-0.5f},  {0.0f, 0.4472f, -0.8944f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f,-0.5f},  {0.0f, 0.4472f, -0.8944f}, {1.0f, 0.0f}},
        {{ 0.0f,  0.5f, 0.0f},  {0.0f, 0.4472f, -0.8944f}, {0.5f, 1.0f}},

        // Normale Sinistra (X-) -> (-0.8944, 0.4472, 0)
        {{-0.5f, -0.5f,-0.5f},  {-0.8944f, 0.4472f, 0.0f}, {0.0f, 0.0f}},
        {{-0.5f, -0.5f, 0.5f},  {-0.8944f, 0.4472f, 0.0f}, {1.0f, 0.0f}},
        {{ 0.0f,  0.5f, 0.0f},  {-0.8944f, 0.4472f, 0.0f}, {0.5f, 1.0f}},
    };

    std::vector<unsigned int> indices;
    for (unsigned int i = 0; i < vertices.size(); i++) indices.push_back(i);

    return std::make_shared<Mesh>(vertices, indices);
}

std::shared_ptr<Mesh> ShapeGenerator::createLine() {
    std::vector<Vertex> vertices = {
        {{0.0f, 0.0f, 0.0f}, {0,0,0}, {0,0}}, // Start
        {{1.0f, 0.0f, 0.0f}, {0,0,0}, {0,0}}  // End (Lungo asse X)
    };
    std::vector<unsigned int> indices = { 0, 1 };

    // Passiamo GL_LINES
    return std::make_shared<Mesh>(vertices, indices, GL_LINES);
}