#include "SceneManager.h"
#include <iostream>

std::shared_ptr<Model> SceneManager::getModel(const std::string& path) {
    // Se è già caricato, ritornalo
    if (modelCache.find(path) != modelCache.end()) {
        return modelCache[path];
    }

    // Altrimenti caricalo
    std::cout << "[SceneManager] Loading model: " << path << std::endl;
    try {
        auto model = std::make_shared<Model>(path);
        modelCache[path] = model;
        return model;
    }
    catch (...) {
        std::cerr << "[SceneManager] Error loading: " << path << std::endl;
        return nullptr;
    }
}

void SceneManager::addModel(std::vector<SceneObject>& objects,
    const std::string& name,
    const std::string& path,
    glm::vec3 position,
    glm::vec3 scale,
    glm::vec3 rotationAxis,
    float rotationAngle)
{
    auto model = getModel(path);
    if (!model) return;

    SceneObject obj;
    obj.name = name;
    obj.isModel = true;
    obj.model = model;
    obj.position = position;
    obj.scale = scale;
    obj.rotationAxis = rotationAxis;
    obj.rotationAngle = rotationAngle;

    // Default settings
    obj.shadingType = SHADING_PHONG;
    MaterialUtils::setMaterialDefault(obj.material);

    objects.push_back(obj);
}

void SceneManager::loadLevel(std::vector<SceneObject>& objects) {
    std::string path = "mesh/";

    // Helper
    auto addPart = [&](std::string name, std::string file, glm::vec3 pos, float scale = 1.0f) {
        addModel(objects, name, path + file, pos, glm::vec3(scale));
        };

   addPart("Albero", "christmas-tree.obj", glm::vec3(0.0f, -1.0f, 0.0f));
   addPart("Lampione", "streetlight.obj", glm::vec3(5.0f, -1.2f, 3.0f));
   addPart("Pupazzo di neve", "snowman.obj", glm::vec3(-4.0f, 0.0f, -4.0f));
   addPart("Lampione1", "streetlight.obj", glm::vec3(5.0f, -1.2f, 8.0f));
   addPart("Lampione2", "streetlight.obj", glm::vec3(5.0f, -1.2f, 13.0f));
}