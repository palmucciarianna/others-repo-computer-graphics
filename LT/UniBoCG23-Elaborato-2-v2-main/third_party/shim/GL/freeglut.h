#pragma once
#ifdef __APPLE__
#include <GLUT/glut.h>
#include <stdlib.h>
#ifndef GLUT_CORE_PROFILE
#define GLUT_CORE_PROFILE 0
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef FALSE
#define FALSE 0
#endif
inline void glutInitContextVersion(int, int) {}
inline void glutInitContextProfile(int) {}
inline void glutLeaveMainLoop() { exit(0); }
#else
#include_next <GL/freeglut.h>
#endif
