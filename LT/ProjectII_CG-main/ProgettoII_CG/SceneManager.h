#pragma once
#include <vector>
#include <string>
#include <memory>
#include <map>
#include <glm/glm.hpp>

#include "SceneObject.h"
#include "Model.h"

/**
 * @class SceneManager
 * @brief Gestore centrale per il caricamento dei livelli e delle risorse (Asset Management).
 * Implementa il pattern "Resource Manager" per i Modelli 3D.
 */
class SceneManager {
private:
    // Cache dei modelli caricati (Resource Cache).
    // Key: percorso file (es. "assets/bench.obj")
    // Value: puntatore condiviso al modello caricato in memoria.
    // Se crei 100 panchine, il modello viene caricato in RAM una sola volta.
    std::map<std::string, std::shared_ptr<Model>> modelCache;

    // Cerca il modello nella cache. Se non esiste, lo carica da disco e lo salva in cache.
    std::shared_ptr<Model> getModel(const std::string& path);

public:
    SceneManager() = default;

    /**
     * @brief Factory method per creare e aggiungere un oggetto alla scena.
     * @param objects Riferimento al vettore della scena dove inserire l'oggetto.
     * @param name Nome identificativo (es. "Albero1").
     * @param path Percorso del file modello 3D.
     * @param position Coordinate mondo.
     * @param scale Fattore di scala.
     * @param rotationAxis Asse di rotazione.
     * @param rotationAngle Angolo di rotazione (in gradi o radianti, da verificare nell'implementazione).
     */
    void addModel(std::vector<SceneObject>& objects,
        const std::string& name,
        const std::string& path,
        glm::vec3 position,
        glm::vec3 scale = glm::vec3(1.0f),
        glm::vec3 rotationAxis = glm::vec3(0, 1, 0),
        float rotationAngle = 0.0f);

    // Configura la scena iniziale (carica una lista predefinita di oggetti)
    void loadLevel(std::vector<SceneObject>& objects);
};