#pragma once
#include <vector>
#include <memory>
#include "Light.h"

class Shader;

/**
 * @class LightManager
 * @brief Gestisce una collezione di luci e il loro invio agli shader.
 * Risolve il problema di dover settare manualmente dozzine di uniform per ogni luce.
 */
class LightManager {
public:
	// Lista pubblica delle luci (per facile accesso dalla GUI)
	std::vector<Light> lights;

	void addLight(const Light& light);

	/**
	 * @brief Invia i dati di tutte le luci attive allo shader specificato.
	 * Questo metodo deve essere chiamato ogni frame prima di renderizzare gli oggetti.
	 * @param shader Lo shader che deve ricevere i dati (es. Phong Shader).
	 */
	void uploadToShader(std::shared_ptr<Shader> shader);
};