# UniBoCG23-Elaborato-2-v2-main (macOS CMake Build)

## Cosa raffigura
Scena 3D navigabile (Elaborato 2, 2023) con primitive procedurali, numerose mesh `.obj` importate con Assimp, skybox cubemap, testo 2D con FreeType, ray-picking con `Ctrl` + click destro, bounding sphere per le collisioni e menu contestuale GLUT (tasto destro) per cambiare materiali e shader.

### Comandi principali
- `w` / `s` / `a` / `d`: movimento telecamera
- Mouse passivo: orientamento visuale; Click sinistro + trascina: trackball
- `Ctrl` + Click destro: seleziona oggetto; Click destro: menu contestuale GLUT
- `g` / `r` / `S`: trasla / ruota / scala (`x`/`y`/`z` asse, `+`/`-` quantità)
- `u` / `j` / `m`: toggle e dimensione bounding sphere; `v`: mostra ancora; `Esc`: esci

## Come compilare e lanciare (macOS)
```zsh
# Dalla root di questo progetto (LT/UniBoCG23-Elaborato-2-v2-main)
cmake -S . -B build -DCMAKE_POLICY_VERSION_MINIMUM=3.5
cmake --build build -j4
codesign --force --sign - build/UniboCG23-Elaborato-2-v2

# Avvio (necessario eseguirlo da src/ per i percorsi relativi Meshes/ e *.glsl)
cd src && ../build/UniboCG23-Elaborato-2-v2
```

## Modifiche effettuate per macOS
- Aggiornato [`CMakeLists.txt`](CMakeLists.txt) rimuovendo i flag statici MinGW/Windows (`-static`), compilando `lib/glew/src/glew.c` come libreria statica, `lib/freetype` da sorgente e collegando `GLUT.framework`, `glm` e `assimp` (Homebrew).
- Aggiunto lo shim [`third_party/shim/GL/freeglut.h`](third_party/shim/GL/freeglut.h) che reindirizza `<GL/freeglut.h>` a `<GLUT/glut.h>` su macOS e definisce `TRUE`/`FALSE` e gli stub per le estensioni FreeGLUT (`glutInitContextVersion`, `glutInitContextProfile`, `glutLeaveMainLoop`).
- Aggiornato [`src/main.cpp`](src/main.cpp) con `GLUT_3_2_CORE_PROFILE` sotto `#ifdef __APPLE__`.
- Aggiunto il placeholder [`src/Meshes/NanoV4.stl`](src/Meshes/NanoV4.stl) (assente dal repository originale) per evitare l'errore di caricamento Assimp all'avvio.

---

# UniBoCG23-Elaborato-2-v2
## Obiettivi del progetto
Creazione di un’applicazione grafica in C (C++) che utilizzi le librerie Opengl e pipeline
di rendering programmabile mediante vertex shader e fragment shader .
Nello specifico si tratta di realizzare una scena navigabile in grafica 3D, in cui sono
previste interazioni con l’utente e la gestione delle collisioni con la telecamera.
### Requisiti da soddisfare:
* La modellazione della geometria deve avvenire sia tramite assemblaggio di primitive (cubi, piramidi, sfere, cilindri, coni, tori) sia importando dall’esterno modelli tridimensionali in formato .obj.
* Bisogna poter selezionare ogni oggetto, modellato mediante le primitive, con il click del mouse sulla finestra grafica e poter cambiare i materiali ed il tipo di shader da utilizzare per la colorazione. I modelli obj importanti dall’esterno verranno colorati usando le informazioni contenute nel file .mtl (dei materiali). 
* Implementare tramite shader 
  * il modello di illuminazione di Phong e di Blinn Phong mediante shading di tipo interpolativo
  * il modello di illuminazione di Phong e di Blinn Phong mediante shading di tipo Phong
  * La texturizzazione delle primitive.
* Aggiungere una cubemap alla scena
* Muoversi nella scena mediante il trackball, con l’evento passive del mouse e con i tasti wasd per muoversi in avanti, indietro, a destra e a sinistra nella scena.
