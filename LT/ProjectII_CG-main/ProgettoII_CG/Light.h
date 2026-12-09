#pragma once
#include <glm/glm.hpp>
#include <string>

// Enum per distinguere il comportamento della luce nello shader
enum LightType {
    DIRECTIONAL = 0, // Luce infinita (Sole), i raggi sono paralleli. Conta solo la 'direction'.
    POINT = 1,       // Lampadina. Emette in tutte le direzioni da 'position'. Attenuazione con la distanza.
    SPOT = 2         // Torcia/Faro. Cono di luce. Usa 'position', 'direction' e 'cutoff'.
};

/**
 * @struct Light
 * @brief Contenitore dati per una singola fonte di luce.
 * Mappa 1:1 la struct 'Light' definita nel Fragment Shader.
 */
struct Light {
    std::string name; // Identificativo per la GUI (non usato dallo shader)
    LightType type;   // Tipo di luce (switch nello shader)

    glm::vec3 position;  // Posizione nel mondo (usata da Point e Spot)
    glm::vec3 direction; // Direzione del raggio (usata da Directional e Spot)

    // --- Modello di Phong ---
    glm::vec3 ambient;   // Colore di base (ombre non nere assolute)
    glm::vec3 diffuse;   // Colore principale dell'oggetto illuminato
    glm::vec3 specular;  // Colore del riflesso lucido (di solito bianco)

    // --- Attenuazione (Legge dell'inverso del quadrato) ---
    // Formula: 1.0 / (constant + linear * dist + quadratic * dist^2)
    float constant = 1.0f;  // Di solito 1.0
    float linear = 0.09f;   // Coefficiente lineare (riduce intensità linearmente)
    float quadratic = 0.032f; // Coefficiente quadratico (riduce intensità esponenzialmente)

    // --- Parametri Spotlight ---
    // Definiscono il cono di luce
    float cutOff = glm::cos(glm::radians(12.5f));      // Angolo interno (luce piena)
    float outerCutOff = glm::cos(glm::radians(15.0f)); // Angolo esterno (sfumatura fino a zero)

    bool active = true; // Toggle On/Off
};