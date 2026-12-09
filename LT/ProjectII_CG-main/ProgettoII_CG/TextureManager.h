#pragma once
#include <map>
#include <string>
#include <vector>
#include <memory>

class Texture;

/**
 * @class TextureManager
 * @brief Cache statica per le texture.
 * Permette di caricare una texture una volta sola e condividerla tra più oggetti (Flyweight Pattern).
 */
class TextureManager {
public:
    // Carica (o recupera dalla cache) una texture
    static std::shared_ptr<Texture> load(const std::string& name, const std::string& path);

    // Recupera solo se esiste
    static std::shared_ptr<Texture> get(const std::string& name);

    // Restituisce la lista dei nomi (per popolare le ComboBox di ImGui)
    static std::vector<std::string> getTextureNames();

private:
    static std::map<std::string, std::shared_ptr<Texture>> textures;
};