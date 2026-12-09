#pragma once
// Librerie ImGui e GLM
#include <imgui/imgui.h>
#include <imgui/imgui_impl_glfw.h>
#include <imgui/imgui_impl_opengl3.h>
#include <vector>
#include <string>
#include <glm/glm.hpp>

// Forward declarations
class Window;
class Engine;
struct SceneObject;
enum LightingModel : int;
class LightManager;

/**
 * @class ImGuiManager
 * @brief Classe statica wrapper per gestire l'interfaccia utente (UI) con Dear ImGui.
 * Disegna pannelli per luci, proprietà oggetti, gerarchia scena e statistiche.
 */
class ImGuiManager {
public:
	/**
	 * @brief Inizializza il sistema ImGui e i backend (GLFW + OpenGL3).
	 *
	 * Crea il contesto ImGui, applica lo stile e collega le callback
	 * di input alla finestra GLFW utilizzata dal motore.
	 *
	 * @param window Riferimento alla finestra principale del motore.
	 */
	static void init(Window& window);

	/**
	 * @brief Rilascia tutte le risorse ImGui e chiude i backend.
	 *
	 * Deve essere chiamata prima della chiusura dell’applicazione o della finestra.
	 */
	static void shutdown();

	/**
	 * @brief Inizia un nuovo frame ImGui.
	 *
	 * Chiama le funzioni necessarie per inizializzare un nuovo frame,
	 * inclusi backend GLFW e OpenGL.
	 */
	static void beginFrame();

	/**
	 * @brief Termina il frame ImGui e renderizza la UI.
	 *
	 * Deve essere chiamata dopo aver disegnato tutti i pannelli.
	 */
	static void endFrame();

	/**
	 * @brief Indica se ImGui vuole catturare l'input del mouse.
	 *
	 * Utile per evitare conflitti con il sistema di input del motore
	 * (es. bloccare la camera quando si interagisce con l'interfaccia).
	 *
	 * @return true se ImGui sta utilizzando il mouse, false altrimenti.
	 */
	static bool wantCaptureMouse();

	/**
	*@brief Disegna il pannello per le impostazioni globali di illuminazione.
	*
	* Permette di selezionare la formula speculare da usare(Blinn–Phong o Phong).
	*
	* @param useBlinnPhong Booleano che controlla la modalità di shading speculare.
	*/
	static void drawIlluminationPanel(bool& useBlinnPhong);

	/**
	 * @brief Mostra un menu contestuale (tasto destro) per la gestione della camera.
	 *
	 * Consente di scegliere tra diverse modalità: FreeLook, Orbit, Navigation.
	 *
	 * @param engine Puntatore al motore per aggiornare la modalità della camera.
	 * @param isOrbitMode Riferimento al flag che indica la modalità orbit.
	 */
	static void drawCameraMenu(Engine* engine, bool& isOrbitMode);

	/**
	 * @brief Visualizza un piccolo pannello di debug con FPS e ms/frame.
	 *
	 * @param deltaTime Tempo tra i frame, utile per calcoli aggiuntivi.
	 */
	static void drawStats(float deltaTime);

	/**
	 * @brief Disegna il pannello avanzato di gestione delle luci della scena.
	 *
	 * Permette di:
	 *  - aggiungere nuove luci
	 *  - modificarne tipo, posizione, colori, attenuazione
	 *  - configurare parametri degli spot (cutoff interno/esterno)
	 *  - attivare/disattivare e rimuovere luci
	 *
	 * @param lightManager Riferimento al gestore delle luci del motore.
	 */
	static void renderLightControls(LightManager& lightManager);

	/**
	 * @brief Mostra il pannello di ispezione e modifica di un oggetto della scena.
	 *
	 * Permette la modifica di:
	 *  - trasformazioni (posizione, scala, rotazione)
	 *  - shading e rendering
	 *  - texture e anteprime
	 *  - animazioni base
	 *  - materiale (anche con preset)
	 *  - materiali delle singole mesh di un modello importato
	 *
	 * @param obj Puntatore all’oggetto selezionato (può essere nullptr).
	 */
	static void renderObjectProperties(SceneObject* obj);

	/**
	 * @brief Pannello per creare nuove primitive 3D e aggiungerle alla scena.
	 *
	 * Supporta sfera, cubo, cilindro, piramide, toro e piani.
	 * Imposta parametri e materiali di default, e seleziona il nuovo oggetto.
	 *
	 * @param objects Vettore degli oggetti della scena.
	 * @param selectedObject Puntatore aggiornato all’oggetto appena creato.
	 */
	static void addShapeFromSelection(std::vector<SceneObject>& objects, SceneObject*& selectedObject);

	/**
	 * @brief Disegna la gerarchia degli oggetti della scena.
	 *
	 * Permette di:
	 *  - selezionare un oggetto
	 *  - deselezionare tutto
	 *  - eliminare oggetti via menu contestuale
	 *  - duplicare un oggetto mantenendone le proprietà
	 *
	 * Nota: gestisce azioni differite per evitare modifiche al vector durante l'iterazione.
	 *
	 * @param objects Vettore degli oggetti della scena.
	 * @param selectedObject Puntatore all’oggetto selezionato.
	 */
	static void drawSceneHierarchy(std::vector<SceneObject>& objects, SceneObject*& selectedObject);
};