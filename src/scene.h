// State shared by the drawing code and the animation loop.
// update() in main.cpp changes these values and the draw functions read them.
#ifndef SCENE_H
#define SCENE_H

struct Person
{
    float x, y, spd, walkPhase;
    int   dir;
    float r,  g,  b;
    float sr, sg, sb;
    float hs;
};

const int MAX_RAIN = 200;
struct RainDrop { float x, y, speed; };

extern float vanX;
extern int vanDir;
extern float vanSpd;
extern float vanWheelAng;
extern float cartX;
extern int cartDir;
extern float cartSpd;
extern float cartWheelAng;
extern float T;
extern float cX[9];
extern float cY[9];
extern float cSpd[9];
extern int cType[9];
extern float cScale[9];
extern float bX[6];
extern float bY[6];
extern float bSpd[6];
extern Person ppl[32];
extern float dogX;
extern int dogDir;
extern int dogState;
extern float dogTimer;
extern float goatX[2];
extern int goatDir2[2];
extern float goatPhase[2];
extern int goatState2[2];
extern float goatTimer2[2];
extern float boatX[3];
extern float boatY[3];
extern float boatSpd[3];
extern int boatDir3[3];
extern float treeSway;
extern int isNight;
extern int isRaining;
extern RainDrop rain[MAX_RAIN];
extern int lightningActive;
extern float lightningTimer;
extern float lightningCountdown;
extern float boltX[8], boltY[8];
extern int numBoltSeg;

#endif
