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
#define PI 3.14159265f

/* ================================================================
   GLOBAL STATE VARIABLES
================================================================ */
float vanX = -6.0f;
int   vanDir = 1;
float vanSpd = 0.004f;
float vanWheelAng = 0.0f;

float cartX = 6.0f;
int   cartDir = -1;
float cartSpd = 0.003f;
float cartWheelAng = 0.0f;

// === [REQUIREMENT: ANIMATION] === Global time accumulator T drives all
// time-based animations (cloud movement, bird flapping, flag waving, etc.)
float T = 0.0f;

float cX[9]    = {-5.0f, -3.5f, -1.5f,  0.5f,  2.5f,  4.0f, -2.5f,  1.0f,  5.0f};
float cY[9]    = { 0.85f, 0.75f, 0.88f, 0.78f,  0.90f, 0.80f, 0.72f, 0.85f, 0.75f};
float cSpd[9]  = { 0.0045f, 0.0038f, 0.0052f, 0.0040f, 0.0048f, 0.0035f, 0.0050f, 0.0042f, 0.0039f};
int   cType[9] = {0, 1, 2, 0, 1, 2, 1, 0, 2};
float cScale[9]= {1.2f, 0.9f, 1.1f, 1.0f, 1.3f, 0.8f, 1.0f, 1.1f, 0.9f};

float bX[6]   = {-4.5f, -3.6f, -2.1f, -0.8f,  1.0f,  2.5f};
float bY[6]   = { 0.72f,  0.64f,  0.78f,  0.68f,  0.74f,  0.62f};
float bSpd[6] = { 0.005f,  0.004f,  0.006f,  0.0035f, 0.0045f, 0.005f};

struct Person
{
    float x, y, spd, walkPhase;
    int   dir;
    float r,  g,  b;
    float sr, sg, sb;
    float hs;
} ppl[32] =
{
    {-4.5f,-0.05f,0.0030f,0.0f, 1, 0.92f,0.75f,0.52f, 0.80f,0.20f,0.20f, 1.28f},
    {-3.8f,-0.08f,0.0022f,1.2f,-1, 0.85f,0.65f,0.45f, 0.20f,0.45f,0.85f, 1.12f},
    {-2.9f,-0.04f,0.0028f,2.5f, 1, 0.90f,0.72f,0.52f, 0.30f,0.72f,0.28f, 1.35f},
    {-2.1f,-0.09f,0.0018f,0.7f,-1, 0.88f,0.68f,0.48f, 0.78f,0.35f,0.72f, 1.10f},
    {-1.3f,-0.03f,0.0032f,3.8f, 1, 0.92f,0.75f,0.52f, 0.90f,0.62f,0.10f, 1.38f},
    {-0.4f,-0.07f,0.0025f,5.1f,-1, 0.85f,0.65f,0.45f, 0.15f,0.58f,0.68f, 1.20f},
    { 2.0f,-0.04f,0.0026f,0.6f, 1, 0.92f,0.74f,0.52f, 0.10f,0.38f,0.62f, 1.32f},
    { 2.8f,-0.06f,0.0019f,2.9f,-1, 0.88f,0.70f,0.50f, 0.72f,0.18f,0.22f, 1.10f},
    { 3.6f,-0.03f,0.0024f,5.6f, 1, 0.89f,0.71f,0.51f, 0.55f,0.15f,0.35f, 1.22f},
    { 4.2f,-0.07f,0.0017f,3.3f,-1, 0.91f,0.73f,0.53f, 0.25f,0.65f,0.45f, 1.36f},
    {-4.0f,-0.05f,0.0029f,0.9f, 1, 0.86f,0.67f,0.47f, 0.80f,0.50f,0.10f, 1.15f},
    {-3.2f,-0.09f,0.0021f,6.1f,-1, 0.90f,0.74f,0.52f, 0.15f,0.28f,0.78f, 1.30f},
    {-1.8f,-0.04f,0.0014f,2.1f, 1, 0.87f,0.69f,0.49f, 0.70f,0.22f,0.60f, 1.13f},
    {-0.8f,-0.07f,0.0033f,4.8f,-1, 0.93f,0.76f,0.54f, 0.40f,0.72f,0.18f, 1.27f},
    {-4.8f,-0.03f,0.0023f,1.0f, 1, 0.88f,0.70f,0.50f, 0.90f,0.30f,0.40f, 1.19f},
    { 1.5f,-0.08f,0.0016f,3.6f,-1, 0.91f,0.73f,0.51f, 0.20f,0.58f,0.82f, 1.34f},
    { 3.1f,-0.05f,0.0027f,5.2f, 1, 0.89f,0.71f,0.51f, 0.60f,0.40f,0.20f, 1.16f},
    {-3.5f,-0.06f,0.0022f,2.3f,-1, 0.92f,0.75f,0.53f, 0.30f,0.20f,0.70f, 1.40f},
    {-4.3f,-0.04f,0.0018f,4.7f, 1, 0.88f,0.70f,0.50f, 0.62f,0.22f,0.18f, 1.21f},
    {-2.6f,-0.07f,0.0031f,0.4f,-1, 0.90f,0.72f,0.52f, 0.18f,0.52f,0.28f, 1.11f},
    {-1.5f,-0.03f,0.0019f,5.8f, 1, 0.86f,0.67f,0.47f, 0.75f,0.30f,0.60f, 1.26f},
    { 4.8f,-0.08f,0.0025f,1.7f,-1, 0.91f,0.73f,0.51f, 0.30f,0.70f,0.25f, 1.14f},
    { 1.9f,-0.05f,0.0013f,3.2f, 1, 0.89f,0.71f,0.51f, 0.85f,0.55f,0.12f, 1.38f},
    { 3.4f,-0.07f,0.0028f,6.3f,-1, 0.87f,0.69f,0.49f, 0.22f,0.45f,0.82f, 1.09f},
    {-3.0f,-0.04f,0.0020f,4.0f, 1, 0.92f,0.74f,0.52f, 0.68f,0.18f,0.35f, 1.24f},
    {-1.0f,-0.08f,0.0034f,1.5f,-1, 0.90f,0.73f,0.53f, 0.12f,0.62f,0.45f, 1.39f},
    { 4.6f,-0.05f,0.0016f,2.8f, 1, 0.88f,0.70f,0.50f, 0.90f,0.42f,0.08f, 1.13f},
    { 2.4f,-0.07f,0.0023f,5.4f,-1, 0.91f,0.74f,0.52f, 0.35f,0.28f,0.75f, 1.29f},
    {-4.6f,-0.03f,0.0017f,3.0f, 1, 0.89f,0.71f,0.51f, 0.55f,0.72f,0.18f, 1.18f},
    {-2.3f,-0.06f,0.0029f,0.2f,-1, 0.87f,0.68f,0.48f, 0.78f,0.20f,0.55f, 1.23f},
    { 4.5f,-0.04f,0.0021f,4.5f, 1, 0.92f,0.75f,0.52f, 0.20f,0.55f,0.80f, 1.33f},
    {-4.9f,-0.08f,0.0015f,2.0f,-1, 0.90f,0.72f,0.52f, 0.88f,0.35f,0.15f, 1.16f},
};

float dogX      = -3.5f;
int   dogDir    =  1;
int   dogState  =  0;
float dogTimer  =  0.0f;

float goatX[2]     = { 3.60f, 4.00f };
int   goatDir2[2]  = { 1, -1 };
float goatPhase[2] = { 0.0f, 1.5f };
int   goatState2[2]= { 0, 0 };
float goatTimer2[2]= { 0.0f, 0.0f };

float boatX[3]   = {-3.5f,  0.0f,  3.2f};
float boatY[3]   = { 0.245f, 0.255f, 0.240f};
float boatSpd[3] = { 0.0008f, 0.0006f, 0.0009f};
int   boatDir3[3]= { 1, -1, 1};

float treeSway  = 0.0f;
int   isNight   = 0;
int   isRaining = 0;

#define MAX_RAIN 200
struct RainDrop { float x, y, speed; } rain[MAX_RAIN];

int   lightningActive    = 0;
float lightningTimer     = 0.0f;
float lightningCountdown = 0.0f;
float boltX[8], boltY[8];
int   numBoltSeg = 0;

/* ================================================================
   PRIMITIVE HELPER WRAPPERS
================================================================ */
static inline void col (float r, float g, float b)       { glColor3f(r, g, b); }
static inline void col4(float r, float g, float b, float a) { glColor4f(r, g, b, a); }

