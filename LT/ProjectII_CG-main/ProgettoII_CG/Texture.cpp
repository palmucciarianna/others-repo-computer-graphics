#include "Texture.h"
// Libreria single-header per caricare immagini (molto standard in graphics dev)
#include "stb_image.h"
#include <iostream>

Texture::Texture(const std::string& path)
    : m_RendererID(0), m_FilePath(path), m_LocalBuffer(nullptr), m_Width(0), m_Height(0), m_BPP(0)
{
    // 1. FLIP VERTICALE
    // OpenGL ha l'origine (0,0) delle texture in BASSO a sinistra.
    // La maggior parte dei formati immagine (png, jpg) ha l'origine in ALTO a sinistra.
    // Se non facciamo questo, le texture appariranno capovolte.
    stbi_set_flip_vertically_on_load(1);

    // 2. Caricamento immagine in RAM (CPU)
    // Richiediamo 4 canali (RGBA) anche se l'immagine è JPG (RGB), per uniformità.
    m_LocalBuffer = stbi_load(path.c_str(), &m_Width, &m_Height, &m_BPP, 4);

    if (!m_LocalBuffer) {
        std::cerr << "ERRORE::TEXTURE::CARICAMENTO_FALLITO: " << path << std::endl;
        return;
    }

    // 3. Creazione oggetto OpenGL
    glGenTextures(1, &m_RendererID);
    glBindTexture(GL_TEXTURE_2D, m_RendererID);

    // 4. Configurazione Parametri (Wrapping & Filtering)

    // WRAPPING: Cosa succede se le coordinate UV escono da 0.0-1.0?
    // GL_REPEAT: Ripete l'immagine (effetto piastrellato).
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // Asse X (S)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT); // Asse Y (T)

    // FILTERING: Come campionare i pixel se la texture è più grande/piccola dello schermo?
    // GL_LINEAR: Interpolazione bilineare (più sfocato ma liscio).
    // GL_NEAREST: Pixel art (spigoloso).
    // MIN_FILTER usa i MIPMAPS per evitare artefatti su oggetti lontani.
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // 5. Upload dati alla VRAM (GPU)
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, m_Width, m_Height, 0, GL_RGBA, GL_UNSIGNED_BYTE, m_LocalBuffer);

    // Genera automaticamente le versioni ridotte dell'immagine (Mipmaps)
    glGenerateMipmap(GL_TEXTURE_2D);

    // 6. Pulizia RAM
    // Una volta caricata in GPU, non ci serve più la copia in RAM.
    if (m_LocalBuffer)
        stbi_image_free(m_LocalBuffer);
}

Texture::~Texture() {
    glDeleteTextures(1, &m_RendererID);
}

void Texture::bind(unsigned int slot) const {
    // Seleziona lo "slot" attivo. OpenGL supporta da GL_TEXTURE0 a GL_TEXTURE31 (di solito).
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_RendererID);
}

void Texture::unbind() const {
    glBindTexture(GL_TEXTURE_2D, 0);
}