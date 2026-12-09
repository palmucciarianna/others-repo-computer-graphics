#pragma once
#include <vector>
#include <string>
#include <memory>
#include <map>

// Libreria Assimp per l'importazione di modelli 3D
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include "Mesh.h"
#include "Texture.h"
#include "SceneObject.h" // Per ObjectMaterial e ShadingType
#include "Shader.h"
#include "Renderer.h"

/**
 * @struct ModelMesh
 * @brief Rappresenta una sotto-parte di un modello complesso.
 * Un modello (es. un'auto) è composto da più mesh (ruote, carrozzeria, vetri),
 * ognuna con la propria geometria e materiale.
 */
struct ModelMesh {
    std::shared_ptr<Mesh> mesh;       // La geometria (vertici, indici)
    std::shared_ptr<Texture> texture; // La texture diffusa (nullptr se solo materiale)
    ObjectMaterial material;          // Proprietà del materiale (colore, shininess)
    std::string name;                 // Nome del nodo (utile per debug o ricerca)
    bool visible = true;              // Toggle per nascondere parti specifiche
};

/**
 * @class Model
 * @brief Gestisce il caricamento e il rendering di modelli 3D complessi tramite Assimp.
 * Implementa un sistema di caching per le texture per ottimizzare la memoria.
 */
class Model {
public:
    // Lista di tutte le mesh che compongono questo modello
    std::vector<ModelMesh> meshes;

    // Directory di origine del file (usata per caricare le texture relative path)
    std::string directory;

    // Cache: Mappa percorso_file -> puntatore_texture.
    // Evita di ricaricare la stessa immagine se usata da più parti del modello.
    std::map<std::string, std::shared_ptr<Texture>> loadedTextures;

    // Costruttore: avvia il caricamento dal percorso specificato
    Model(const std::string& path);

    /**
     * @brief Renderizza il modello completo.
     * Itera su tutte le ModelMesh e chiama il renderer per ciascuna.
     * @param overrideTexture (Opzionale) Forza una texture su tutto il modello (es. wireframe).
     * @param overrideMaterial (Opzionale) Forza un materiale su tutto il modello.
     */
    void draw(const Renderer& renderer, Shader& shader, const glm::mat4& modelMatrix,
        std::shared_ptr<Texture> overrideTexture = nullptr,
        ObjectMaterial* overrideMaterial = nullptr);

private:
    // Funzione principale di importazione Assimp
    void loadModel(const std::string& path);

    // Funzione ricorsiva per attraversare l'albero dei nodi di Assimp
    void processNode(aiNode* node, const aiScene* scene);

    // Converte i dati raw di Assimp (aiMesh) nelle classi del motore (Mesh, ModelMesh)
    ModelMesh processMesh(aiMesh* mesh, const aiScene* scene);

    // Estrae le proprietà del materiale (Ka, Kd, Ks, Shininess) da Assimp
    ObjectMaterial loadMaterial(aiMaterial* mat);

    // Carica una texture dal disco o la recupera dalla cache 'loadedTextures'
    std::shared_ptr<Texture> loadTexture(aiMaterial* mat, aiTextureType type);
};