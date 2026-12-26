// Sky, clouds, birds, river, ground, houses, trees and the fence.
#ifndef LANDSCAPE_H
#define LANDSCAPE_H

void drawSky();
void drawSun();
void drawMoonAndStars();
void drawCloudShape(float cx, float cy, float sc, int type);
void drawCloud(float cx, float cy, float sc, int type);
void drawBird(float bx, float by, float ph, float sc = 0.65f);
void drawRiver();
void drawGround();
void drawBoatInRiver(float bx, float by, float sc = 0.75f);
void drawBackgroundHouse(float hx, float hy, float sc,
                         float wr, float wg, float wb,
                         float rr, float rg, float rb);
void drawTree(float tx, float ty, float sc);
void drawPalmTree(float tx, float ty, float sc);
void drawBambooFence(float fx, float fy, float fw);
void drawWell();

#endif