// === [REQUIREMENT: GRAPHICS PRIMITIVE — GL_TRIANGLE_FAN] ===
// fillCircle uses GL_TRIANGLE_FAN to draw a solid filled circle.
void fillCircle(float cx, float cy, float r, int s = 36)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i = 0; i <= s; i++)
    {
        float a = 2 * PI * i / s;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

// === [REQUIREMENT: GRAPHICS PRIMITIVE — GL_LINE_LOOP] ===
void strokeCircle(float cx, float cy, float r, int s = 36)
{
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < s; i++)
    {
        float a = 2 * PI * i / s;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

void fillEllipse(float cx, float cy, float rx, float ry, int s = 36)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for(int i = 0; i <= s; i++)
    {
        float a = 2 * PI * i / s;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

// === [REQUIREMENT: GRAPHICS PRIMITIVE — GL_QUADS] ===
// rect() is used throughout the scene to draw rectangular shapes.
void rect(float x1, float y1, float x2, float y2)
{
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

// === [REQUIREMENT: GRAPHICS PRIMITIVE — GL_TRIANGLES] ===
void tri(float x1, float y1, float x2, float y2, float x3, float y3)
{
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

// === [REQUIREMENT: GRAPHICS PRIMITIVE — GL_LINES] ===
void ln(float x1, float y1, float x2, float y2)
{
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

/* ================================================================
   ALGORITHM 1: MIDPOINT CIRCLE ALGORITHM
   Used to draw wheel rim outlines on the van and hand cart.
   Plots 8 symmetric octant points per iteration using only
   integer arithmetic — no trigonometry needed.
================================================================ */
void drawCircleMidpoint(float xc, float yc, float r)
{
    int ir = (int)(r * 1000);
    int x  = ir, y = 0, err = 0;

    // === [REQUIREMENT: GRAPHICS PRIMITIVE — GL_POINTS] ===
    // The Midpoint Circle Algorithm plots individual pixel points
    // using GL_POINTS to construct the circle outline.
    glBegin(GL_POINTS);
    while(x >= y)
    {
        glVertex2f(xc + x/1000.0f, yc + y/1000.0f);
        glVertex2f(xc + y/1000.0f, yc + x/1000.0f);
        glVertex2f(xc - y/1000.0f, yc + x/1000.0f);
        glVertex2f(xc - x/1000.0f, yc + y/1000.0f);
        glVertex2f(xc - x/1000.0f, yc - y/1000.0f);
        glVertex2f(xc - y/1000.0f, yc - x/1000.0f);
        glVertex2f(xc + y/1000.0f, yc - x/1000.0f);
        glVertex2f(xc + x/1000.0f, yc - y/1000.0f);
        if(err <= 0) { y += 1; err += 2*y + 1; }
        if(err >  0) { x -= 1; err -= 2*x + 1; }
    }
    glEnd();
}

/* ================================================================
   ALGORITHM 2: BRESENHAM LINE ALGORITHM
   Used to draw horizontal bamboo rails in drawBambooFence().
   Uses integer-only arithmetic — no floating point inside the loop.
================================================================ */
void drawLineBresenham(float x1, float y1, float x2, float y2)
{
    int ix1 = (int)(x1 * 1000), iy1 = (int)(y1 * 1000);
    int ix2 = (int)(x2 * 1000), iy2 = (int)(y2 * 1000);
    int dx  = abs(ix2 - ix1), dy = abs(iy2 - iy1);
    int sx  = ix1 < ix2 ? 1 : -1;
    int sy  = iy1 < iy2 ? 1 : -1;
    int err = (dx > dy ? dx : -dy) / 2, e2;

    // === [REQUIREMENT: GRAPHICS PRIMITIVE — GL_POINTS] ===
    // Bresenham's algorithm rasterises the line as discrete GL_POINTS.
    glBegin(GL_POINTS);
    for(;;)
    {
        glVertex2f(ix1 / 1000.0f, iy1 / 1000.0f);
        if(ix1 == ix2 && iy1 == iy2) break;
        e2 = err;
        if(e2 > -dx) { err -= dy; ix1 += sx; }
        if(e2 <  dy) { err += dx; iy1 += sy; }
    }
    glEnd();
}

/* ================================================================
   SIGNBOARD RENDERER
================================================================ */
void drawSignboard(float cx, float cy, float bw, float bh,
                   float br, float bg, float bb,
                   const std::string& text,
                   float tr, float tg, float tb,
                   float sc)
{
    col(br*0.22f, bg*0.18f, bb*0.15f);
    rect(cx-bw-0.005f, cy-0.004f, cx+bw+0.005f, cy+bh+0.004f);
    col(br, bg, bb);
    rect(cx-bw, cy, cx+bw, cy+bh);
    col(tr*0.70f, tg*0.70f, tb*0.70f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(cx-bw, cy);
    glVertex2f(cx+bw, cy);
    glVertex2f(cx+bw, cy+bh);
    glVertex2f(cx-bw, cy+bh);
    glEnd();

    int   len    = (int)text.size();
    float charW  = 104.76f * sc;
    float totalW = len * charW;
    float startX = cx - totalW * 0.5f;
    float textY  = cy + bh * 0.30f;

    static const float off[2][2] = { {0.0f, 0.0f}, {0.0008f, 0.0008f} };
    for(int pass = 0; pass < 2; pass++)
    {
        col(tr, tg, tb);

        // === [REQUIREMENT: 2D TRANSFORMATION — TRANSLATION & SCALING] ===
        // glTranslatef positions the text label on the signboard.
        // glScalef scales the GLUT stroke font to the desired size.
        glPushMatrix();
        glTranslatef(startX + off[pass][0], textY + off[pass][1], 0.0f);
        glScalef(sc, sc, 1.0f);
        for(char c : text)
            glutStrokeCharacter(GLUT_STROKE_MONO_ROMAN, c);
        glPopMatrix();
    }
}

void drawShadow(float x, float y, float w, float h)
{
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    col4(0.1f, 0.05f, 0.00f, 0.35f);
    fillEllipse(x, y, w, h, 28);
}

/* ================================================================
   SKY — DAY / NIGHT
================================================================ */
void drawSky()
{
    if(!isNight)
    {
        glBegin(GL_QUADS);
        col(0.52f, 0.78f, 0.95f); glVertex2f(-6.0f, 1.0f); glVertex2f( 6.0f, 1.0f);
        col(0.72f, 0.90f, 1.00f); glVertex2f( 6.0f, 0.10f); glVertex2f(-6.0f, 0.10f);
        glEnd();
    }
    else
    {
        glBegin(GL_QUADS);
        col(0.02f, 0.04f, 0.16f); glVertex2f(-6.0f, 1.0f); glVertex2f( 6.0f, 1.0f);
        col(0.04f, 0.08f, 0.22f); glVertex2f( 6.0f, 0.10f); glVertex2f(-6.0f, 0.10f);
        glEnd();
    }
}

void drawSun()
{
    float sx = -2.5f, sy = 0.88f;
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glBegin(GL_TRIANGLE_FAN);
    col4(1.0f, 0.9f, 0.3f, 0.6f); glVertex2f(sx, sy);
    col4(1.0f, 0.8f, 0.1f, 0.0f);
    for(int i = 0; i <= 48; i++)
    {
        float a = 2.0f * PI * i / 48;
        glVertex2f(sx + 0.35f * cosf(a), sy + 0.35f * sinf(a));
    }
    glEnd();
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    col4(1.0f, 0.92f, 0.15f, 0.9f); fillCircle(sx, sy, 0.11f, 40);
    col4(1.0f, 0.98f, 0.85f, 1.0f); fillCircle(sx, sy, 0.07f, 36);
}

void drawMoonAndStars()
{
    col(1.0f, 1.0f, 1.0f);
    float sX[14] = {-4.5f,-3.8f,-2.1f,-0.9f, 0.4f, 1.2f, 2.5f, 3.1f, 4.0f,-0.1f, 2.1f,-3.2f,-1.5f, 0.9f};
    float sY[14] = { 0.90f, 0.85f, 0.78f, 0.82f, 0.88f, 0.72f, 0.78f, 0.85f, 0.90f, 0.90f, 0.95f, 0.88f, 0.94f, 0.79f};
    glPointSize(1.8f);
    glBegin(GL_POINTS);
    for(int i = 0; i < 14; i++) glVertex2f(sX[i], sY[i]);
    glEnd();
    glPointSize(2.0f);
    col(0.96f, 0.96f, 0.86f); fillCircle(3.6f, 0.82f, 0.085f, 28);
    col(0.04f, 0.08f, 0.20f); fillCircle(3.6f - 0.026f, 0.82f, 0.085f * 0.78f, 28);
}

void drawCloudShape(float cx, float cy, float sc, int type)
{
    if(type == 0)
    {
        fillCircle(cx, cy, 0.090f*sc, 24);
        fillCircle(cx+0.11f*sc, cy+0.03f*sc, 0.070f*sc, 20);
        fillCircle(cx-0.11f*sc, cy+0.02f*sc, 0.075f*sc, 20);
        fillCircle(cx+0.20f*sc, cy-0.01f*sc, 0.050f*sc, 16);
        fillCircle(cx-0.20f*sc, cy-0.02f*sc, 0.045f*sc, 16);
        fillCircle(cx+0.04f*sc, cy+0.07f*sc, 0.065f*sc, 20);
        fillCircle(cx-0.05f*sc, cy+0.08f*sc, 0.060f*sc, 20);
        rect(cx-0.20f*sc, cy-0.04f*sc, cx+0.20f*sc, cy);
    }
    else if(type == 1)
    {
        fillCircle(cx, cy, 0.070f*sc, 20);
        fillCircle(cx-0.15f*sc, cy, 0.060f*sc, 20);
        fillCircle(cx+0.15f*sc, cy, 0.060f*sc, 20);
        fillCircle(cx-0.28f*sc, cy-0.01f*sc, 0.040f*sc, 16);
        fillCircle(cx+0.28f*sc, cy-0.01f*sc, 0.040f*sc, 16);
        fillCircle(cx-0.06f*sc, cy+0.05f*sc, 0.065f*sc, 20);
        fillCircle(cx+0.08f*sc, cy+0.04f*sc, 0.055f*sc, 20);
        rect(cx-0.28f*sc, cy-0.03f*sc, cx+0.28f*sc, cy);
    }
    else
    {
        fillCircle(cx, cy+0.04f*sc, 0.085f*sc, 24);
        fillCircle(cx-0.10f*sc, cy, 0.070f*sc, 20);
        fillCircle(cx+0.10f*sc, cy+0.02f*sc, 0.075f*sc, 20);
        fillCircle(cx-0.18f*sc, cy-0.02f*sc, 0.055f*sc, 16);
        fillCircle(cx+0.22f*sc, cy-0.02f*sc, 0.050f*sc, 16);
        fillCircle(cx, cy+0.10f*sc, 0.060f*sc, 20);
        rect(cx-0.18f*sc, cy-0.04f*sc, cx+0.22f*sc, cy);
    }
}

void drawCloud(float cx, float cy, float sc, int type)
{
    float sx = -0.018f * sc, sy = -0.018f * sc;
    col(0.82f, 0.86f, 0.90f); drawCloudShape(cx+sx, cy+sy, sc, type);
    col(1.0f,  1.0f,  1.0f);  drawCloudShape(cx,    cy,    sc, type);
    col(0.85f, 0.88f, 0.92f);
    glLineWidth(2.0f);
    if(type == 0)
    {
        glBegin(GL_LINE_STRIP);
        for(int i=18;i<=28;i++){float a=2.0f*PI*i/36.0f;glVertex2f(cx-0.09f*sc+0.025f*sc*cosf(a),cy+0.03f*sc+0.025f*sc*sinf(a));}
        glEnd();
        glBegin(GL_LINE_STRIP);
        for(int i=20;i<=28;i++){float a=2.0f*PI*i/36.0f;glVertex2f(cx+0.03f*sc+0.035f*sc*cosf(a),cy+0.01f*sc+0.035f*sc*sinf(a));}
        glEnd();
    }
    else if(type == 1)
    {
        glBegin(GL_LINE_STRIP);
        for(int i=15;i<=25;i++){float a=2.0f*PI*i/36.0f;glVertex2f(cx-0.12f*sc+0.025f*sc*cosf(a),cy+0.02f*sc+0.025f*sc*sinf(a));}
        glEnd();
    }
    else
    {
        glBegin(GL_LINE_STRIP);
        for(int i=18;i<=28;i++){float a=2.0f*PI*i/36.0f;glVertex2f(cx+0.035f*sc*cosf(a),cy+0.06f*sc+0.035f*sc*sinf(a));}
        glEnd();
    }
}

/* ================================================================
   BIRD (KINEMATIC WING FLAPPING)
================================================================ */
void drawBird(float bx, float by, float ph, float sc = 0.65f)
{
    // === [REQUIREMENT: ANIMATION] ===
    // Bird wing flapping is driven by sinf(T * flapSpd + ph),
    // creating a continuous flapping motion for each bird.
    float flapSpd = 12.0f;
    float t       = T * flapSpd + ph;
    float flapY   = sinf(t);
    float flapX   = cosf(t) * 0.5f;
    float bobY    = by + sinf(t - PI/2.0f) * 0.008f * sc;

    glPushMatrix();
    glTranslatef(bx, bobY, 0.0f);
    glScalef(sc, sc, 1.0f);

    col(0.20f, 0.20f, 0.22f);
    glBegin(GL_TRIANGLES);
    glVertex2f( 0.02f,  0.0f);
    glVertex2f(-0.04f + flapX*0.02f, 0.06f + flapY*0.08f);
    glVertex2f( 0.06f,  0.01f);
    glEnd();

    col(0.25f, 0.25f, 0.28f);
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.05f,  0.0f);
    glVertex2f(-0.13f,  0.03f);
    glVertex2f(-0.12f, -0.02f);
    glEnd();

    // === [REQUIREMENT: GRAPHICS PRIMITIVE — GL_POLYGON] ===
    // The bird body is drawn as a GL_POLYGON (ellipse approximation).
    col(0.28f, 0.28f, 0.32f);
    glBegin(GL_POLYGON);
    for(int i = 0; i <= 20; i++)
    {
        float a  = 2.0f * PI * i / 20.0f;
        float ex = 0.07f * cosf(a), ey = 0.025f * sinf(a);
        float rx = ex * 0.965f - ey * 0.258f;
        float ry = ex * 0.258f + ey * 0.965f;
        glVertex2f(rx - 0.01f, ry);
    }
    glEnd();

    fillCircle(0.06f, 0.018f, 0.02f, 12);
    col(0.0f, 0.0f, 0.0f); fillCircle(0.065f, 0.022f, 0.003f, 6);
    col(0.85f, 0.65f, 0.15f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0.07f, 0.025f); glVertex2f(0.07f, 0.012f); glVertex2f(0.10f, 0.018f);
    glEnd();

    col(0.35f, 0.35f, 0.40f);
    glBegin(GL_POLYGON);
    glVertex2f(0.04f, 0.0f);
    glVertex2f(flapX*0.04f,             0.02f + flapY*0.04f);
    glVertex2f(-0.06f + flapX*0.04f,    0.01f + flapY*0.12f);
    glVertex2f(-0.02f, 0.0f);
    glEnd();

    glPopMatrix();
}

/* ================================================================
   RIVER
================================================================ */
void drawRiver()
{
    glBegin(GL_QUADS);
    col(0.38f, 0.68f, 0.92f); glVertex2f(-6.0f, 0.32f); glVertex2f( 6.0f, 0.32f);
    col(0.18f, 0.44f, 0.72f); glVertex2f( 6.0f, 0.18f); glVertex2f(-6.0f, 0.18f);
    glEnd();

    col(0.30f, 0.55f, 0.20f);
    rect(-6.0f, 0.30f, 6.0f, 0.32f);

    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for(int i = 0; i < 5; i++)
    {
        float ry    = 0.21f + i*0.018f;
        float phase = T*0.6f + i*1.1f;
        col4(0.60f, 0.82f, 0.98f, 0.30f - i*0.04f);
        glBegin(GL_LINE_STRIP);
        for(int j = 0; j <= 40; j++)
            glVertex2f(-5.5f + j*0.28f, ry + 0.006f*sinf(phase + j*0.55f));
        glEnd();
    }

    glBegin(GL_QUADS);
    col4(0.65f, 0.85f, 1.00f, 0.10f); glVertex2f(-6.0f, 0.32f); glVertex2f( 6.0f, 0.32f);
    col4(0.20f, 0.50f, 0.80f, 0.02f); glVertex2f( 6.0f, 0.22f); glVertex2f(-6.0f, 0.22f);
    glEnd();
    glLineWidth(2.0f);
}

/* ================================================================
   GROUND & ROAD
================================================================ */
void drawGround()
{
    col(0.25f, 0.58f, 0.18f); rect(-6.0f, -0.60f, 6.0f, 0.15f);
    col(0.22f, 0.52f, 0.16f); rect(-6.0f, -0.60f, 6.0f, -0.10f);
    col(0.72f, 0.60f, 0.38f); rect(-6.0f,  0.15f, 6.0f,  0.18f);
    col(0.55f, 0.42f, 0.22f); glLineWidth(1.5f); ln(-6.0f, 0.18f, 6.0f, 0.18f); glLineWidth(2.0f);
    col(0.50f, 0.39f, 0.22f); rect(-6.0f, -0.17f, 6.0f, -0.07f);
    col(0.45f, 0.34f, 0.18f); rect(-6.0f, -0.14f, 6.0f, -0.10f);
    col(0.40f, 0.30f, 0.12f);
    for(int i = -10; i <= 10; i++)
    {
        float lx = (float)i * 1.10f + fmodf(T*0.07f, 1.10f);
        if(lx > -5.8f && lx < 5.8f)
            rect(lx, -0.121f, lx+0.45f, -0.119f);
    }
    col4(0.30f, 0.20f, 0.08f, 0.65f); glLineWidth(1.5f);
    ln(-6.0f, -0.07f, 6.0f, -0.07f);
    ln(-6.0f, -0.17f, 6.0f, -0.17f);
    glLineWidth(2.0f);

    glBegin(GL_QUADS);
    col4(0.0f, 0.0f, 0.0f, 0.0f);  glVertex2f(-6.0f,  0.0f);  glVertex2f( 6.0f,  0.0f);
    col4(0.2f, 0.1f, 0.0f, 0.28f); glVertex2f( 6.0f, -0.55f); glVertex2f(-6.0f, -0.55f);
    glEnd();

    col(0.18f, 0.50f, 0.14f); glLineWidth(1.2f);
    static const float gsx[28] = {-4.9f,-4.5f,-4.1f,-3.8f,-3.4f,-3.1f,-2.8f,-2.4f,
                                    2.0f, 2.3f, 2.6f, 3.0f, 3.3f, 3.7f, 4.0f, 4.4f,
                                   -4.7f,-4.2f,-3.6f,-3.2f,-2.6f, 2.1f, 2.8f, 3.5f,
                                    4.2f,-2.2f,-1.7f,-1.5f};
    static const float gsy[28] = {-0.42f,-0.35f,-0.48f,-0.30f,-0.52f,-0.22f,-0.46f,-0.38f,
                                   -0.44f,-0.28f,-0.50f,-0.36f,-0.20f,-0.45f,-0.32f,-0.55f,
                                   -0.18f,-0.56f,-0.25f,-0.42f,-0.10f,-0.18f,-0.38f,-0.12f,
                                   -0.48f,-0.20f,-0.34f,-0.50f};
    glBegin(GL_LINES);
    for(int i = 0; i < 28; i++)
    {
        float hh = 0.022f + 0.010f*sinf(gsx[i]*4.1f + gsy[i]*3.3f);
        glVertex2f(gsx[i], gsy[i]); glVertex2f(gsx[i]-0.006f, gsy[i]+hh);
        glVertex2f(gsx[i], gsy[i]); glVertex2f(gsx[i]+0.006f, gsy[i]+hh*0.85f);
    }
    glEnd();
    glLineWidth(2.0f);

    col(0.20f, 0.55f, 0.16f); glPointSize(2.0f);
    static const float gdx[20] = {-4.6f,-4.0f,-3.5f,-3.0f,-2.5f, 2.2f, 2.7f, 3.2f, 3.8f, 4.3f,
                                   -4.3f,-3.8f,-2.9f,-2.3f, 2.4f, 3.0f, 3.6f, 4.1f,-4.8f, 4.6f};
    static const float gdy[20] = {-0.25f,-0.40f,-0.18f,-0.38f,-0.55f,-0.22f,-0.46f,-0.30f,-0.52f,-0.40f,
                                   -0.10f,-0.28f,-0.44f,-0.15f,-0.38f,-0.48f,-0.20f,-0.34f,-0.50f,-0.16f};
    glBegin(GL_POINTS);
    for(int i = 0; i < 20; i++) glVertex2f(gdx[i], gdy[i]);
    glEnd();
    glPointSize(1.0f);

    col(0.15f,0.52f,0.14f); fillCircle(-4.65f,-0.19f,0.038f,16);
    col(0.18f,0.58f,0.16f); fillCircle(-4.55f,-0.20f,0.030f,14);
    col(0.12f,0.48f,0.12f); fillCircle(-4.72f,-0.21f,0.025f,12);
    col(0.16f,0.54f,0.15f); fillCircle(-3.30f,-0.36f,0.042f,16);
    col(0.20f,0.60f,0.18f); fillCircle(-3.22f,-0.37f,0.032f,14);
    col(0.14f,0.50f,0.13f); fillCircle(-2.50f,-0.16f,0.036f,16);
    col(0.18f,0.56f,0.16f); fillCircle(-2.42f,-0.17f,0.028f,14);
    col(0.15f,0.52f,0.14f); fillCircle( 2.30f,-0.22f,0.040f,16);
    col(0.19f,0.58f,0.17f); fillCircle( 2.40f,-0.23f,0.030f,14);
    col(0.13f,0.48f,0.12f); fillCircle( 3.50f,-0.42f,0.038f,16);
    col(0.17f,0.54f,0.15f); fillCircle( 3.60f,-0.43f,0.028f,14);
    col(0.16f,0.52f,0.14f); fillCircle( 4.50f,-0.18f,0.044f,16);
    col(0.20f,0.60f,0.18f); fillCircle( 4.60f,-0.19f,0.033f,14);
    col(0.12f,0.46f,0.12f); fillCircle( 4.42f,-0.20f,0.024f,12);
    col(0.14f,0.50f,0.13f); fillCircle(-1.20f,-0.28f,0.032f,14);
    col(0.18f,0.56f,0.16f); fillCircle(-1.10f,-0.29f,0.024f,12);
    col(0.15f,0.52f,0.14f); fillCircle( 0.90f,-0.32f,0.030f,14);
    col(0.19f,0.58f,0.17f); fillCircle( 1.05f,-0.31f,0.022f,12);
    col(0.13f,0.48f,0.12f); fillCircle(-0.20f,-0.44f,0.028f,14);
    col(0.17f,0.54f,0.15f); fillCircle( 0.25f,-0.46f,0.025f,12);
    col(0.16f,0.52f,0.14f); fillCircle( 1.80f,-0.38f,0.030f,14);
    col(0.20f,0.58f,0.18f); fillCircle(-2.80f,-0.42f,0.026f,12);
    col(0.14f,0.50f,0.13f); fillCircle( 0.55f,-0.22f,0.022f,12);
    col(0.18f,0.56f,0.16f); fillCircle(-1.55f,-0.50f,0.028f,14);
    col(0.15f,0.52f,0.14f); fillCircle( 2.95f,-0.18f,0.026f,12);
    col(0.13f,0.48f,0.12f); fillCircle(-0.65f,-0.36f,0.030f,14);
    col(0.17f,0.54f,0.15f); fillCircle( 1.42f,-0.24f,0.024f,12);
    col(0.16f,0.52f,0.14f); fillCircle(-1.90f,-0.48f,0.028f,14);
}

/* ================================================================
   BOATS IN RIVER
================================================================ */
void drawBoatInRiver(float bx, float by, float sc = 0.75f)
{
    col(0.48f, 0.28f, 0.09f);
    glBegin(GL_POLYGON);
    glVertex2f(bx-0.075f*sc, by+0.008f*sc); glVertex2f(bx+0.075f*sc, by+0.008f*sc);
    glVertex2f(bx+0.055f*sc, by-0.008f*sc); glVertex2f(bx,           by-0.016f*sc);
    glVertex2f(bx-0.055f*sc, by-0.008f*sc);
    glEnd();
    col(0.32f, 0.16f, 0.05f); ln(bx-0.075f*sc, by+0.008f*sc, bx+0.075f*sc, by+0.008f*sc);
    col(0.38f, 0.24f, 0.07f); ln(bx-0.008f*sc, by+0.008f*sc, bx-0.008f*sc, by+0.050f*sc);
    float flapA = sinf(T*4.5f) * 0.010f;
    col(0.85f, 0.14f, 0.12f);
    tri(bx-0.008f*sc, by+0.050f*sc, bx+0.030f*sc+flapA, by+0.042f*sc, bx-0.008f*sc, by+0.030f*sc);
    col(0.20f, 0.12f, 0.05f);
    fillCircle(bx+0.020f*sc, by+0.022f*sc, 0.008f*sc, 10);
    rect(bx+0.014f*sc, by+0.008f*sc, bx+0.026f*sc, by+0.020f*sc);
}

/* ================================================================
   BACKGROUND HOUSES
================================================================ */
void drawBackgroundHouse(float hx, float hy, float sc,
                         float wr, float wg, float wb,
                         float rr, float rg, float rb)
{
    col(wr*0.75f, wg*0.75f, wb*0.75f); rect(hx-0.18f*sc, hy, hx+0.18f*sc, hy+0.22f*sc);
    col(rr*0.72f, rg*0.72f, rb*0.72f); tri(hx-0.20f*sc, hy+0.22f*sc, hx+0.20f*sc, hy+0.22f*sc, hx, hy+0.36f*sc);
    col(0.70f, 0.82f, 0.92f); rect(hx-0.06f*sc, hy+0.08f*sc, hx+0.06f*sc, hy+0.16f*sc);
    col(0.35f, 0.22f, 0.08f);
    ln(hx, hy+0.08f*sc, hx, hy+0.16f*sc);
    ln(hx-0.06f*sc, hy+0.12f*sc, hx+0.06f*sc, hy+0.12f*sc);
    col(0.40f, 0.26f, 0.09f); rect(hx-0.04f*sc, hy, hx+0.04f*sc, hy+0.10f*sc);
}

/* ================================================================
   TREES
================================================================ */
void drawTree(float tx, float ty, float sc)
{
    float sw = sinf(treeSway) * 0.018f * sc;
    col(0.40f, 0.24f, 0.07f);
    glBegin(GL_QUADS);
    glVertex2f(tx-0.032f*sc, ty);      glVertex2f(tx+0.032f*sc, ty);
    glVertex2f(tx+0.024f*sc+sw, ty+0.30f*sc); glVertex2f(tx-0.024f*sc+sw, ty+0.30f*sc);
    glEnd();
    col(0.10f, 0.44f, 0.12f); fillCircle(tx+sw,       ty+0.36f*sc, 0.155f*sc, 32);
    col(0.14f, 0.55f, 0.16f); fillCircle(tx+sw*0.7f,  ty+0.45f*sc, 0.120f*sc, 28);
    col(0.18f, 0.66f, 0.20f); fillCircle(tx+sw*0.4f,  ty+0.52f*sc, 0.088f*sc, 24);
}

void drawPalmTree(float tx, float ty, float sc)
{
    float sw = sinf(treeSway) * 0.012f * sc;
    col(0.55f, 0.35f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(tx-0.018f*sc, ty);      glVertex2f(tx+0.018f*sc, ty);
    glVertex2f(tx+0.030f*sc+sw, ty+0.45f*sc); glVertex2f(tx-0.008f*sc+sw, ty+0.45f*sc);
    glEnd();
    col(0.45f, 0.28f, 0.09f);
    for(int i = 1; i < 8; i++)
    {
        float ry = ty + i*(0.45f*sc/8.0f);
        float rx = tx + sw*(float)i/8.0f;
        rect(rx-0.020f*sc, ry, rx+0.020f*sc, ry+0.012f*sc);
    }
    float top_x = tx + sw, top_y = ty + 0.45f*sc;
    static const float fAngles[8] = {-0.4f, 0.2f, 0.7f, 1.1f, 1.6f, 2.1f, 2.6f, 3.0f};
    col(0.18f, 0.58f, 0.14f);
    for(int f = 0; f < 8; f++)
    {
        float a   = fAngles[f] + sw*0.5f;
        float len = 0.22f*sc;
        float ex  = top_x + len*cosf(a), ey = top_y + len*sinf(a)*0.6f;
        glLineWidth(2.5f);
        ln(top_x, top_y, ex, ey);
        col(0.20f, 0.65f, 0.16f);
        for(int k = 2; k < 6; k++)
        {
            float t2 = (float)k/6.0f;
            float mx = top_x + t2*(ex-top_x), my = top_y + t2*(ey-top_y);
            float perp = 0.055f*sc*(1.0f-t2);
            ln(mx, my, mx-perp*sinf(a), my+perp*cosf(a));
            ln(mx, my, mx+perp*sinf(a), my-perp*cosf(a));
        }
        col(0.18f, 0.58f, 0.14f);
    }
    glLineWidth(2.0f);
    col(0.60f, 0.40f, 0.10f);
    fillCircle(top_x-0.025f*sc, top_y-0.020f*sc, 0.022f*sc, 12);
    fillCircle(top_x+0.018f*sc, top_y-0.015f*sc, 0.018f*sc, 12);
}

/* ================================================================
   BAMBOO FENCE
   Horizontal rails: drawn with the Bresenham Line Algorithm.
   Vertical posts:   drawn with standard rect() primitives.
================================================================ */
void drawBambooFence(float fx, float fy, float fw)
{
    // === [REQUIREMENT: ALGORITHM 2 — BRESENHAM LINE ALGORITHM] ===
    // The two horizontal bamboo rails are rasterised using
    // drawLineBresenham() which implements Bresenham's algorithm.
    col(0.62f, 0.46f, 0.20f);
    glPointSize(2.0f);
    drawLineBresenham(fx, fy+0.075f, fx+fw, fy+0.075f);
    drawLineBresenham(fx, fy+0.038f, fx+fw, fy+0.038f);
    glPointSize(1.0f);

    int posts = (int)(fw / 0.055f) + 1;
    for(int i = 0; i <= posts; i++)
    {
        float px2 = fx + i*(fw/posts);
        col(0.58f, 0.42f, 0.18f);
        rect(px2-0.007f, fy, px2+0.007f, fy+0.090f);
    }
}

/* ================================================================
   ANIMALS — COW & GOAT
================================================================ */
void drawCow(float cx, float cy, float sc = 1.30f)
{
    col(0.88f,0.84f,0.78f); fillEllipse(cx, cy+0.062f*sc, 0.107f*sc, 0.049f*sc, 28);
    col(0.86f,0.82f,0.76f);
    glBegin(GL_QUADS);
    glVertex2f(cx+0.078f*sc,cy+0.075f*sc); glVertex2f(cx+0.102f*sc,cy+0.075f*sc);
    glVertex2f(cx+0.107f*sc,cy+0.104f*sc); glVertex2f(cx+0.062f*sc,cy+0.104f*sc);
    glEnd();
    col(0.88f,0.84f,0.78f); fillEllipse(cx+0.117f*sc, cy+0.112f*sc, 0.044f*sc, 0.036f*sc, 24);
    col(0.82f,0.72f,0.68f); fillEllipse(cx+0.148f*sc, cy+0.096f*sc, 0.023f*sc, 0.018f*sc, 16);
    col(0.50f,0.35f,0.30f);
    fillCircle(cx+0.156f*sc, cy+0.099f*sc, 0.005f*sc, 10);
    fillCircle(cx+0.140f*sc, cy+0.094f*sc, 0.005f*sc, 10);
    col(0.06f,0.04f,0.04f); fillCircle(cx+0.109f*sc, cy+0.117f*sc, 0.008f*sc, 12);
    col(0.78f,0.72f,0.52f);
    tri(cx+0.094f*sc,cy+0.130f*sc, cx+0.108f*sc,cy+0.130f*sc, cx+0.088f*sc,cy+0.159f*sc);
    tri(cx+0.114f*sc,cy+0.130f*sc, cx+0.128f*sc,cy+0.130f*sc, cx+0.133f*sc,cy+0.156f*sc);
    col(0.85f,0.78f,0.72f);
    tri(cx+0.088f*sc,cy+0.122f*sc, cx+0.102f*sc,cy+0.122f*sc, cx+0.072f*sc,cy+0.146f*sc);
    col(0.18f,0.14f,0.12f);
    fillEllipse(cx-0.026f*sc, cy+0.071f*sc, 0.036f*sc, 0.023f*sc, 20);
    fillEllipse(cx+0.052f*sc, cy+0.062f*sc, 0.023f*sc, 0.016f*sc, 16);
    col(0.92f,0.78f,0.76f); fillEllipse(cx-0.013f*sc, cy+0.023f*sc, 0.031f*sc, 0.018f*sc, 16);
    col(0.82f,0.78f,0.72f); glLineWidth(5.0f);
    ln(cx-0.072f*sc,cy+0.026f*sc, cx-0.078f*sc,cy-0.023f*sc);
    ln(cx-0.033f*sc,cy+0.026f*sc, cx-0.036f*sc,cy-0.023f*sc);
    ln(cx+0.033f*sc,cy+0.026f*sc, cx+0.036f*sc,cy-0.023f*sc);
    ln(cx+0.072f*sc,cy+0.026f*sc, cx+0.078f*sc,cy-0.023f*sc);
    glLineWidth(2.0f);
    col(0.22f,0.16f,0.08f);
    fillEllipse(cx-0.078f*sc,cy-0.023f*sc,0.013f*sc,0.008f*sc,12);
    fillEllipse(cx-0.036f*sc,cy-0.023f*sc,0.013f*sc,0.008f*sc,12);
    fillEllipse(cx+0.036f*sc,cy-0.023f*sc,0.013f*sc,0.008f*sc,12);
    fillEllipse(cx+0.078f*sc,cy-0.023f*sc,0.013f*sc,0.008f*sc,12);
    float tw = sinf(T*3.0f) * 0.018f;
    col(0.72f,0.68f,0.62f); glLineWidth(1.8f);
    ln(cx-0.107f*sc, cy+0.072f*sc, cx-0.137f*sc, cy+0.047f*sc+tw);
    glLineWidth(2.0f);
    col(0.68f,0.60f,0.52f); fillCircle(cx-0.137f*sc, cy+0.047f*sc+tw, 0.016f*sc, 16);
    col(0.55f,0.38f,0.14f); glLineWidth(1.8f);
    ln(cx+0.117f*sc, cy+0.086f*sc, cx+0.234f*sc, cy-0.023f*sc);
    glLineWidth(2.0f);
    col(0.42f,0.26f,0.08f); rect(cx+0.232f*sc, cy-0.036f*sc, cx+0.245f*sc, cy-0.000f*sc);
}

void drawGoat(float gx, float gy, int dir, int state, float sc = 1.30f)
{
    float sd = (float)dir;
    float wk = (state == 0) ? sinf(T*5.5f) * 0.013f : 0.0f;
    col(0.88f,0.86f,0.82f); fillEllipse(gx, gy+0.034f*sc, 0.060f*sc, 0.029f*sc, 24);
    col(0.85f,0.83f,0.79f);
    glBegin(GL_QUADS);
    glVertex2f(gx+0.039f*sd*sc,gy+0.036f*sc); glVertex2f(gx+0.057f*sd*sc,gy+0.036f*sc);
    glVertex2f(gx+0.062f*sd*sc,gy+0.057f*sc); glVertex2f(gx+0.029f*sd*sc,gy+0.057f*sc);
    glEnd();
    col(0.88f,0.86f,0.82f); fillEllipse(gx+0.070f*sd*sc, gy+0.062f*sc, 0.026f*sc, 0.021f*sc, 20);
    col(0.82f,0.78f,0.74f); fillEllipse(gx+0.088f*sd*sc, gy+0.055f*sc, 0.016f*sc, 0.012f*sc, 14);
    col(0.55f,0.40f,0.35f); fillCircle(gx+0.094f*sd*sc, gy+0.056f*sc, 0.004f*sc, 10);
    col(0.85f,0.80f,0.76f);
    tri(gx+0.049f*sd*sc,gy+0.075f*sc, gx+0.062f*sd*sc,gy+0.075f*sc, gx+0.036f*sd*sc,gy+0.096f*sc);
    col(0.75f,0.70f,0.56f);
    tri(gx+0.052f*sd*sc,gy+0.078f*sc, gx+0.061f*sd*sc,gy+0.078f*sc, gx+0.044f*sd*sc,gy+0.101f*sc);
    col(0.78f,0.74f,0.70f); glLineWidth(1.5f);
    ln(gx+0.088f*sd*sc, gy+0.049f*sc, gx+0.086f*sd*sc, gy+0.029f*sc);
    glLineWidth(2.0f);
    col(0.08f,0.06f,0.04f); fillCircle(gx+0.078f*sd*sc, gy+0.065f*sc, 0.005f*sc, 12);
    col(0.82f,0.78f,0.72f); glLineWidth(4.0f);
    if(state == 0)
    {
        ln(gx-0.031f*sc,gy+0.013f*sc, gx-0.031f*sc+wk, gy-0.021f*sc);
        ln(gx-0.010f*sc,gy+0.013f*sc, gx-0.010f*sc-wk, gy-0.021f*sc);
        ln(gx+0.010f*sc,gy+0.013f*sc, gx+0.010f*sc+wk, gy-0.021f*sc);
        ln(gx+0.031f*sc,gy+0.013f*sc, gx+0.031f*sc-wk, gy-0.021f*sc);
    }
    else
    {
        ln(gx-0.031f*sc,gy+0.013f*sc, gx-0.042f*sc, gy-0.013f*sc);
        ln(gx-0.010f*sc,gy+0.013f*sc, gx-0.021f*sc, gy-0.013f*sc);
        ln(gx+0.010f*sc,gy+0.013f*sc, gx+0.010f*sc, gy-0.021f*sc);
        ln(gx+0.031f*sc,gy+0.013f*sc, gx+0.031f*sc, gy-0.021f*sc);
    }
    glLineWidth(2.0f);
    col(0.28f,0.20f,0.10f);
    fillEllipse(gx-0.031f*sc+(state?-0.010f: wk), gy-0.021f*sc, 0.009f*sc, 0.005f*sc, 10);
    fillEllipse(gx-0.010f*sc+(state?-0.010f:-wk), gy-0.021f*sc, 0.009f*sc, 0.005f*sc, 10);
    fillEllipse(gx+0.010f*sc+(state?0.0f:   wk),  gy-0.021f*sc, 0.009f*sc, 0.005f*sc, 10);
    fillEllipse(gx+0.031f*sc+(state?0.0f:  -wk),  gy-0.021f*sc, 0.009f*sc, 0.005f*sc, 10);
    float tw2 = sinf(T*5.0f) * 0.016f;
    col(0.90f,0.88f,0.84f);
    ln(gx-0.055f*sd*sc, gy+0.039f*sc, gx-0.075f*sd*sc, gy+0.065f*sc+tw2);
    fillCircle(gx-0.075f*sd*sc, gy+0.065f*sc+tw2, 0.013f*sc, 14);
}

/* ================================================================
   STANDALONE SIGNBOARD POSTS
================================================================ */
void drawStandaloneSignboard(float cx, float cy)
{
    col(0.3f, 0.15f, 0.05f);
    rect(cx-0.22f, cy-0.05f, cx-0.18f, cy+0.18f);
    rect(cx+0.18f, cy-0.05f, cx+0.22f, cy+0.18f);
    drawSignboard(cx, cy+0.05f, 0.30f, 0.10f,
                  0.85f, 0.15f, 0.15f, "GORUR HUT",
                  1.0f, 1.0f, 0.8f, 0.0006f);
}

/* ================================================================
   CUSTOMER (BACK VIEW)
================================================================ */
void drawCustomerBackView(float px, float py,
                          float sr, float sg, float sb,
                          float cr, float cg, float cb,
                          float hs, int pose)
{
    col(0.20f,0.14f,0.06f); glLineWidth(3.5f*hs);
    ln(px-0.010f*hs, py+0.038f*hs, px-0.010f*hs, py);
    ln(px+0.010f*hs, py+0.038f*hs, px+0.010f*hs, py);
    glLineWidth(2.0f);
    col(0.18f,0.12f,0.05f);
    fillEllipse(px-0.010f*hs, py, 0.008f*hs, 0.004f*hs, 10);
    fillEllipse(px+0.010f*hs, py, 0.008f*hs, 0.004f*hs, 10);
    col(cr, cg, cb); rect(px-0.026f*hs, py+0.038f*hs, px+0.026f*hs, py+0.125f*hs);
    col(cr*0.8f, cg*0.8f, cb*0.8f); rect(px-0.026f*hs, py+0.038f*hs, px-0.015f*hs, py+0.125f*hs);
    col(sr, sg, sb); rect(px-0.030f*hs, py+0.120f*hs, px+0.030f*hs, py+0.185f*hs);
    if(pose == 0)
    {
        col(sr, sg, sb); glLineWidth(4.0f*hs);
        ln(px-0.025f*hs, py+0.180f*hs, px-0.035f*hs, py+0.100f*hs);
        ln(px+0.025f*hs, py+0.180f*hs, px+0.035f*hs, py+0.100f*hs);
    }
    else
    {
        col(sr, sg, sb); glLineWidth(4.0f*hs);
        ln(px-0.025f*hs, py+0.180f*hs, px-0.035f*hs, py+0.100f*hs);
        ln(px+0.025f*hs, py+0.180f*hs, px+0.045f*hs, py+0.200f*hs);
        col(0.20f,0.14f,0.06f); fillCircle(px+0.045f*hs, py+0.200f*hs, 0.006f*hs, 10);
    }
    glLineWidth(2.0f);
    col(0.20f,0.14f,0.06f); rect(px-0.008f*hs, py+0.180f*hs, px+0.008f*hs, py+0.195f*hs);
    col(0.08f,0.06f,0.04f);
    fillCircle(px, py+0.210f*hs, 0.026f*hs, 20);
    rect(px-0.022f*hs, py+0.190f*hs, px+0.022f*hs, py+0.210f*hs);
}

/* ================================================================
   GORUR HUT — CATTLE MARKET ENCLOSURE
================================================================ */
void drawGorurHut(float zx, float zy)
{
    float hw = 2.1f, hh = 0.18f;
    col(0.20f, 0.50f, 0.14f); rect(zx-hw, zy-hh, zx+hw-0.5f, zy+hh);
    col(0.25f, 0.58f, 0.18f); rect(zx-hw+0.05f, zy-hh+0.05f, zx+hw-0.55f, zy+hh-0.05f);
    drawBambooFence(zx-hw, zy+hh, hw*2.0f-0.5f);

    float cowX[] = {zx-1.5f, zx-0.8f, zx-0.1f, zx+0.6f};
    for(int i = 0; i < 4; i++)
    {
        float bowlX = cowX[i]+0.25f, bowlY = zy+0.05f+0.08f;
        col(0.5f,0.3f,0.15f);  fillEllipse(bowlX, bowlY,        0.06f, 0.030f, 16);
        col(0.3f,0.15f,0.05f); fillEllipse(bowlX, bowlY+0.008f, 0.05f, 0.020f, 16);
        col(0.6f,0.8f,0.2f);   fillEllipse(bowlX, bowlY+0.012f, 0.04f, 0.015f, 16);
    }

    float cowY[] = {zy+0.05f, zy+0.06f, zy+0.02f, zy+0.04f};
    for(int i = 0; i < 4; i++)
    {
        drawShadow(cowX[i], cowY[i]-0.03f, 0.16f, 0.020f);
        drawCow(cowX[i], cowY[i], 1.40f + i*0.02f);
    }

    drawShadow(goatX[0], zy-0.08f, 0.090f, 0.014f);
    drawGoat(goatX[0], zy-0.06f, goatDir2[0], goatState2[0], 1.42f);
    drawShadow(goatX[1], zy-0.12f, 0.090f, 0.014f);
    drawGoat(goatX[1], zy-0.10f, goatDir2[1], goatState2[1], 1.45f);

    drawCustomerBackView(zx-1.7f, zy-0.03f, 0.2f,0.8f,0.3f, 0.8f,0.8f,0.8f, 1.15f, 1);
    drawCustomerBackView(zx-1.0f, zy-0.06f, 0.8f,0.2f,0.2f, 0.2f,0.2f,0.2f, 1.2f,  0);
    drawCustomerBackView(zx-0.4f, zy-0.04f, 0.9f,0.8f,0.1f, 0.2f,0.2f,0.5f, 1.25f, 0);
    drawCustomerBackView(zx+0.8f, zy-0.02f, 0.2f,0.6f,0.8f, 0.8f,0.8f,0.8f, 1.2f,  1);
}

/* ================================================================
   WELL
================================================================ */
void drawWell()
{
    float wx = 4.10f, wy = -0.18f;
    col(0.60f,0.42f,0.18f); fillEllipse(wx, wy, 0.080f, 0.032f, 20);
    col(0.48f,0.32f,0.12f); rect(wx-0.080f, wy-0.095f, wx+0.080f, wy);
    col(0.38f,0.25f,0.09f); strokeCircle(wx, wy, 0.080f, 26);
    col(0.52f,0.36f,0.13f); tri(wx-0.105f, wy+0.004f, wx+0.105f, wy+0.004f, wx, wy+0.110f);
    col(0.58f,0.44f,0.16f); ln(wx, wy+0.065f, wx, wy);
    col(0.52f,0.52f,0.58f); rect(wx-0.022f, wy-0.038f, wx+0.022f, wy-0.005f);
}

/* ================================================================
   SHOP BASE (shared renderer for all shop types)
================================================================ */
void drawShopBase(float x, float y,
                  float hw, float h,
                  float wr, float wg, float wb,
                  float rr, float rg, float rb,
                  const std::string& name,
                  float nr, float ng, float nb,
                  int roofType = 0,
                  float depth  = 0.06f)
{
    float x1 = x - hw, x2 = x + hw;
    float y1 = y, y2 = y + h;
    float roofBot = y2, roofTop = y2 + 0.035f, overhang = 0.06f;

    col4(0.10f,0.06f,0.00f,0.30f);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    fillEllipse(x, y, hw+0.08f, 0.022f, 28);

    col(wr*0.80f,wg*0.80f,wb*0.80f); rect(x1, y1, x2, y2);

    col(wr*0.65f,wg*0.65f,wb*0.65f);
    glBegin(GL_QUADS);
    glVertex2f(x1,y1); glVertex2f(x1-depth,y1-depth*0.4f);
    glVertex2f(x1-depth,y2-depth*0.4f); glVertex2f(x1,y2);
    glEnd();

    col(wr*0.70f,wg*0.70f,wb*0.70f);
    glBegin(GL_QUADS);
    glVertex2f(x2,y1); glVertex2f(x2+depth,y1-depth*0.4f);
    glVertex2f(x2+depth,y2-depth*0.4f); glVertex2f(x2,y2);
    glEnd();

    col(0.35f,0.20f,0.05f);
    rect(x1-0.008f,y1,x1+0.008f,y2+0.036f);
    rect(x2-0.008f,y1,x2+0.008f,y2+0.036f);
    col(0.25f,0.15f,0.03f);
    ln(x1,y1,x1,y2+0.036f); ln(x2,y1,x2,y2+0.036f);

    float shelfY[3] = {y1+h*0.60f, y1+h*0.75f, y1+h*0.88f};
    col(0.42f,0.26f,0.08f);
    for(int s = 0; s < 3; s++) rect(x1+0.018f, shelfY[s], x2-0.018f, shelfY[s]+0.012f);

    static const float shelfCols[6][3] = {
        {0.82f,0.18f,0.10f},{0.18f,0.42f,0.82f},{0.88f,0.78f,0.12f},
        {0.20f,0.65f,0.22f},{0.78f,0.28f,0.72f},{0.92f,0.50f,0.10f}};
    for(int s = 0; s < 2; s++)
        for(int i = 0; i < 6; i++)
        {
            float gx = x1+0.022f+i*(2.0f*hw-0.044f)/6.0f;
            col(shelfCols[i][0],shelfCols[i][1],shelfCols[i][2]);
            rect(gx,shelfY[s]+0.013f,gx+(2.0f*hw-0.044f)/6.0f-0.006f,shelfY[s]+0.030f);
        }

    col(0.55f,0.72f,0.85f);
    for(int i = 0; i < 5; i++)
    {
        float jx = x1+0.028f+i*(2.0f*hw-0.056f)/5.0f;
        fillEllipse(jx, shelfY[2]+0.022f, 0.014f, 0.018f, 14);
        fillEllipse(jx, shelfY[2]+0.034f, 0.008f, 0.006f, 10);
    }

    col(0.52f,0.32f,0.10f); rect(x1+0.015f, y1+h*0.20f, x2-0.015f, y1+h*0.42f);
    col(0.62f,0.42f,0.16f); rect(x1+0.010f, y1+h*0.42f-0.012f, x2-0.010f, y1+h*0.42f+0.008f);
    col(0.42f,0.24f,0.07f);
    for(int i = 0; i <= 4; i++)
    {
        float lx = x1+0.015f+i*(2.0f*hw-0.030f)/4.0f;
        ln(lx, y1+h*0.20f, lx, y1+h*0.42f);
    }
    col(0.48f,0.30f,0.10f); rect(x-0.032f,y1,x+0.032f,y1+0.030f);
    col(0.38f,0.22f,0.08f);
    ln(x-0.032f,y1+0.010f,x+0.032f,y1+0.010f);
    ln(x-0.032f,y1+0.020f,x+0.032f,y1+0.020f);
    ln(x,y1,x,y1+0.030f);
    col(0.35f,0.20f,0.07f); ln(x1+0.020f,y2,x2-0.020f,y2);

    float rx1 = x1-overhang, rx2 = x2+overhang;
    col(rr, rg, rb);
    if(roofType == 0)
    {
        rect(rx1, roofBot, rx2, roofTop);
        float stripeH = (roofTop-roofBot)/8.0f;
        for(int s = 0; s < 8; s++)
        {
            float sy = roofBot + s*stripeH;
            if(s%2==0) col(rr*1.08f>1.0f?1.0f:rr*1.08f, rg*1.08f>1.0f?1.0f:rg*1.08f, rb*1.08f>1.0f?1.0f:rb*1.08f);
            else        col(rr*0.82f, rg*0.82f, rb*0.82f);
            rect(rx1, sy, rx2, sy+stripeH);
        }
        col(rr*0.68f,rg*0.65f,rb*0.60f); rect(rx1,roofBot-0.010f,rx2,roofBot);
        col(rr*0.58f,rg*0.55f,rb*0.45f);
        for(int i = 0; i <= 16; i++)
        {
            float fx  = rx1 + i*(rx2-rx1)/16.0f;
            float fl  = 0.014f + 0.007f*sinf(T*2.2f + i*0.8f);
            ln(fx, roofBot-0.010f, fx, roofBot-0.010f-fl);
        }
    }
    else if(roofType == 1)
    {
        float stripeW = (rx2-rx1)/24.0f;
        for(int s = 0; s < 24; s++)
        {
            float sx = rx1 + s*stripeW;
            if(s%2==0) col(rr*1.15f>1.0f?1.0f:rr*1.15f, rg*1.15f>1.0f?1.0f:rg*1.15f, rb*1.15f>1.0f?1.0f:rb*1.15f);
            else        col(rr*0.85f, rg*0.85f, rb*0.85f);
            rect(sx, roofBot-0.01f, sx+stripeW, roofTop);
        }
        col(rr*0.6f,rg*0.6f,rb*0.6f); rect(rx1,roofBot-0.01f,rx2,roofBot);
    }
    else
    {
        col(rr, rg, rb); rect(rx1, roofBot, rx2, roofTop);
        glBegin(GL_LINES);
        for(int s = 0; s < 80; s++)
        {
            float sx  = rx1 + (rx2-rx1)*((float)rand()/RAND_MAX);
            float sy1 = roofBot - 0.015f*((float)rand()/RAND_MAX);
            col(rr*0.7f, rg*0.7f, rb*0.5f);
            glVertex2f(sx, sy1);
            col(rr*1.2f>1.0f?1.0f:rr*1.2f, rg*1.2f>1.0f?1.0f:rg*1.2f, rb*0.8f);
            glVertex2f(sx-0.03f+0.06f*((float)rand()/RAND_MAX), roofTop);
        }
        glEnd();
    }

    float bw = 0.220f, bh = 0.058f;
    float bY2 = roofBot - 0.010f - bh - 0.012f;
    drawSignboard(x, bY2, bw, bh, nr, ng, nb, name, 1.0f, 1.0f, 0.85f, 0.0006f);
}

/* ================================================================
   SHOPKEEPER
================================================================ */
void drawShopkeeper(float x, float y,
                    float sr, float sg, float sb,
                    float cr, float cg, float cb,
                    int action = 0)
{
    float sy2 = y + 0.005f;
    col(0.22f,0.15f,0.07f); fillEllipse(x, sy2+0.010f, 0.042f, 0.012f, 16);
    col(cr, cg, cb); rect(x-0.030f, sy2+0.018f, x+0.030f, sy2+0.090f);
    col(sr, sg, sb); rect(x-0.012f, sy2+0.088f, x+0.012f, sy2+0.104f);
    fillCircle(x, sy2+0.120f, 0.030f, 20);
    col(0.12f,0.08f,0.04f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, sy2+0.130f);
    for(int i = 0; i <= 18; i++)
    {
        float a = PI * i / 18;
        glVertex2f(x + 0.030f*cosf(a), sy2+0.120f + 0.030f*sinf(a));
    }
    glEnd();
    col(0.10f,0.08f,0.06f);
    fillCircle(x-0.010f, sy2+0.122f, 0.005f, 10);
    fillCircle(x+0.010f, sy2+0.122f, 0.005f, 10);
    col(sr, sg, sb); glLineWidth(3.0f);
    if(action == 0)
    {
        ln(x-0.030f,sy2+0.075f,x-0.052f,sy2+0.060f);
        ln(x+0.030f,sy2+0.075f,x+0.052f,sy2+0.060f);
    }
    else if(action == 1)
    {
        ln(x-0.030f,sy2+0.075f,x-0.052f,sy2+0.060f);
        ln(x+0.030f,sy2+0.075f,x+0.052f,sy2+0.105f);
    }
    else
    {
        ln(x-0.030f,sy2+0.075f,x-0.015f,sy2+0.045f);
        ln(x+0.030f,sy2+0.075f,x+0.015f,sy2+0.045f);
    }
    glLineWidth(2.0f);
}

/* ================================================================
   INDIVIDUAL SHOP DRAW FUNCTIONS
================================================================ */
void drawFishMarket(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.62f,0.72f,0.80f, 0.78f,0.80f,0.82f, "FISH MARKET", 0.08f,0.14f,0.40f);
    float tw = y + 0.005f;
    col(0.72f,0.90f,0.98f); rect(x-0.26f, tw+0.090f, x+0.26f, tw+0.110f);
    float fishCo[3][3] = {{0.50f,0.60f,0.78f},{0.45f,0.55f,0.72f},{0.55f,0.65f,0.80f}};
    float fishX[3]     = {x-0.14f, x, x+0.14f};
    for(int i = 0; i < 3; i++)
    {
        col(fishCo[i][0],fishCo[i][1],fishCo[i][2]);
        fillEllipse(fishX[i], tw+0.100f, 0.072f, 0.016f, 20);
        tri(fishX[i]+0.072f,tw+0.100f, fishX[i]+0.098f,tw+0.114f, fishX[i]+0.098f,tw+0.086f);
        col(0.88f,0.96f,1.0f); fillCircle(fishX[i]-0.020f, tw+0.105f, 0.008f, 12);
        col(0.08f,0.06f,0.06f); fillCircle(fishX[i]-0.042f, tw+0.103f, 0.006f, 10);
    }
    col(0.42f,0.30f,0.10f); ln(x-0.24f, tw+0.185f, x+0.24f, tw+0.185f);
    for(int i = 0; i < 5; i++)
    {
        float fx = x-0.20f+i*0.100f;
        col(0.52f,0.62f,0.75f); fillEllipse(fx, tw+0.162f, 0.030f, 0.013f, 16);
        tri(fx+0.030f,tw+0.162f, fx+0.052f,tw+0.172f, fx+0.052f,tw+0.152f);
        col(0.80f,0.92f,1.0f);  fillCircle(fx-0.008f, tw+0.166f, 0.006f, 10);
        col(0.38f,0.26f,0.08f); ln(fx, tw+0.174f, fx, tw+0.185f);
    }
    col(0.92f,0.48f,0.28f);
    for(int i = 0; i < 4; i++) fillCircle(x-0.15f+i*0.100f, tw+0.128f, 0.012f, 14);
    drawShopkeeper(x+0.22f, tw+0.090f, 0.90f,0.73f,0.52f, 0.35f,0.60f,0.85f);
}

void drawKachaBazar(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.60f,0.65f,0.55f, 0.85f,0.75f,0.40f, "KACHA BAZAR", 0.12f,0.38f,0.10f, 2);
    float tw = y + 0.005f;
    col(0.75f,0.60f,0.35f); fillEllipse(x-0.18f, tw+0.08f, 0.045f, 0.025f, 16);
    col(0.15f,0.75f,0.20f);
    for(int i = 0; i < 5; i++) fillCircle(x-0.20f+i*0.01f, tw+0.095f, 0.012f, 10);
    col(0.75f,0.60f,0.35f); fillEllipse(x+0.12f, tw+0.08f, 0.045f, 0.025f, 16);
    col(0.85f,0.20f,0.20f);
    for(int i = 0; i < 4; i++) fillCircle(x+0.10f+i*0.012f, tw+0.095f, 0.010f, 10);
    col(0.42f,0.10f,0.52f); fillEllipse(x-0.08f, tw+0.108f, 0.026f, 0.018f, 16);
    col(0.94f,0.86f,0.12f);
    for(int i = 0; i < 4; i++) fillEllipse(x+0.12f+i*0.032f, tw+0.182f, 0.018f, 0.012f, 14);
    drawShopkeeper(x+0.22f, tw+0.090f, 0.88f,0.70f,0.50f, 0.25f,0.62f,0.22f, 2);
}

void drawChaDokan(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.62f,0.50f,0.32f, 0.78f,0.80f,0.82f, "CHA DOKAN", 0.52f,0.24f,0.06f);
    float tw = y + 0.005f;
    col(0.28f,0.18f,0.06f); rect(x-0.160f, tw+0.060f, x-0.076f, tw+0.102f);
    if(!isNight)
    {
        float flk = 0.85f + 0.15f*sinf(T*9.0f);
        col(1.0f*flk,0.45f*flk,0.05f);
        tri(x-0.138f,tw+0.102f, x-0.098f,tw+0.102f, x-0.118f,tw+0.102f+0.032f*flk);
        col(1.0f,0.82f*flk,0.18f);
        tri(x-0.134f,tw+0.102f, x-0.102f,tw+0.102f, x-0.118f,tw+0.102f+0.020f*flk);
    }
    col(0.35f,0.22f,0.08f); fillEllipse(x-0.118f, tw+0.102f, 0.045f, 0.020f, 16);
    col(0.42f,0.22f,0.08f);
    fillEllipse(x-0.118f, tw+0.126f, 0.042f, 0.030f, 20);
    fillEllipse(x-0.118f, tw+0.132f, 0.018f, 0.010f, 12);
    ln(x-0.076f, tw+0.126f, x-0.056f, tw+0.122f);
    for(int i = 0; i < 5; i++)
    {
        float cx2 = x+0.022f+i*0.052f;
        col(0.94f,0.94f,0.92f); rect(cx2, tw+0.092f, cx2+0.038f, tw+0.118f);
        col(0.50f,0.25f,0.08f); rect(cx2+0.003f, tw+0.094f, cx2+0.035f, tw+0.116f);
        col(0.94f,0.94f,0.92f); strokeCircle(cx2+0.038f, tw+0.106f, 0.008f, 10);
        col(0.85f,0.85f,0.85f);
        float sv = sinf(T*4.0f+i) * 0.004f;
        ln(cx2+0.010f,tw+0.118f, cx2+0.010f+sv,tw+0.138f);
        ln(cx2+0.024f,tw+0.118f, cx2+0.024f-sv,tw+0.140f);
    }
    drawShopkeeper(x-0.24f, tw+0.090f, 0.88f,0.70f,0.50f, 0.62f,0.32f,0.08f);
}

void drawModikhana(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.68f,0.62f,0.52f, 0.60f,0.65f,0.70f, "MODIKHANA", 0.52f,0.20f,0.06f, 1);
    float tw = y + 0.005f;
    col(0.70f,0.55f,0.35f); fillEllipse(x-0.18f, tw+0.04f, 0.035f, 0.040f, 16);
    col(0.65f,0.50f,0.30f); fillEllipse(x-0.12f, tw+0.03f, 0.040f, 0.035f, 16);
    col(0.75f,0.60f,0.40f); fillEllipse(x-0.15f, tw+0.06f, 0.035f, 0.035f, 16);
    col(0.88f,0.80f,0.58f); fillEllipse(x-0.26f, tw+0.082f, 0.042f, 0.050f, 20);
    col(0.80f,0.70f,0.45f); fillEllipse(x-0.18f, tw+0.080f, 0.036f, 0.042f, 18);
    float pkcol[5][3] = {{0.95f,0.12f,0.10f},{0.10f,0.50f,0.92f},{0.88f,0.82f,0.10f},{0.20f,0.72f,0.22f},{0.80f,0.30f,0.80f}};
    for(int i = 0; i < 5; i++)
    {
        float gx = x-0.08f+i*0.070f;
        col(pkcol[i][0],pkcol[i][1],pkcol[i][2]); rect(gx, tw+0.092f, gx+0.050f, tw+0.122f);
        col(1.0f,1.0f,1.0f); rect(gx+0.004f, tw+0.104f, gx+0.046f, tw+0.107f);
    }
    drawShopkeeper(x-0.22f, tw+0.090f, 0.90f,0.73f,0.52f, 0.60f,0.30f,0.12f, 2);
}

void drawMistiDokan(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.72f,0.58f,0.50f, 0.85f,0.20f,0.20f, "MISTI DOKAN", 0.72f,0.14f,0.18f, 0);
    float tw = y + 0.005f;
    col(0.4f,0.2f,0.1f); rect(x-0.18f, tw+0.08f, x-0.04f, tw+0.09f);
    col(1.0f,0.65f,0.15f);
    for(int i = 0; i < 5; i++) fillCircle(x-0.16f+i*0.025f, tw+0.095f, 0.015f, 12);
    for(int i = 0; i < 4; i++) fillCircle(x-0.145f+i*0.025f, tw+0.11f, 0.015f, 12);
    col(0.95f,0.90f,0.80f);
    for(int i = 0; i < 4; i++) fillCircle(x+0.08f+i*0.025f, tw+0.095f, 0.015f, 12);
    col(0.70f,0.35f,0.15f); fillEllipse(x+0.18f, tw+0.088f, 0.040f, 0.030f, 16);
    drawShopkeeper(x+0.22f, tw+0.090f, 0.90f,0.73f,0.52f, 0.85f,0.85f,0.85f, 1);
}

void drawPanBiriShop(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.62f,0.56f,0.48f, 0.78f,0.80f,0.82f, "PAN BIRI", 0.55f,0.08f,0.38f);
    float tw = y + 0.005f;
    for(int i = 0; i < 6; i++)
    {
        float lx = x-0.24f+i*0.090f;
        col(0.12f,0.60f,0.14f); fillEllipse(lx, tw+0.084f, 0.035f, 0.050f, 16);
        col(0.08f,0.48f,0.10f);
        ln(lx,tw+0.040f,lx,tw+0.128f);
        ln(lx-0.028f,tw+0.074f,lx+0.028f,tw+0.094f);
    }
    col(0.78f,0.68f,0.08f); rect(x+0.12f,tw+0.092f,x+0.26f,tw+0.122f);
    col(0.90f,0.12f,0.12f); rect(x+0.14f,tw+0.122f,x+0.24f,tw+0.144f);
    col(0.80f,0.08f,0.08f); rect(x+0.14f,tw+0.144f,x+0.24f,tw+0.162f);
    col(1.0f,1.0f,1.0f);    rect(x+0.14f,tw+0.130f,x+0.24f,tw+0.133f);
    col(0.95f,0.95f,0.92f); fillCircle(x+0.01f,tw+0.112f,0.022f,16);
    col(0.85f,0.85f,0.80f); fillCircle(x+0.01f,tw+0.112f,0.016f,14);
    drawShopkeeper(x-0.24f, tw+0.090f, 0.90f,0.72f,0.50f, 0.70f,0.20f,0.55f);
}

void drawMeatShop(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.68f,0.52f,0.50f, 0.78f,0.80f,0.82f, "MEAT SHOP", 0.68f,0.08f,0.08f);
    float tw = y + 0.005f;
    col(0.38f,0.24f,0.08f); ln(x-0.26f, tw+0.196f, x+0.26f, tw+0.196f);
    float meatX[4] = {x-0.18f, x-0.06f, x+0.06f, x+0.18f};
    for(int i = 0; i < 4; i++)
    {
        float mx = meatX[i];
        col(0.38f,0.24f,0.08f); ln(mx,tw+0.196f,mx,tw+0.172f);
        col(0.82f,0.22f,0.18f);
        fillEllipse(mx, tw+0.160f, 0.028f, 0.018f, 16);
        tri(mx-0.024f,tw+0.160f, mx+0.024f,tw+0.160f, mx,tw+0.144f);
        col(0.94f,0.88f,0.82f); fillEllipse(mx-0.008f, tw+0.158f, 0.008f, 0.005f, 10);
    }
    col(0.52f,0.36f,0.14f); rect(x-0.26f,tw+0.092f,x+0.26f,tw+0.118f);
    col(0.42f,0.28f,0.10f);
    for(int i = 0; i <= 5; i++) ln(x-0.26f+i*0.104f,tw+0.092f,x-0.26f+i*0.104f,tw+0.118f);
    col(0.70f,0.70f,0.72f); rect(x+0.18f,tw+0.092f,x+0.24f,tw+0.116f);
    col(0.40f,0.24f,0.08f); rect(x+0.17f,tw+0.108f,x+0.22f,tw+0.124f);
    drawShopkeeper(x-0.22f, tw+0.090f, 0.90f,0.73f,0.52f, 0.65f,0.18f,0.18f);
}

