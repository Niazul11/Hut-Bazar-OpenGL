// Window, drawing order, animation loop and keyboard controls.
#include "primitives.h"
#include "scene.h"
#include "landscape.h"
#include "animals.h"
#include "people.h"
#include "market.h"
#include "vehicles.h"
#include "effects.h"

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
