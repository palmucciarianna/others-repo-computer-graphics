#pragma once
#include <string.h>
#include <stdio.h>
#ifndef _MSC_VER
#define strcpy_s(dst, src) strcpy(dst, src)
#define strcat_s(dst, src) strcat(dst, src)
#define sprintf_s(...) sprintf(__VA_ARGS__)
#endif
