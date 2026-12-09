# computer-graphics-master (macOS CMake Build)

## Cosa raffigura
Raccolta di 3 esercitazioni di laboratorio OpenGL/GLUT:
1. **`bezier`** (`01_bezier_curves`): disegno interattivo di curve di Bézier con suddivisione adattiva e punti di controllo dinamici.
2. **`model_viewer`** (`03_model_viewer`): visualizzatore 3D interattivo di mesh `.obj` (con trackball, pan `Shift`/`Ctrl` + rotellina, zoom, selezione oggetto con `←`/`→`, trasformazioni `g`/`r`/`s` + `x`/`y`/`z` + rotellina e animazione camera con `Spazio`).
3. **`shaders`** (`06_shaders`): scena 3D con confronto tra diversi shader (Gouraud, Phong, Blinn–Phong, Texture, Toon, Wave) e texture procedurali (`t`, `m`, `f`).

## Come compilare e lanciare (macOS)
```zsh
# Dalla root di questo progetto (LT/computer-graphics-master)
cmake -S . -B build
cmake --build build -j4
codesign --force --sign - build/bezier build/model_viewer build/shaders

# Avvio (da LT/computer-graphics-master per i percorsi relativi 03_model_viewer/Mesh/ e 06_shaders/Shaders/)
./build/bezier
./build/model_viewer
./build/shaders
```

## Modifiche effettuate per macOS
- Aggiornato [`CMakeLists.txt`](CMakeLists.txt) compilando `glew.c` staticamente in `third_party/glew/` e collegando `GLUT.framework`, `OpenGL.framework` e `glm` (Homebrew).
- Aggiunto lo shim [`third_party/glew/include/GL/freeglut.h`](third_party/glew/include/GL/freeglut.h) per `<GLUT/glut.h>` e stub FreeGLUT (`glutSetOption`, `glutStrokeHeight`, `glutLeaveMainLoop`).
- Corretto un cast in [`06_shaders/controller.cpp`](06_shaders/controller.cpp) (`(ShadingType)(... - 1)`).
- Convertiti i 16 shader in `06_shaders/Shaders/*.glsl` da `#version 320 es` a `#version 120` (compatibile con il contesto OpenGL 2.1 di macOS GLUT) e aggiunto `glBindAttribLocation` in [`06_shaders/shaders_utils.cpp`](06_shaders/shaders_utils.cpp).

---

[![Build Status](https://travis-ci.com/federicoB/computer-graphics.svg?token=ARsqFbnmSqtxTfRHuZy8&branch=master)](https://travis-ci.com/federicoB/computer-graphics)

Some OpenGL programs from Computer Graphics course assignments at University of Bologna.

![](https://i.imgur.com/xsZ8Y3u.png)

Every project choosen + additional improvement not required that i added:
- Project 1: Bézier curves drawing:
  - istead of using an array[] for control points i used an std::vector<>. In this way it's possible to have infinite control points.
  - curve rendering is done with adaptive subdivision
- Project 3: Interactive navigation in a 3d scene
- Project 6: Lighting, shading & texture mapping
    - Started from code of project 3, so camera animation is included
    - With key 't' you can change texture of selected object, with 'm' you can change the shader
    - Procedural texture is implemented with a Julia fractal (you can generate new one pressing 'f' )

I would like to thanks for the help [Serena Morigi](http://www.dm.unibo.it/~morigi/), [Matteo Berti](https://github.com/methk), [Devid Farinelli](https://github.com/misterdev) and [Giulio Colombini](https://github.com/GColom)
