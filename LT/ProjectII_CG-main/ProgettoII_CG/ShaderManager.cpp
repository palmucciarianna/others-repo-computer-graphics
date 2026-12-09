#include "ShaderManager.h"
#include "Shader.h"
#include <iostream>

// Inizializzazione della variabile statica
std::map<std::string, std::shared_ptr<Shader>> ShaderManager::shaders;

std::shared_ptr<Shader> ShaderManager::load(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath)
{
    // Cerca se esiste già nella cache
    if (shaders.find(name) != shaders.end()) {
        std::cout << "ShaderManager: Shader '" << name << "' gia presente in cache." << std::endl;
        return shaders[name];
    }

    // Se non esiste, crea un nuovo smart pointer
    std::shared_ptr<Shader> newShader = std::make_shared<Shader>(vertexPath, fragmentPath);

    // Salva nella mappa
    shaders[name] = newShader;

    std::cout << "ShaderManager: Caricato nuovo shader '" << name << "'" << std::endl;
    return newShader;
}

std::shared_ptr<Shader> ShaderManager::get(const std::string& name)
{
    if (shaders.find(name) != shaders.end()) {
        return shaders[name];
    }

    std::cerr << "ERRORE::SHADER_MANAGER: Shader '" << name << "' non trovato!" << std::endl;
    return nullptr;
}

void ShaderManager::clean()
{
    // Svuotando la mappa, i shared_ptr decrementano i contatori.
    // Se arrivano a 0, chiamano il distruttore di Shader che chiama glDeleteProgram.
    shaders.clear();
}