#pragma once
#include <vector>
#include <string>
#include <memory>
#include <glm/glm.hpp>

class Shader;

/**
 * @class SkyBox
 * @brief Gestisce il rendering dello sfondo "infinito".
 * Usa una tecnica speciale chiamata "Cube Mapping" (SamplerCube nello shader).
 * Viene disegnato per ultimo con il Depth Test impostato su GL_LEQUAL per ottimizzazione.
 */
class SkyBox {
public:
    /**
     * @brief Costruttore.
     * @param facePaths Vettore di 6 stringhe. L'ordine è tassativo per OpenGL:
     * Right, Left, Top, Bottom, Front, Back.
     */
    SkyBox(const std::vector<std::string>& facePaths);
    ~SkyBox();

    // Disegna il cubo. Richiede view e projection matrix per "seguire" la rotazione della camera
    // ma NON la traslazione (lo skybox è sempre centrato sull'utente).
    void draw(const glm::mat4& view, const glm::mat4& projection);

    unsigned int getTextureID() const { return cubemapTexture; }

private:
    unsigned int skyboxVAO;
    unsigned int skyboxVBO;
    unsigned int cubemapTexture; // ID OpenGL della CubeMap
    std::shared_ptr<Shader> shader;

    // Crea il cubo geometrico
    void initMesh();

    // Carica le 6 immagini in un unico oggetto texture GL_TEXTURE_CUBE_MAP
    unsigned int loadCubemap(const std::vector<std::string>& faces);
};