void drawGroceryStore(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.60f,0.65f,0.70f, 0.78f,0.80f,0.82f, "GROCERY", 0.18f,0.32f,0.60f);
    float tw = y + 0.005f;
    col(0.52f,0.38f,0.14f);
    rect(x-0.26f,tw+0.076f,x+0.26f,tw+0.080f);
    rect(x-0.26f,tw+0.106f,x+0.26f,tw+0.110f);
    float pkc[6][3] = {{0.95f,0.12f,0.10f},{0.10f,0.50f,0.92f},{0.88f,0.82f,0.10f},
                       {0.20f,0.72f,0.22f},{0.80f,0.30f,0.80f},{0.96f,0.55f,0.08f}};
    for(int i = 0; i < 6; i++)
    {
        float gx = x-0.24f+i*0.080f;
        col(pkc[i][0],pkc[i][1],pkc[i][2]); rect(gx,tw+0.080f,gx+0.064f,tw+0.104f);
        col(1.0f,1.0f,1.0f); rect(gx+0.003f,tw+0.090f,gx+0.061f,tw+0.093f);
    }
    col(0.70f,0.88f,0.60f);
    for(int i = 0; i < 5; i++)
    {
        float bx = x-0.20f+i*0.100f;
        fillEllipse(bx, tw+0.110f, 0.016f, 0.024f, 16);
        fillEllipse(bx, tw+0.126f, 0.008f, 0.010f, 10);
    }
    drawShopkeeper(x+0.22f, tw+0.090f, 0.90f,0.73f,0.52f, 0.20f,0.48f,0.78f);
}

