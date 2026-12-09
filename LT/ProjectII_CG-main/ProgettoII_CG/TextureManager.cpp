#include "TextureManager.h"
#include <iostream>
#include "Texture.h"

std::map<std::string, std::shared_ptr<Texture>> TextureManager::textures;

std::shared_ptr<Texture> TextureManager::load(const std::string& name, const std::string& path) {
    // Check Cache
    if (textures.find(name) != textures.end()) {
        return textures[name];
    }

    // Caricamento effettivo
    // Attenzione: se il path è sbagliato, il costruttore di Texture stamperà l'errore
    // ma qui ritorneremo comunque un puntatore (magari a una texture vuota/nera).
    auto tex = std::make_shared<Texture>(path);
    textures[name] = tex;
    return tex;
}

std::shared_ptr<Texture> TextureManager::get(const std::string& name) {
    if (textures.find(name) != textures.end()) {
        return textures[name];
    }
    return nullptr;
}

std::vector<std::string> TextureManager::getTextureNames() {
    std::vector<std::string> names;
    for (const auto& pair : textures) {
        names.push_back(pair.first);
    }
    return names;
}