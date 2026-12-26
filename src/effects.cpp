// Street lamps, night glow, rain and lightning.
#include "effects.h"
#include "primitives.h"
#include "scene.h"
#include "landscape.h"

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
