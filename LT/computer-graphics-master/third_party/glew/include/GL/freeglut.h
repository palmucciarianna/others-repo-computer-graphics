#pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#include <stdlib.h>
#ifndef GLUT_CORE_PROFILE
#define GLUT_CORE_PROFILE 0
#endif
#ifndef GLUT_MULTISAMPLE
#define GLUT_MULTISAMPLE 0x0080
#endif
#ifndef GLUT_3_2_CORE_PROFILE
#define GLUT_3_2_CORE_PROFILE 0
#endif
inline void glutInitContextVersion(int, int) {}
inline void glutInitContextProfile(int) {}
inline void glutLeaveMainLoop() { exit(0); }
inline void glutSetOption(unsigned int, int) {}
inline float glutStrokeHeight(void*) { return 119.05f; }
#else
#include_next <GL/freeglut.h>
#endif
