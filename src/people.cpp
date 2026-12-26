// Customers, shopkeepers and walking people.
#include "people.h"
#include "primitives.h"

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
   SHOPKEEPER
================================================================ */
void drawShopkeeper(float x, float y,
                    float sr, float sg, float sb,
                    float cr, float cg, float cb,
                    int action)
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
