#include "Timer.h"
#include <GLFW/glfw3.h>
#include <thread>
#include <chrono>
#include <algorithm> // per std::min

namespace Timer {

    // Configurazioni
    static const double TARGET_FPS = 60.0;
    static const double TARGET_FRAME_TIME = 1.0 / TARGET_FPS;

    // Massimo delta time possibile (es. per evitare glitch fisici se la finestra viene trascinata)
    // 0.05f equivale a scendere fino a 20 FPS prima di rallentare il tempo di gioco "reale"
    static const float MAX_DELTA_TIME = 0.05f;

    // Stato interno
    static double lastFrameTime = 0.0;
    static float deltaTime = 0.0f;
    static double totalTime = 0.0; // Accumulatore interno

    void init() {
        lastFrameTime = glfwGetTime();
        deltaTime = 0.0f;
        totalTime = 0.0;
    }

    void update() {
        double currentTime = glfwGetTime();

        // 1. Calcolo quanto tempo è passato dall'ultimo frame NON limitato
        // Questo serve per capire quanto dobbiamo aspettare
        double timeSinceLastFrame = currentTime - lastFrameTime;

        // 2. FPS CAP (Limitatore)
        // Se siamo stati troppo veloci (abbiamo impiegato meno del target)...
        if (timeSinceLastFrame < TARGET_FRAME_TIME) {

            // Calcoliamo quando dovrebbe finire esattamente questo frame
            double targetTime = lastFrameTime + TARGET_FRAME_TIME;

            // Ciclo di attesa (Busy Wait ibrido)
            while (currentTime < targetTime) {
                // Se manca ancora molto tempo (> 5ms), dormiamo per risparmiare CPU
                if (targetTime - currentTime > 0.005) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }
                else {
                    // Se manca pochissimo, non dormiamo (sleep è imprecisa),
                    // ma facciamo yield per non bloccare completamente il thread
                    std::this_thread::yield();
                }
                currentTime = glfwGetTime();
            }
        }

        // 3. Calcolo finale del Delta Time
        // Ora 'currentTime' è sicuramente >= del tempo target
        double finalFrameTime = currentTime - lastFrameTime;

        // Aggiorniamo lastFrameTime per il prossimo giro
        lastFrameTime = currentTime;

        // 4. Clamp del Delta Time (Sicurezza per la fisica)
        // Evitiamo valori giganti se l'applicazione si blocca
        deltaTime = std::min(static_cast<float>(finalFrameTime), MAX_DELTA_TIME);

        // Aggiorniamo il tempo totale (usiamo l'accumulatore o glfwGetTime diretto)
        totalTime += deltaTime;
    }

    float getDeltaTime() {
        return deltaTime;
    }

    float getTotalTime() {
        return static_cast<float>(totalTime);
    }

    float getCurrentFPS() {
        // Evitiamo divisioni per zero
        if (deltaTime <= 0.0f) return 0.0f;
        return 1.0f / deltaTime;
    }
}