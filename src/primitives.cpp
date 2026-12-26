// Basic shapes, the two drawing algorithms and the signboard.
#include "primitives.h"

// === [REQUIREMENT: GRAPHICS PRIMITIVE — GL_TRIANGLE_FAN] ===
// fillCircle uses GL_TRIANGLE_FAN to draw a solid filled circle.
void fillCircle(float cx, float cy, float r, int s)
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
void strokeCircle(float cx, float cy, float r, int s)
{
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < s; i++)
    {
        float a = 2 * PI * i / s;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

void fillEllipse(float cx, float cy, float rx, float ry, int s)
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
