#pragma once

#include <map>
#include <string>
#include <memory>

class Shader;

class ShaderManager {
private:
    // Mappa: Nome shader ("phong") -> Puntatore allo Shader
    static std::map<std::string, std::shared_ptr<Shader>> shaders;

public:
    // Carica uno shader da file, lo compila e lo salva nella mappa con un nome
    static std::shared_ptr<Shader> load(const std::string& name, const std::string& vertexPath, const std::string& fragmentPath);

    // Recupera uno shader già caricato tramite il suo nome
    static std::shared_ptr<Shader> get(const std::string& name);

    // Pulisce tutto (utile alla chiusura)
    static void clean();

private:
    // Costruttore privato perché è una classe puramente statica
    ShaderManager() {}
};