// The rickshaw van and the hand cart.
#include "vehicles.h"
#include "primitives.h"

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
