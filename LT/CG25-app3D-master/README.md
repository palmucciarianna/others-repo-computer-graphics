# CG25-app3D-master (macOS CMake Build)

## Cosa raffigura
Scena 3D interattiva e navigabile (A.A. 2025/26) ispirata al mondo di **Zelda**:
- **Primitive procedurali costruite a mano:** terreno erboso (`Plane`), lago animato con shader wave (`Lake`), salvagente a toro (`Swim Ring`) e `Triforce` composta da più parti.
- **Modelli `.obj` + `.mtl` importati con Assimp:** `Hyrule_Castle.obj`, `Island.obj`, `House.obj`, `Urbosa.obj`, `Paya.obj`, `Zelda.obj`, `Link.obj`, `Ganon.obj`, `Horse.obj`, `Bass.obj`, `Diamond.obj` (riflettente).
- **Funzionalità grafiche:** telecamera FPS + trackball, collisioni con `BoundingBox` e raggio camera, 2+ luci puntiformi regolabili da **ImGui**, shading **Flat / Gouraud / Phong** e switch separato **Phong / Blinn–Phong**, texture 2D e skybox cubemap.

## Come compilare e lanciare (macOS)
```zsh
# Dalla root di questo progetto (LT/CG25-app3D-master)
cmake -S . -B build
cmake --build build -j4
codesign --force --sign - build/CG25-app3D

# Avvio (necessario eseguirlo da LT/CG25-app3D-master per i percorsi relativi resources/)
./build/CG25-app3D
```

## Modifiche effettuate per macOS
- Aggiunto [`CMakeLists.txt`](CMakeLists.txt) per compilare su macOS con `OpenGL`, `glfw`, `glm`, `assimp` (Homebrew) e `ImGui`/`GLAD` locali.
- Aggiunto `glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE)` sotto `#ifdef __APPLE__` in [`src/utils/initializations.cpp`](src/utils/initializations.cpp).
- Aggiunto [`compat_macos.h`](compat_macos.h) (incluso via `-include` in CMake) per mappare le macro MSVC `strcpy_s`, `strcat_s` e `sprintf_s` alle equivalenti funzioni standard C.

---

# Progetto 2 - Computer Graphics - A.A. 2025/26

## Sviluppo di un'app interattiva 3D

### Obiettivi:

- Sviluppare un'applicazione grafica in C++ che sfrutti le potenzialità di OpenGL e della pipeline di rendering programmabile, e faccia uso della libreria ImGUI per la personalizzazione, con l'obiettivo di creare un ambiente 3D interattivo e immersivo.

### Requisiti tecnici:

- **Modellazione**:
    - Creazione di geometrie complesse assemblando primitive geometriche di base (cubo, piramide, sfera, cilindro, cono, toro).
    - Importazione di modelli 3D esterni in formato .obj, garantendo la corretta gestione dei materiali associati (file .mtl).

- **Interazione**:
    - **Selezione**: Permettere all'utente di selezionare individualmente gli oggetti mediante un clic del mouse. Visualizzare sulla Gui il nome dell’oggetto selezionato.
    - **Modifica**: L'utente potrà personalizzare l'aspetto degli oggetti selezionati accedendo a un menu contestuale. Questo menu permetterà di:
        - Modificare il **materiale**: Per le primitive di base, sarà possibile cambiare il materiale dell'oggetto tra un insieme di materiali base.
        - Scegliere lo **shader**: Sia per le primitive di base che per i modelli importati, sarà possibile selezionare diversi shader (tra quelli specificati successivamente nella sezione Illuminazione) per ottenere effetti visivi differenti.

- **Navigazione**: Implementare un sistema di navigazione basato sia sul trackball, che sulla modifica della direzione della camera mediante il movimento passivo del mouse sulla finestra,  combinato con i comandi WASD per spostarsi liberamente all'interno della scena.

- **Illuminazione**:
    - Prevedere la presenza di due luci puntiformi nella scena, delle quali si possono modificare le posizioni nel mondo mediante interfaccia imGUI.
    - Modelli di illuminazione: Implementare i modelli di Phong e Blinn-Phong, utilizzando entrambe le tecniche di shading interpolativo e Phong.

- **Texture**:
    - **Applicazione di texture**: Permettere di applicare texture alle primitive geometriche.

- **Effetti**:
    - **Cubemap**: Integrare una cubemap per simulare un ambiente circostante e creare effetti di riflessione realistici.

- **Gestione delle collisioni**:
    - **Collisioni con la telecamera**: Implementare un sistema di rilevamento delle collisioni tra la telecamera e gli oggetti della scena, evitando che la telecamera penetri all'interno degli oggetti.

- **Animazioni**:
    - Implementare animazioni degli oggetti della scena.
