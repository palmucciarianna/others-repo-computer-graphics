#include "LightManager.h"
#include "Shader.h"
#include "Light.h"

void LightManager::addLight(const Light& light) {
    lights.push_back(light);
}

void LightManager::uploadToShader(std::shared_ptr<Shader> shader) {
    int activeLightsCount = 0;

    // Itera su tutte le luci definite nel motore
    for (int i = 0; i < lights.size(); i++) {
        // Se la luce è spenta, la saltiamo. Non la mandiamo proprio alla GPU.
        if (!lights[i].active) continue;

        // activeLightsCount è l'indice nell'array dello shader, non l'indice nel vettore C++.
        std::string base = "lights[" + std::to_string(activeLightsCount) + "]";

        // Caricamento proprietà
        shader->setUniform1i(base + ".type", (int)lights[i].type);
        shader->setUniform3f(base + ".position", lights[i].position);
        shader->setUniform3f(base + ".direction", lights[i].direction);
        shader->setUniform3f(base + ".ambient", lights[i].ambient);
        shader->setUniform3f(base + ".diffuse", lights[i].diffuse);
        shader->setUniform3f(base + ".specular", lights[i].specular);

        // Attenuazione
        shader->setUniform1f(base + ".constant", lights[i].constant);
        shader->setUniform1f(base + ".linear", lights[i].linear);
        shader->setUniform1f(base + ".quadratic", lights[i].quadratic);

        // Spot Light
        shader->setUniform1f(base + ".cutOff", lights[i].cutOff);
        shader->setUniform1f(base + ".outerCutOff", lights[i].outerCutOff);

        activeLightsCount++;

        // Limite hard-coded dello shader
        if (activeLightsCount >= 16) break;
    }

    // Uniform critica: dice al loop for nello shader quando fermarsi
    shader->setUniform1i("u_ActualLightCount", activeLightsCount);
}