void drawFarmShop(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.65f,0.60f,0.52f, 0.78f,0.80f,0.82f, "FARM SHOP", 0.50f,0.28f,0.06f);
    float tw = y + 0.005f;
    col(0.52f,0.38f,0.14f); rect(x-0.26f,tw+0.040f,x+0.26f,tw+0.125f);
    col(0.38f,0.26f,0.08f);
    for(int i = 0; i <= 8; i++) ln(x-0.26f+i*0.065f,tw+0.040f,x-0.26f+i*0.065f,tw+0.125f);
    for(int j = 0; j <= 4; j++) ln(x-0.26f,tw+0.040f+j*0.021f,x+0.26f,tw+0.040f+j*0.021f);
    for(int i = 0; i < 5; i++)
    {
        float cx = x-0.20f+i*0.100f;
        float bk = 1.0f + 0.03f*sinf(T*2.2f+i);
        col(0.95f,0.92f,0.80f); fillCircle(cx, tw+0.082f*bk, 0.018f, 16);
        col(0.90f,0.84f,0.68f); fillEllipse(cx, tw+0.062f*bk, 0.012f, 0.016f, 14);
        col(0.90f,0.18f,0.08f); tri(cx-0.005f,tw+0.082f*bk+0.018f, cx+0.005f,tw+0.082f*bk+0.018f, cx,tw+0.082f*bk+0.028f);
        col(0.92f,0.50f,0.15f); tri(cx+0.016f*bk,tw+0.076f, cx+0.024f*bk,tw+0.076f, cx+0.020f*bk,tw+0.070f);
    }
    col(0.98f,0.94f,0.82f);
    for(int i = 0; i < 7; i++) fillEllipse(x-0.22f+i*0.062f, tw+0.132f, 0.020f, 0.024f, 14);
    drawShopkeeper(x+0.22f, tw+0.090f, 0.90f,0.73f,0.52f, 0.48f,0.22f,0.52f);
}

