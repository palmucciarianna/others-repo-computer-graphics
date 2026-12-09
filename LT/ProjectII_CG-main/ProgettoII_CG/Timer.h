#pragma once

namespace Timer {

    // Inizializza il timer
    void init();

    // Calcola il delta time e gestisce il cap a 60 FPS
    void update();

    // Getters
    float getDeltaTime();
    float getTotalTime(); // Tempo totale dall'inizio dell'app
    float getCurrentFPS();
}