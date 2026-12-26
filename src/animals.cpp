// Cow, goat and dog.
#include "animals.h"
#include "primitives.h"
#include "scene.h"

/* ================================================================
   ANIMALS — COW & GOAT
================================================================ */
void drawCow(float cx, float cy, float sc)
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

void drawGoat(float gx, float gy, int dir, int state, float sc)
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
