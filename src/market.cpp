// The shops, the cattle market and the decorations.
#include "market.h"
#include "primitives.h"
#include "scene.h"
#include "landscape.h"
#include "animals.h"
#include "people.h"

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
   SHOP BASE (shared renderer for all shop types)
================================================================ */
void drawShopBase(float x, float y,
                  float hw, float h,
                  float wr, float wg, float wb,
                  float rr, float rg, float rb,
                  const std::string& name,
                  float nr, float ng, float nb,
                  int roofType,
                  float depth)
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
