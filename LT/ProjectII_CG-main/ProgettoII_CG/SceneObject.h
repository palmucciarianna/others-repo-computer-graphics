#pragma once
#include <string>
#include <glm/glm.hpp>
#include <memory>
#include "Mesh.h"
#include "Texture.h"
#include "ShadingType.h"

// Forward declaration
class Model;

// Tipi di animazione procedurale supportati
enum AnimationType {
    ANIM_NONE,
    ANIM_ROTATE_Y,   // Rotazione continua su Y
    ANIM_ROTATE_X,
    ANIM_ROTATE_Z,
    ANIM_PINGPONG_X, // Avanti e indietro su X
    ANIM_JUMP,       // Saltello su Y
    ANIM_WAVE,
    ANIM_FLAG
};

// Proprietà del materiale (Modello di Phong)
struct ObjectMaterial {
    glm::vec3 ambient;  // Colore in ombra
    glm::vec3 diffuse;  // Colore alla luce
    glm::vec3 specular; // Colore del riflesso
    float shininess;    // Quanto è piccolo/concentrato il riflesso
};

/**
 * @struct SceneObject
 * @brief Rappresenta un'entità nel mondo 3D.
 * Può essere una primitiva semplice (Mesh) o un modello complesso (Model).
 */
struct SceneObject {
    std::string name; // Nome univoco per la GUI

    // Componenti grafici (Smart Pointers per gestione automatica memoria)
    std::shared_ptr<Mesh> mesh;       // Geometria semplice
    std::shared_ptr<Model> model;     // Modello complesso (Assimp)

    std::string textureName;          // Chiave per il TextureManager
    std::shared_ptr<Texture> texture; // Risorsa texture attuale

    // Trasformazioni (TRS)
    glm::vec3 position = glm::vec3(0.0f);
    glm::vec3 scale = glm::vec3(0.0f);
    glm::vec3 rotationAxis = glm::vec3(1.0f, 0.0f, 0.0f);
    float rotationAngle = 0.0f;

    // Materiali & Rendering
    ObjectMaterial material;
    bool useMaterialOverride = false; // Se true, ignora il materiale interno del modello e usa 'material'
    ShadingType shadingType = SHADING_PHONG; // Tecnica di shading per questo oggetto

    // Animazione
    AnimationType animType = ANIM_NONE;
    float animSpeed = 1.0f;
    glm::vec3 startPosition = glm::vec3(0.0f); // Serve per calcolare oscillazioni relative
    bool startPosSet = false;

    // Flags di stato
    bool showWireframe = false;
    bool showAnchor = false; // Mostra assi cartesiani locali
    bool isModel = false;    // True se usa 'model', False se usa 'mesh'
    float reflectivity = 0.0f; // Per Environment Mapping
};

// Preset di materiali comuni
namespace MaterialUtils {
    inline void setMaterialGold(ObjectMaterial& mat) {
        mat.ambient = glm::vec3(0.24725f, 0.1995f, 0.0745f);
        mat.diffuse = glm::vec3(0.75164f, 0.60648f, 0.22648f);
        mat.specular = glm::vec3(0.628281f, 0.555802f, 0.366065f);
        mat.shininess = 51.2f;
    }

    inline void setMaterialEmerald(ObjectMaterial& mat) {
        mat.ambient = glm::vec3(0.0215f, 0.1745f, 0.0215f);
        mat.diffuse = glm::vec3(0.07568f, 0.61424f, 0.07568f);
        mat.specular = glm::vec3(0.633f, 0.727811f, 0.633f);
        mat.shininess = 76.8f;
    }

    inline void setMaterialObsidian(ObjectMaterial& mat) {
        mat.ambient = glm::vec3(0.05375f, 0.05f, 0.06625f);
        mat.diffuse = glm::vec3(0.18275f, 0.17f, 0.22525f);
        mat.specular = glm::vec3(0.332741f, 0.328634f, 0.346435f);
        mat.shininess = 38.4f;
    }

    // Default generico
    inline void setMaterialDefault(ObjectMaterial& mat) {
        mat.ambient = glm::vec3(0.5f);
        mat.diffuse = glm::vec3(0.8f);
        mat.specular = glm::vec3(0.5f);
        mat.shininess = 32.0f;
    }
}