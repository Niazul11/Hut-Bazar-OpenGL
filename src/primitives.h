// Basic shapes, the two drawing algorithms and the signboard.
#ifndef PRIMITIVES_H
#define PRIMITIVES_H

#ifdef _WIN32
#include <windows.h>
#endif
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>

const float PI = 3.14159265f;

inline void col (float r, float g, float b)       { glColor3f(r, g, b); }
inline void col4(float r, float g, float b, float a) { glColor4f(r, g, b, a); }

void fillCircle(float cx, float cy, float r, int s = 36);
void strokeCircle(float cx, float cy, float r, int s = 36);
void fillEllipse(float cx, float cy, float rx, float ry, int s = 36);
void rect(float x1, float y1, float x2, float y2);
void tri(float x1, float y1, float x2, float y2, float x3, float y3);
void ln(float x1, float y1, float x2, float y2);
void drawCircleMidpoint(float xc, float yc, float r);
void drawLineBresenham(float x1, float y1, float x2, float y2);
void drawSignboard(float cx, float cy, float bw, float bh,
                   float br, float bg, float bb,
                   const std::string& text,
                   float tr, float tg, float tb,
                   float sc);
void drawShadow(float x, float y, float w, float h);

#endif
