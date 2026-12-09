# ProjectII_CG-main (macOS CMake Build)

## Cosa raffigura
Scena 3D interattiva di un **villaggio invernale** con:
- **Modelli `.obj` + `.mtl`:** casa (`house.obj`), albero di Natale (`christmas-tree.obj`), pupazzo di neve (`snowman.obj`) e lampioni (`streetlight.obj`), insieme a primitive generate da `ShapeGenerator`.
- **Funzionalità grafiche:** telecamera multi-modalità (`Navigation`, `Orbit`, `FreeLook`), `LightManager` con più luci, shader `gourand`, `phong`, `reflection` e `skybox`, interfaccia **ImGui**.

## Come compilare e lanciare (macOS)
```zsh
# Dalla root di questo progetto (LT/ProjectII_CG-main)
cmake -S . -B build
cmake --build build -j4
codesign --force --sign - build/ProjectII_CG

# Avvio (necessario eseguirlo da ProgettoII_CG/ per i percorsi relativi mesh/ e *.glsl)
cd ProgettoII_CG && ../build/ProjectII_CG
```

## Modifiche effettuate per macOS
- Aggiunto [`CMakeLists.txt`](CMakeLists.txt) per compilare con `OpenGL`, `glfw`, `glm`, `assimp` (Homebrew) e `ImGui`/`GLAD` locali (usando gli header `glad`/`KHR` da `../CG25-app3D-master/dependencies`).
- Aggiunto `glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE)` sotto `#ifdef __APPLE__` in [`ProgettoII_CG/Engine.cpp`](ProgettoII_CG/Engine.cpp).
- Aggiunto [`compat_macos.h`](compat_macos.h) per mappare `_malloca` (MSVC) ad `alloca`.
- Creati **4 file `.obj` placeholder** in `ProgettoII_CG/mesh/` (`christmas-tree.obj`, `house.obj`, `snowman.obj`, `streetlight.obj`) collegati ai `.mtl` esistenti, poiché nel repository originale `*.obj` era stato escluso per errore dal `.gitignore`.
