#pragma once
#include <string>
#include <glad/glad.h>

/**
 * @class Texture
 * @brief Wrapper per una Texture 2D OpenGL.
 * Gestisce il caricamento da file (JPG, PNG), la generazione di Mipmaps e il Binding.
 */
class Texture {
private:
    unsigned int m_RendererID; // ID dell'oggetto OpenGL
    std::string m_FilePath;    // Percorso per debug/cache
    unsigned char* m_LocalBuffer; // Buffer temporaneo RAM CPU
    int m_Width, m_Height, m_BPP; // Dimensioni e Bits Per Pixel

public:
    /**
     * @brief Carica l'immagine dal disco e la invia alla VRAM.
     * @param path Percorso relativo o assoluto (es. "res/textures/wall.jpg")
     */
    Texture(const std::string& path);
    ~Texture();

    /**
     * @brief Attiva la texture per l'uso nello shader.
     * @param slot L'unità texture (Texture Unit) da usare.
     * Default = 0 (Texture Diffusa primaria).
     * Slot 1 spesso usato per Specular Map, Slot 2 per Normal Map, ecc.
     */
    void bind(unsigned int slot = 0) const;
    void unbind() const;

    inline unsigned int getID() const { return m_RendererID; }
    inline int getWidth() const { return m_Width; }
    inline int getHeight() const { return m_Height; }
};