# others-repo-computer-graphics

Raccolta di progetti ed esercitazioni di **Computer Graphics (UniBO)** di altri studenti (Laurea Triennale, Laurea Magistrale e laboratori), archiviati in `.zip` tramite Git LFS e con i **4 progetti 3D C++/OpenGL** principali estratti e adattati per compilare ed essere eseguiti su **macOS (Apple Silicon)**.

---

## Struttura del repository

- **`LT/`** — Progetti della **Laurea Triennale** (2D Elaborato 1, 3D Elaborato 2, WebGL, appunti e tesi):
  - **Progetti 3D C++/OpenGL estratti e pronti con CMake per macOS:**
    1. [`LT/CG25-app3D-master/`](LT/CG25-app3D-master/README.md) — Progetto 2 (A.A. 2025/26): scena 3D navigabile a tema Zelda (castello, isola, lago, personaggi `.obj`, primitive, ImGui, Flat/Gouraud/Phong + Phong/Blinn–Phong, collisioni, skybox).
    2. [`LT/ProjectII_CG-main/`](LT/ProjectII_CG-main/README.md) — Progetto 2: villaggio invernale navigabile (casa, albero, pupazzo di neve, lampioni, GLFW + GLAD + Assimp + ImGui, Gouraud/Phong/Reflection, skybox).
    3. [`LT/UniBoCG23-Elaborato-2-v2-main/`](LT/UniBoCG23-Elaborato-2-v2-main/README.md) — Elaborato 2 (2023): scena 3D navigabile con FreeGLUT/GLUT + GLEW + Assimp + FreeType, menu contestuale, ray-picking e bounding sphere.
    4. [`LT/computer-graphics-master/`](LT/computer-graphics-master/README.md) — Raccolta di esercizi di laboratorio (`bezier`, `model_viewer`, `shaders`) con GLUT + GLEW.
  - **Altri archivi `.zip` (Git LFS):** giochi 2D (`CG-project2D-main.zip`, `CG25-gioco2D-master.zip`, `UniBoCG23-Elaborato-1-main.zip`, `pacman-main.zip`, `pong-master.zip`, `space_invaders-main.zip`), progetti WebGL (`Computer-Graphics-main.zip`, `ComputerGraphics-main.zip`, `ComputerGraphicsUniBO-main.zip`, `Mappamondo-master.zip`, `NavyBuffalo-main.zip`, `marchingdeep-main.zip`), raycaster (`raycastenstein-3d-main.zip`), voxel engine (`littlecraftGL-main.zip`), tesi (`bachelor-thesis-master.zip`, `snd-3d-event-display-master.zip`) e appunti (`ComputerGraphicsNotes-main.zip`).
- **`LM/`** — Archivi `.zip` (Git LFS) di progetti della **Laurea Magistrale** (`ComputerGraphics2022-main.zip`, `HamsterBall-WebGL-main.zip`, `MouseProjectCG-master.zip`, `SpookyWebGL-main.zip`, `carcircuit-main.zip`, `findthemazzmarill-main.zip`, `ichirakuRamen-main.zip`).
- **`lab/`** — Archivio `.zip` di vecchi laboratori (`Computer_Graphics-main.zip`).

---

## Prerequisiti macOS (Homebrew)

Per compilare i progetti 3D su macOS servono:
```zsh
brew install cmake glfw glm assimp
```
*(Nota: su Apple Silicon, se dopo la compilazione in `Desktop/` macOS chiude l'eseguibile con `zsh: killed`, eseguire `codesign --force --sign - <percorso_eseguibile>`).*