void drawPharmacy(float x, float y)
{
    drawShopBase(x,y,0.36f,0.30f, 0.90f,0.92f,0.95f, 0.85f,0.20f,0.20f, "PHARMACY", 0.90f,0.15f,0.15f);
    float tw = y + 0.005f;
    col(0.85f,0.15f,0.15f);
    rect(x-0.06f,tw+0.18f,x+0.06f,tw+0.22f);
    rect(x-0.02f,tw+0.14f,x+0.02f,tw+0.26f);
    for(int i = 0; i < 5; i++)
    {
        float px = x-0.22f+i*0.06f;
        col(0.15f,0.70f,0.30f); rect(px,tw+0.090f,px+0.025f,tw+0.120f);
        col(1.0f,1.0f,1.0f);    rect(px+0.005f,tw+0.100f,px+0.020f,tw+0.110f);
    }
    for(int i = 0; i < 4; i++)
    {
        float bx = x+0.08f+i*0.045f;
        col(0.80f,0.40f,0.15f); fillEllipse(bx, tw+0.105f, 0.015f, 0.025f, 16);
        col(0.90f,0.90f,0.90f); rect(bx-0.015f,tw+0.090f,bx+0.015f,tw+0.110f);
    }
    drawShopkeeper(x+0.20f, tw+0.090f, 0.95f,0.95f,0.95f, 0.20f,0.50f,0.80f);
}

