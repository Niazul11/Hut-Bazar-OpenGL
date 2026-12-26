// Sky, clouds, birds, river, ground, houses, trees and the fence.
#include "landscape.h"
#include "primitives.h"
#include "scene.h"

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
void drawBird(float bx, float by, float ph, float sc)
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
void drawBoatInRiver(float bx, float by, float sc)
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