/* ================================================================
   SPOKE WHEEL
   Uses Midpoint Circle Algorithm for the outer rim outline.
   Uses glRotatef for physically correct spoke rotation.
================================================================ */
void drawSpokeWheel(float wx, float wy, float r, float angle,
                    float cr, float cg, float cb)
{
    col(0.15f, 0.15f, 0.15f); fillCircle(wx, wy, r, 20);
    col(cr, cg, cb);           fillCircle(wx, wy, r * 0.8f, 16);
    col(0.1f, 0.1f, 0.1f);    fillCircle(wx, wy, r * 0.2f, 10);

    // === [REQUIREMENT: ALGORITHM 1 — MIDPOINT CIRCLE ALGORITHM] ===
    // The outer rim outline of each wheel is drawn using
    // drawCircleMidpoint(), which implements the Midpoint Circle Algorithm.
    col(0.2f, 0.2f, 0.2f);
    glPointSize(2.5f);
    drawCircleMidpoint(wx, wy, r);
    glPointSize(1.0f);

    // === [REQUIREMENT: 2D TRANSFORMATION — ROTATION] ===
    // glRotatef rotates the coordinate system by the current wheel angle
    // so that the spokes physically spin as the vehicle moves.
    glLineWidth(1.5f);
    col(0.2f, 0.2f, 0.2f);
    glPushMatrix();

    // === [REQUIREMENT: 2D TRANSFORMATION — TRANSLATION] ===
    // glTranslatef moves the origin to the wheel centre so that
    // the rotation and spoke drawing are centred correctly.
    glTranslatef(wx, wy, 0.0f);
    glRotatef(angle * 180.0f / PI, 0.0f, 0.0f, 1.0f);

    glBegin(GL_LINES);
    for(int i = 0; i < 8; i++)
    {
        float a = i * PI / 4.0f;
        glVertex2f(0.0f, 0.0f);
        glVertex2f(r * 0.8f * cosf(a), r * 0.8f * sinf(a));
    }
    glEnd();
    glPopMatrix();
    glLineWidth(2.0f);
}

/* ================================================================
   VAN (BICYCLE + CARGO)
================================================================ */
void drawVan(float vx, float vy, int dir, float angle)
{
    float d = (float)dir;
    float wr = 0.06f;
    float rearX  = vx - 0.22f * d;
    float frontX = vx + 0.28f * d;

    drawShadow(vx, vy, 0.38f, 0.018f);
    drawSpokeWheel(rearX,  vy + wr, wr, angle, 0.7f, 0.7f, 0.7f);
    drawSpokeWheel(frontX, vy + wr, wr, angle, 0.7f, 0.7f, 0.7f);

    float crankX  = vx + 0.10f * d;
    float crankY  = vy + wr + 0.01f;
    float seatX   = vx + 0.02f * d;
    float seatY   = vy + 0.16f;
    float handleX = frontX - 0.02f * d;
    float handleY = vy + 0.20f;

    col(0.15f, 0.25f, 0.15f); glLineWidth(3.0f);
    ln(rearX, vy+wr, crankX, crankY);
    ln(seatX, seatY-0.02f, crankX, crankY);
    ln(crankX, crankY, frontX, vy+wr+0.04f);
    ln(frontX, vy+wr, handleX, handleY);
    glLineWidth(2.0f);

    col(0.2f, 0.2f, 0.2f); fillCircle(crankX, crankY, 0.018f, 12);
    ln(crankX, crankY+0.015f, rearX, vy+wr+0.015f);
    ln(crankX, crankY-0.015f, rearX, vy+wr-0.015f);

    col(0.55f, 0.35f, 0.15f); rect(vx-0.38f*d, vy+wr+0.04f, vx-0.02f*d, vy+wr+0.07f);
    col(0.45f, 0.25f, 0.10f); ln(vx-0.38f*d, vy+wr+0.055f, vx-0.02f*d, vy+wr+0.055f);

    col(0.70f, 0.60f, 0.45f); fillEllipse(vx-0.25f*d, vy+0.12f, 0.09f, 0.05f, 16);
    col(0.65f, 0.55f, 0.40f); fillEllipse(vx-0.15f*d, vy+0.13f, 0.08f, 0.04f, 16);
    col(0.60f, 0.50f, 0.35f); fillEllipse(vx-0.20f*d, vy+0.17f, 0.07f, 0.035f, 16);

    float hipX      = seatX, hipY = seatY + 0.01f;
    float shoulderX = hipX + 0.08f*d, shoulderY = hipY + 0.09f;
    float headX     = shoulderX + 0.02f*d, headY = shoulderY + 0.04f;

    float pedalR_X = crankX + 0.035f*cosf(angle+PI);
    float pedalR_Y = crankY + 0.035f*sinf(angle+PI);
    float kneeR_X  = hipX + (pedalR_X-hipX)*0.4f + 0.04f*d;
    float kneeR_Y  = hipY + (pedalR_Y-hipY)*0.6f + 0.01f;

    col(0.22f, 0.15f, 0.08f); glLineWidth(4.0f);
    ln(hipX, hipY, kneeR_X, kneeR_Y);
    ln(kneeR_X, kneeR_Y, pedalR_X, pedalR_Y);

    col(0.75f, 0.85f, 0.95f);
    glBegin(GL_POLYGON);
    glVertex2f(hipX-0.03f*d, hipY-0.02f); glVertex2f(hipX+0.03f*d, hipY-0.02f);
    glVertex2f(shoulderX+0.03f*d, shoulderY); glVertex2f(shoulderX-0.03f*d, shoulderY);
    glEnd();

    float pedalL_X = crankX + 0.035f*cosf(angle);
    float pedalL_Y = crankY + 0.035f*sinf(angle);
    float kneeL_X  = hipX + (pedalL_X-hipX)*0.45f + 0.045f*d;
    float kneeL_Y  = hipY + (pedalL_Y-hipY)*0.65f + 0.02f;

    col(0.28f, 0.18f, 0.10f); glLineWidth(4.5f);
    ln(kneeL_X, kneeL_Y, pedalL_X, pedalL_Y);
    col(0.2f, 0.5f, 0.3f); glLineWidth(6.0f);
    ln(hipX, hipY, kneeL_X, kneeL_Y);
    col(0.15f, 0.4f, 0.25f); glLineWidth(2.0f);
    ln(hipX, hipY-0.01f, kneeL_X-0.01f*d, kneeL_Y-0.01f);

    float elbowX = shoulderX + (handleX-shoulderX)*0.5f;
    float elbowY = shoulderY + (handleY-shoulderY)*0.5f - 0.02f;

    col(0.75f, 0.85f, 0.95f); glLineWidth(4.0f);
    ln(shoulderX, shoulderY, elbowX-0.02f*d, elbowY+0.01f);
    col(0.28f, 0.18f, 0.10f);
    ln(elbowX-0.02f*d, elbowY+0.01f, handleX, handleY);
    glLineWidth(2.0f);

    col(0.28f, 0.18f, 0.10f);
    ln(shoulderX, shoulderY, headX, headY);
    fillEllipse(headX, headY, 0.022f, 0.028f, 16);
    col(0.05f, 0.05f, 0.05f); fillCircle(headX+0.01f*d, headY+0.005f, 0.003f, 6);
    col(0.8f, 0.2f, 0.2f);
    glBegin(GL_POLYGON);
    glVertex2f(headX-0.025f*d, headY+0.010f); glVertex2f(headX+0.02f*d,  headY+0.015f);
    glVertex2f(headX+0.01f*d,  headY+0.035f); glVertex2f(headX-0.03f*d,  headY+0.025f);
    glEnd();
    tri(headX-0.02f*d, headY+0.01f, headX-0.01f*d, headY+0.01f, headX-0.04f*d, headY-0.03f);
}

/* ================================================================
   HAND CART
================================================================ */
void drawHandCart(float cx, float cy, int dir, float angle)
{
    float d  = (float)dir;
    float wx = cx - 0.12f * d;
    float wr = 0.085f;

    drawShadow(cx, cy, 0.35f, 0.015f);
    drawSpokeWheel(wx, cy+wr, wr, angle, 0.4f, 0.2f, 0.1f);

    col(0.35f, 0.20f, 0.10f); glLineWidth(4.5f);
    ln(cx-0.35f*d, cy+wr+0.08f, cx+0.15f*d, cy+wr+0.08f);
    glLineWidth(2.5f);
    float handleX = cx + 0.32f*d, handleY = cy+wr+0.04f;
    ln(cx+0.15f*d, cy+wr+0.08f, handleX, handleY);
    ln(cx-0.25f*d, cy+wr+0.08f, cx-0.28f*d, cy+wr-0.04f);

    col(0.25f, 0.40f, 0.55f); rect(cx-0.32f*d, cy+wr+0.09f, cx-0.02f*d, cy+wr+0.25f);
    col(0.70f, 0.35f, 0.20f); rect(cx-0.15f*d, cy+wr+0.09f, cx+0.12f*d, cy+wr+0.18f);
    col(0.8f, 0.8f, 0.7f); glLineWidth(1.5f);
    ln(cx-0.2f*d, cy+wr+0.08f, cx-0.2f*d, cy+wr+0.25f);
    ln(cx-0.05f*d,cy+wr+0.08f, cx-0.05f*d,cy+wr+0.25f);
    glLineWidth(2.0f);

    float px = handleX + 0.05f*d, py = cy + 0.02f;
    float hipX = px, hipY = py + 0.11f;
    float shoulderX = hipX + 0.09f*d, shoulderY = hipY + 0.06f;
    float headX = shoulderX + 0.03f*d, headY = shoulderY + 0.04f;
    float stride  = sinf(angle);
    float legF_X  = px + 0.06f*d + 0.04f*d*stride;
    float legF_Y  = py + (stride < 0 ? 0.02f : 0.0f);
    float legB_X  = px - 0.04f*d - 0.04f*d*stride;
    float legB_Y  = py + (stride > 0 ? 0.02f : 0.0f);

    col(0.22f, 0.15f, 0.08f); glLineWidth(4.0f);
    ln(hipX, hipY, legB_X, py+0.06f);
    ln(legB_X, py+0.06f, legB_X, legB_Y);

    col(0.6f, 0.2f, 0.2f);
    glBegin(GL_POLYGON);
    glVertex2f(hipX-0.03f*d, hipY+0.02f); glVertex2f(hipX+0.03f*d, hipY+0.02f);
    glVertex2f(hipX+0.04f*d, hipY-0.06f); glVertex2f(hipX-0.02f*d, hipY-0.05f);
    glEnd();

    col(0.28f, 0.18f, 0.10f); glLineWidth(4.5f);
    ln(hipX, hipY, legF_X-0.02f*d, py+0.06f);
    ln(legF_X-0.02f*d, py+0.06f, legF_X, legF_Y);

    col(0.28f, 0.18f, 0.10f);
    glBegin(GL_POLYGON);
    glVertex2f(hipX-0.02f*d, hipY); glVertex2f(hipX+0.02f*d, hipY);
    glVertex2f(shoulderX+0.025f*d, shoulderY); glVertex2f(shoulderX-0.025f*d, shoulderY);
    glEnd();

    glLineWidth(4.0f);
    col(0.25f, 0.16f, 0.09f); ln(shoulderX, shoulderY, handleX, handleY);

    col(0.28f, 0.18f, 0.10f); fillEllipse(headX, headY, 0.022f, 0.026f, 16);
    col(0.08f, 0.06f, 0.06f); fillEllipse(headX-0.005f*d, headY+0.015f, 0.024f, 0.012f, 16);
    col(0.85f, 0.85f, 0.85f); glLineWidth(2.0f);
    ln(headX-0.02f*d, headY+0.01f, headX+0.02f*d, headY+0.005f);
    col(0.05f, 0.05f, 0.05f); fillCircle(headX+0.012f*d, headY+0.002f, 0.003f, 6);
}

/* ================================================================
   WALKING PERSON
================================================================ */
void drawPerson(float px, float py, int dir, float ph,
                float sr, float sg, float sb,
                float cr, float cg, float cb,
                float hs)
{
    float sd    = (float)dir;
    float wk    = sinf(ph) * 0.018f;
    float rFoot = py + (sinf(ph)    > 0 ? 0.008f : 0.0f);
    float lFoot = py + (sinf(ph+PI) > 0 ? 0.008f : 0.0f);

    col(0.20f,0.14f,0.06f); glLineWidth(3.5f*hs);
    ln(px-0.010f, py+0.038f*hs, px-0.018f+wk, lFoot);
    ln(px+0.010f, py+0.038f*hs, px+0.018f-wk, rFoot);
    glLineWidth(2.0f);
    col(0.30f,0.20f,0.08f);
    fillEllipse(px-0.018f+wk, lFoot, 0.013f, 0.005f, 10);
    fillEllipse(px+0.018f-wk, rFoot, 0.013f, 0.005f, 10);
    col(cr, cg, cb); rect(px-0.026f, py+0.038f*hs, px+0.026f, py+0.135f*hs);
    col(cr*0.65f, cg*0.55f, cb*0.45f); rect(px-0.026f, py+0.048f*hs, px+0.026f, py+0.055f*hs);
    col(sr, sg, sb); glLineWidth(3.2f*hs);
    ln(px-0.026f, py+0.115f*hs, px-0.048f, py+0.082f*hs+wk*0.5f);
    ln(px+0.026f, py+0.115f*hs, px+0.048f, py+0.082f*hs-wk*0.5f);
    glLineWidth(2.0f);
    col(sr, sg, sb); rect(px-0.011f, py+0.133f*hs, px+0.011f, py+0.150f*hs);
    fillCircle(px, py+0.168f*hs, 0.030f*hs, 20);
    col(0.12f,0.08f,0.04f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(px, py+0.180f*hs);
    for(int i = 0; i <= 18; i++)
    {
        float a = PI * i / 18;
        glVertex2f(px + 0.030f*hs*cosf(a), py+0.168f*hs + 0.030f*hs*sinf(a));
    }
    glEnd();
    col(0.08f,0.06f,0.06f);
    fillCircle(px-0.009f*sd, py+0.172f*hs, 0.004f*hs, 8);
    fillCircle(px+0.009f*sd, py+0.172f*hs, 0.004f*hs, 8);
    col(0.55f,0.20f,0.15f);
    glBegin(GL_LINE_STRIP);
    for(int i = 0; i <= 6; i++)
    {
        float a = (float)i/6.0f * PI;
        glVertex2f(px + (-0.008f + 0.016f*(float)i/6.0f)*sd, py+0.161f*hs - 0.003f*sinf(a));
    }
    glEnd();
}

/* ================================================================
   DOG
================================================================ */
void drawDog(float dx, float dy, int dir)
{
    float sd = (float)dir, wk = sinf(T*6.5f) * 0.011f;
    col(0.68f,0.50f,0.30f);
    fillEllipse(dx, dy+0.022f, 0.042f, 0.020f, 20);
    fillCircle(dx+0.042f*sd, dy+0.036f, 0.020f, 16);
    col(0.58f,0.40f,0.20f);
    tri(dx+0.030f*sd,dy+0.054f, dx+0.055f*sd,dy+0.054f, dx+0.042f*sd,dy+0.032f);
    float tw = sinf(T*9.0f) * 0.018f;
    col(0.62f,0.45f,0.25f);
    glBegin(GL_LINE_STRIP);
    glVertex2f(dx-0.042f*sd, dy+0.030f);
    glVertex2f(dx-0.058f*sd, dy+0.050f+tw);
    glVertex2f(dx-0.050f*sd, dy+0.062f+tw);
    glEnd();
    col(0.65f,0.48f,0.28f); glLineWidth(2.5f);
    ln(dx-0.026f*sd,dy+0.008f, dx-0.026f*sd+wk, dy-0.010f);
    ln(dx-0.010f*sd,dy+0.008f, dx-0.010f*sd-wk, dy-0.010f);
    ln(dx+0.010f*sd,dy+0.008f, dx+0.010f*sd+wk, dy-0.010f);
    ln(dx+0.026f*sd,dy+0.008f, dx+0.026f*sd-wk, dy-0.010f);
    glLineWidth(2.0f);
    col(0.08f,0.06f,0.06f); fillCircle(dx+0.050f*sd, dy+0.040f, 0.004f, 10);
}

/* ================================================================
   BUNTING & SWINGING DECORATIONS
================================================================ */
void drawBunting(float x1, float y1, float x2, float y2)
{
    col(0.35f,0.20f,0.07f);
    glBegin(GL_LINE_STRIP);
    for(int i = 0; i <= 28; i++)
    {
        float t = (float)i/28;
        glVertex2f(x1+t*(x2-x1), y1+t*(y2-y1) - 0.055f*sinf(PI*t));
    }
    glEnd();
    float fc[6][3] = {{0.95f,0.12f,0.08f},{0.12f,0.52f,0.95f},{0.95f,0.88f,0.08f},
                      {0.14f,0.80f,0.22f},{0.90f,0.30f,0.88f},{0.95f,0.55f,0.08f}};
    for(int i = 2; i <= 26; i += 4)
    {
        float t  = (float)i/28;
        float bx = x1+t*(x2-x1), by = y1+t*(y2-y1)-0.055f*sinf(PI*t);
        int ci   = (i/4)%6;
        col(fc[ci][0],fc[ci][1],fc[ci][2]);
        tri(bx, by, bx+0.030f, by, bx+0.015f, by-0.050f);
    }
}

void drawSwingingDecorations(float x, float y)
{
    float swing = sinf(T*3.5f+x) * 0.03f;
    col(0.15f,0.70f,0.15f); glLineWidth(2.0f);
    ln(x, y+0.35f, x+swing, y+0.22f);
    fillCircle(x+swing, y+0.22f, 0.015f, 14);
    glLineWidth(2.0f);
}

/* ================================================================
   SHEARING TRANSFORMATION — WAVING BANGLADESH FLAG
   A custom 4x4 shear matrix is applied via glMultMatrixf to simulate
   a flag waving in the wind. The shear factor varies with time T.
================================================================ */
void drawTransformShearedBanner(float x, float y)
{
    // Draw the flag pole from ground level up to the banner attachment point.
    col(0.4f, 0.4f, 0.4f);
    rect(x, 0.14f, x + 0.015f, y);

    glPushMatrix();

    // === [REQUIREMENT: 2D TRANSFORMATION — TRANSLATION] ===
    // Moves the origin to the top of the pole where the flag is attached.
    glTranslatef(x + 0.015f, y - 0.20f, 0.0f);

    // === [REQUIREMENT: 2D TRANSFORMATION — SHEARING] ===
    // A custom column-major OpenGL matrix applies a Y-shear that varies
    // sinusoidally with T, making the flag appear to wave in the wind.
    float sv = 0.15f * sinf(T * 6.0f);
    float shMat[16] =
    {
        1.0f, 0.0f, 0.0f, 0.0f,
        sv,   1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    };
    glMultMatrixf(shMat);

    // Draw the Bangladesh flag: green background + red circle.
    col(0.0f, 0.4f, 0.2f);   rect(0.0f, 0.0f, 0.35f, 0.20f);
    col(0.8f, 0.1f, 0.1f);   fillCircle(0.16f, 0.10f, 0.07f, 20);

    glPopMatrix();
}

/* ================================================================
   STREET LAMP
================================================================ */
void drawStreetLamp(float lx, float ly)
{
    col(0.25f,0.22f,0.18f); rect(lx-0.008f, ly, lx+0.008f, ly+0.28f);
    col(0.30f,0.26f,0.20f); ln(lx, ly+0.28f, lx+0.06f, ly+0.30f);
    col(0.85f,0.82f,0.65f); fillEllipse(lx+0.06f, ly+0.30f, 0.025f, 0.012f, 16);
    col(0.70f,0.68f,0.50f); rect(lx+0.035f, ly+0.290f, lx+0.085f, ly+0.300f);
}

/* ================================================================
   NIGHT OVERLAY + GLOW LIGHTS
================================================================ */
void drawRadialGlow(float cx, float cy, float r1, float a1,
                    float r2, float a2, float gr, float gg, float gb)
{
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    col4(gr, gg, gb, a1); fillCircle(cx, cy, r1, 32);
    float br = gr*1.3f>1.0f?1.0f:gr*1.3f;
    float bg2= gg*1.3f>1.0f?1.0f:gg*1.3f;
    float bb2= gb*1.3f>1.0f?1.0f:gb*1.3f;
    col4(br, bg2, bb2, a2); fillCircle(cx, cy, r2, 20);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void drawGroundGlowEllipse(float cx, float cy, float rx, float ry,
                           float gr, float gg, float gb, float alpha)
{
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    col4(gr, gg, gb, alpha); fillEllipse(cx, cy, rx, ry, 24);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void drawNightOverlayAndLights()
{
    if(!isNight) return;
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    col4(0.0f,0.0f,0.02f,0.38f); rect(-6.0f, 0.10f,  6.0f, 1.2f);
    col4(0.0f,0.0f,0.00f,0.28f); rect(-6.0f,-0.55f,  6.0f, 0.10f);
    drawMoonAndStars();
    drawRadialGlow(3.6f, 0.82f, 0.18f,0.08f, 0.08f,0.20f, 0.80f,0.85f,1.0f);

    static const float shopX3[3] = {-3.78f, -0.18f,  3.42f};
    static const float shopW3[3] = { 2.16f,  2.88f,  2.16f};
    for(int i = 0; i < 3; i++)
    {
        col4(1.0f,0.92f,0.70f,0.08f);
        rect(shopX3[i]-shopW3[i]*0.5f, 0.14f, shopX3[i]+shopW3[i]*0.5f, 0.44f);
    }

    static const float slX[3] = {-3.00f, 0.00f, 3.70f};
    static const float slY[3] = { 0.30f, 0.28f, 0.30f};
    for(int i = 0; i < 3; i++)
    {
        drawRadialGlow(slX[i], slY[i], 0.25f,0.32f, 0.09f,0.55f, 1.0f,0.85f,0.40f);
        drawGroundGlowEllipse(slX[i], 0.12f, 0.18f,0.028f, 1.0f,0.80f,0.30f,0.12f);
    }

    static const float lampX2[2] = {-1.50f, 1.50f};
    for(int i = 0; i < 2; i++)
    {
        drawRadialGlow(lampX2[i]+0.06f, 0.32f, 0.24f,0.30f, 0.09f,0.52f, 1.0f,0.85f,0.40f);
        drawGroundGlowEllipse(lampX2[i]+0.06f, 0.12f, 0.16f,0.026f, 1.0f,0.85f,0.40f,0.10f);
    }

    float flk = 0.85f + 0.15f*sinf(T*11.0f);
    drawRadialGlow(-0.118f, 0.11f+0.102f, 0.12f,0.30f*flk, 0.04f,0.55f*flk, 1.0f,0.60f,0.10f);
    col(1.0f*flk,0.45f*flk,0.05f);
    tri(-0.138f,0.11f+0.102f,-0.098f,0.11f+0.102f,-0.118f,0.11f+0.102f+0.032f*flk);
    col(1.0f,0.82f*flk,0.18f);
    tri(-0.134f,0.11f+0.102f,-0.102f,0.11f+0.102f,-0.118f,0.11f+0.102f+0.020f*flk);
}

/* ================================================================
   RAIN + LIGHTNING
================================================================ */
void drawRainSystem()
{
    if(!isRaining) return;
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    col4(0.5f,0.7f,0.9f, isNight?0.75f:0.60f);
    glLineWidth(1.2f);
    glBegin(GL_LINES);
    for(int i = 0; i < MAX_RAIN; i++)
    {
        glVertex2f(rain[i].x, rain[i].y);
        glVertex2f(rain[i].x-0.012f, rain[i].y-0.065f);
    }
    glEnd();
    glLineWidth(2.0f);
    col4(0.65f,0.80f,0.95f,0.45f); glPointSize(2.5f);
    glBegin(GL_POINTS);
    for(int i = 0; i < MAX_RAIN; i += 3)
        if(rain[i].y < 0.05f && rain[i].y > -0.02f)
            glVertex2f(rain[i].x, 0.05f+((float)(i%7))*0.004f);
    glEnd();
    glPointSize(1.0f);
    glBegin(GL_QUADS);
    col4(0.40f,0.60f,0.80f,0.18f); glVertex2f(-6.0f,-0.02f); glVertex2f(6.0f,-0.02f);
    col4(0.30f,0.50f,0.75f,0.04f); glVertex2f(6.0f,-0.12f);  glVertex2f(-6.0f,-0.12f);
    glEnd();
}

void generateBolt()
{
    float startX = -3.0f + ((float)(rand()%600))/100.0f;
    boltX[0] = startX; boltY[0] = 1.0f;
    numBoltSeg = 6;
    for(int i = 1; i < numBoltSeg; i++)
    {
        boltX[i] = boltX[i-1] + ((float)(rand()%40)-20)*0.010f;
        boltY[i] = boltY[i-1] - ((float)(rand()%8)+5)*0.030f;
        if(boltY[i] < 0.10f) boltY[i] = 0.10f;
    }
}

void drawLightningSystem()
{
    if(!lightningActive) return;
    float flashAlpha = lightningTimer > 0.15f ? 0.55f : lightningTimer/0.15f*0.55f;
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    col4(1.0f,1.0f,1.0f,flashAlpha); rect(-6.0f,-1.0f,6.0f,1.5f);
    if(numBoltSeg > 0)
    {
        glLineWidth(2.5f); col4(0.9f,0.95f,1.0f,0.95f);
        glBegin(GL_LINE_STRIP);
        for(int i = 0; i < numBoltSeg; i++) glVertex2f(boltX[i], boltY[i]);
        glEnd();
        glLineWidth(1.2f); col4(1.0f,1.0f,0.8f,0.65f);
        glBegin(GL_LINE_STRIP);
        for(int i = 0; i < numBoltSeg; i++) glVertex2f(boltX[i]+0.005f, boltY[i]);
        glEnd();
        glLineWidth(2.0f);
    }
}

/* ================================================================
   MAIN DISPLAY — LAYERED RENDERING
================================================================ */
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    // Layer 1: Sky, Sun, Clouds, Birds
    drawSky();
    if(!isNight) drawSun();
    for(int i = 0; i < 9; i++) drawCloud(cX[i], cY[i], cScale[i], cType[i]);
    for(int i = 0; i < 6; i++) drawBird(bX[i], bY[i], (float)i*1.2f);

    // Layer 2: River and boats
    drawRiver();
    if(!isNight)
    {
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        float sunX = -2.5f;
        for(int i = 0; i < 6; i++)
        {
            float ry      = 0.30f - (i * 0.022f);
            float width   = 0.18f - (i * 0.02f);
            float alpha   = 0.35f - (i * 0.05f);
            float shimmer = sinf(T*3.0f+i) * 0.03f;
            col4(1.0f, 0.9f, 0.3f, alpha);
            fillEllipse(sunX+shimmer, ry, width, 0.007f, 16);
        }
    }
    for(int i = 0; i < 3; i++) drawBoatInRiver(boatX[i], boatY[i], 0.70f);

    // Layer 3: Ground and background elements
    drawGround();

    // === [REQUIREMENT: 2D TRANSFORMATION — REFLECTION] ===
    // A matrix combining glTranslatef + glScalef with a negative Y factor
    // (-0.6f) reflects the background houses vertically about the river
    // surface (y = 0.32), simulating a water reflection effect.
    glPushMatrix();
    glTranslatef(0.0f,  0.32f, 0.0f);
    glScalef    (1.0f, -0.6f,  1.0f);   // negative Y = vertical flip (reflection)
    glTranslatef(0.0f, -0.32f, 0.0f);
    drawBackgroundHouse(-4.8f,0.32f,0.70f, 0.82f,0.72f,0.60f, 0.55f,0.32f,0.22f);
    drawBackgroundHouse(-3.5f,0.33f,0.65f, 0.78f,0.68f,0.55f, 0.45f,0.28f,0.18f);
    drawBackgroundHouse( 3.6f,0.33f,0.65f, 0.80f,0.70f,0.58f, 0.48f,0.30f,0.20f);
    drawBackgroundHouse( 4.8f,0.32f,0.70f, 0.76f,0.66f,0.54f, 0.52f,0.34f,0.22f);
    glPopMatrix();

    // Semi-transparent river overlay to blend the reflection
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    col4(0.18f, 0.44f, 0.72f, 0.5f);
    rect(-6.0f, 0.18f, 6.0f, 0.32f);

    // Draw the actual (non-reflected) background houses on top
    drawBackgroundHouse(-4.8f,0.32f,0.70f, 0.82f,0.72f,0.60f, 0.55f,0.32f,0.22f);
    drawBackgroundHouse(-3.5f,0.33f,0.65f, 0.78f,0.68f,0.55f, 0.45f,0.28f,0.18f);
    drawBackgroundHouse( 3.6f,0.33f,0.65f, 0.80f,0.70f,0.58f, 0.48f,0.30f,0.20f);
    drawBackgroundHouse( 4.8f,0.32f,0.70f, 0.76f,0.66f,0.54f, 0.52f,0.34f,0.22f);

    drawWell();

    // === [REQUIREMENT: 2D TRANSFORMATION — SCALING] ===
    // glScalef uniformly scales the far background trees to appear smaller,
    // creating a sense of depth in the scene.
    glPushMatrix();
    glScalef(0.85f, 0.85f, 1.0f);
    drawTree(-5.20f,0.26f,0.95f); drawTree(-4.70f,0.28f,0.80f);
    drawTree( 4.60f,0.26f,0.95f); drawTree( 5.10f,0.27f,0.82f);
    glPopMatrix();

    drawTree(-4.18f,0.18f,0.70f); drawTree(-3.28f,0.18f,0.65f);
    drawTree(-2.12f,0.18f,0.72f); drawTree(-0.90f,0.18f,0.68f);
    drawTree( 1.52f,0.18f,0.66f); drawTree( 3.25f,0.18f,0.72f);
    drawPalmTree(5.20f,0.14f,0.90f); drawPalmTree(5.65f,0.13f,0.78f);

    // Layer 4: Shops
    drawModikhana   (-4.50f, 0.14f);
    drawMistiDokan  (-3.78f, 0.14f);
    drawGroceryStore(-3.06f, 0.14f);
    drawPanBiriShop (-1.26f, 0.14f);
    drawChaDokan    (-0.54f, 0.14f);
    drawKachaBazar  ( 0.18f, 0.14f);
    drawPharmacy    ( 0.90f, 0.14f);
    drawFarmShop    ( 2.70f, 0.14f);
    drawMeatShop    ( 3.42f, 0.14f);
    drawFishMarket  ( 4.14f, 0.14f);

    // Layer 5: Decorations and street lamps
    drawSwingingDecorations(-4.20f, 0.18f);
    drawSwingingDecorations( 1.30f, 0.14f);
    drawBunting(-4.60f,0.58f,-2.00f,0.58f);
    drawBunting(-2.00f,0.58f, 0.50f,0.58f);
    drawBunting( 0.50f,0.58f, 3.00f,0.58f);
    drawStreetLamp(-1.5f, 0.12f);
    drawStreetLamp( 1.5f, 0.12f);

    // Layer 6: Humans and dog
    glPushMatrix();
    glScalef(1.08f, 1.08f, 1.0f);

    float shopPos[]       = {-4.50f,-3.78f,-3.06f,-1.26f,-0.54f, 0.18f, 0.90f, 2.70f, 3.42f, 4.14f};
    float shirtCol[5][3]  = {{0.8f,0.2f,0.2f},{0.2f,0.6f,0.8f},{0.9f,0.8f,0.1f},{0.2f,0.8f,0.3f},{0.7f,0.3f,0.7f}};
    float lungiCol[4][3]  = {{0.2f,0.2f,0.2f},{0.1f,0.3f,0.5f},{0.8f,0.8f,0.8f},{0.5f,0.2f,0.1f}};
    for(int s = 0; s < 10; s++)
    {
        int numCustomers = 2 + (s % 2);
        for(int c = 0; c < numCustomers; c++)
        {
            float cx = shopPos[s] - 0.15f + (c * 0.12f);
            float cy = 0.05f - (c%2)*0.02f;
            drawShadow(cx, cy-0.015f, 0.035f, 0.010f);
            drawCustomerBackView(cx, cy,
                shirtCol[(s+c)%5][0],shirtCol[(s+c)%5][1],shirtCol[(s+c)%5][2],
                lungiCol[(s*c+1)%4][0],lungiCol[(s*c+1)%4][1],lungiCol[(s*c+1)%4][2],
                1.2f, c%2);
        }
    }

    for(int i = 0; i < 32; i++)
    {
        drawShadow(ppl[i].x, ppl[i].y-0.015f, 0.035f, 0.010f);
        drawPerson(ppl[i].x, ppl[i].y, ppl[i].dir, ppl[i].walkPhase,
                   ppl[i].r,  ppl[i].g,  ppl[i].b,
                   ppl[i].sr, ppl[i].sg, ppl[i].sb, ppl[i].hs);
    }
    glPopMatrix();

    drawShadow(dogX, -0.045f, 0.060f, 0.010f);
    drawDog(dogX, -0.04f, dogDir);
    drawTransformShearedBanner(3.1f, 0.65f);

    // Layer 7: Road vehicles
    drawVan(vanX,   -0.16f, vanDir,  vanWheelAng);
    drawHandCart(cartX, -0.16f, cartDir, cartWheelAng);

    // Layer 8: Gorur Hut (foreground cattle market)
    drawGorurHut(4.30f, -0.35f);
    drawStandaloneSignboard(2.40f, -0.45f);

    // Layer 9: Night and weather overlays
    drawNightOverlayAndLights();
    drawRainSystem();
    drawLightningSystem();

    glutSwapBuffers();
}

/* ================================================================
   UPDATE LOOP — all position and state changes happen here
================================================================ */
void update(int v)
{
    // === [REQUIREMENT: ANIMATION] ===
    // T is incremented every frame and used by all animated elements
    // (cloud positions, bird flapping, tree sway, flag waving, etc.)
    T += 0.028f;

    // === [REQUIREMENT: ANIMATION — CLOUD MOVEMENT] ===
    for(int i = 0; i < 9; i++)
    {
        cX[i] += cSpd[i];
        if(cX[i] > 6.5f) { cX[i] = -6.5f; cY[i] = 0.70f+0.20f*((float)rand()/RAND_MAX); }
    }

    // === [REQUIREMENT: ANIMATION — BIRD MOVEMENT] ===
    for(int i = 0; i < 6; i++)
    {
        bX[i] += bSpd[i];
        if(bX[i] > 5.5f) { bX[i] = -5.5f; bY[i] = 0.58f+0.24f*((float)rand()/RAND_MAX); }
    }

    // === [REQUIREMENT: ANIMATION — PEDESTRIAN MOVEMENT] ===
    for(int i = 0; i < 32; i++)
    {
        ppl[i].x += ppl[i].spd * (float)ppl[i].dir;
        ppl[i].walkPhase += 0.095f;
        if(ppl[i].x >  4.9f) ppl[i].dir = -1;
        if(ppl[i].x < -4.9f) ppl[i].dir =  1;
    }

    // === [REQUIREMENT: ANIMATION — DOG MOVEMENT] ===
    if(dogState == 0)
    {
        dogX += 0.0038f * (float)dogDir;
        if(rand()%200 < 2) { dogState = 1; dogTimer = 35.0f; }
        if(dogX >  4.0f) dogDir = -1;
        if(dogX < -4.0f) dogDir =  1;
    }
    else { dogTimer -= 1.0f; if(dogTimer <= 0) dogState = 0; }

    // === [REQUIREMENT: ANIMATION — GOAT MOVEMENT] ===
    for(int g = 0; g < 2; g++)
    {
        if(goatState2[g] == 0)
        {
            goatX[g] += 0.0018f * (float)goatDir2[g];
            goatPhase[g] += 0.080f;
            if(rand()%200 < 2) { goatState2[g] = 1; goatTimer2[g] = 80.0f+(float)(rand()%100); }
            if(goatX[g] > 5.40f) goatDir2[g] = -1;
            if(goatX[g] < 2.40f) goatDir2[g] =  1;
        }
        else { goatTimer2[g] -= 1.0f; if(goatTimer2[g] <= 0) goatState2[g] = 0; }
    }

    // === [REQUIREMENT: ANIMATION — BOAT MOVEMENT] ===
    for(int i = 0; i < 3; i++)
    {
        boatX[i] += boatSpd[i] * (float)boatDir3[i];
        boatY[i]  = 0.245f + 0.004f*sinf(T*1.2f + i*1.5f);
        if(boatX[i] >  5.0f) boatDir3[i] = -1;
        if(boatX[i] < -5.0f) boatDir3[i] =  1;
    }

    // === [REQUIREMENT: ANIMATION — TREE SWAY] ===
    treeSway = sinf(T * 1.4f);

    // === [REQUIREMENT: ANIMATION — RAIN & LIGHTNING] ===
    if(isRaining)
    {
        for(int i = 0; i < MAX_RAIN; i++)
        {
            rain[i].y -= rain[i].speed;
            rain[i].x -= 0.006f;
            if(rain[i].y < -0.6f) { rain[i].y = 1.2f; rain[i].x = ((float)(rand()%1100)/100.0f)-5.5f; }
        }
    }
    if(isRaining && isNight)
    {
        lightningCountdown -= 0.028f;
        if(lightningCountdown <= 0.0f)
        {
            lightningCountdown = 4.0f + ((float)(rand()%800))/100.0f;
            lightningActive = 1; lightningTimer = 0.22f;
            generateBolt();
        }
    }
    if(lightningActive) { lightningTimer -= 0.028f; if(lightningTimer <= 0.0f) { lightningActive = 0; lightningTimer = 0.0f; } }

    // === [REQUIREMENT: ANIMATION — VEHICLE MOVEMENT & WHEEL ROTATION] ===
    vanX  += vanSpd  * (float)vanDir;
    vanWheelAng  -= 0.05f * (float)vanDir;
    if(vanX  >  7.0f) vanDir  = -1;
    if(vanX  < -7.0f) vanDir  =  1;

    cartX += cartSpd * (float)cartDir;
    cartWheelAng -= 0.06f * (float)cartDir;
    if(cartX >  7.0f) cartDir = -1;
    if(cartX < -7.0f) cartDir =  1;

    glutPostRedisplay();
    glutTimerFunc(28, update, 0);
}

/* ================================================================
   RESHAPE
================================================================ */
void reshape(int w, int h)
{
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float asp = (float)w / (float)(h ? h : 1);
    gluOrtho2D(-2.8f*asp, 2.8f*asp, -0.55f, 1.05f);
    glMatrixMode(GL_MODELVIEW);
}

/* ================================================================
   KEYBOARD CONTROLS
================================================================ */
void keyboard(unsigned char k, int, int)
{
    if(k == 27 || k == 'q' || k == 'Q') exit(0);
    if(k == 'd' || k == 'D') isNight = 0;
    if(k == 'n' || k == 'N') isNight = 1;
    if(k == 'r' || k == 'R') { isRaining = !isRaining; if(!isRaining) lightningActive = 0; }
    if(k == 'l' || k == 'L') { lightningActive = 1; lightningTimer = 0.25f; generateBolt(); }
    glutPostRedisplay();
}

/* ================================================================
   MAIN
================================================================ */
int main(int argc, char** argv)
{
    srand((unsigned int)time(nullptr));
    for(int i = 0; i < MAX_RAIN; i++)
    {
        rain[i].x     = ((float)(rand()%1100)/100.0f) - 5.5f;
        rain[i].y     = ((float)(rand()%1000)/100.0f) + 0.5f;
        rain[i].speed = 0.040f + ((float)(rand()%100))/2000.0f;
    }
    lightningCountdown = 5.0f + ((float)(rand()%600))/100.0f;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1280, 720);
    glutInitWindowPosition(30, 30);
    glutCreateWindow("Hut Bazar Scene — Algorithm Edition");

    glClearColor(0.52f, 0.78f, 0.95f, 1.0f);
    glLineWidth(2.0f);
    glEnable(GL_LINE_SMOOTH);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(28, update, 0);

    printf("=============================================================\n");
    printf("  RURAL HUT BAZAR — Algorithm Edition\n");
    printf("-------------------------------------------------------------\n");
    printf("  ALGO 1 : Midpoint Circle  -> Wheel rim outlines\n");
    printf("  ALGO 2 : Bresenham Line   -> Bamboo fence rails\n");
    printf("-------------------------------------------------------------\n");
    printf("  TRANSFORMS : Translation, Rotation, Scaling,\n");
    printf("               Reflection, Shearing\n");
    printf("-------------------------------------------------------------\n");
    printf("  CONTROLS   : [D] Day  [N] Night  [R] Rain  [L] Lightning\n");
    printf("               [Q / ESC] Quit\n");
    printf("=============================================================\n");

    glutMainLoop();
    return 0;
}