// Street lamps, night glow, rain and lightning.
#ifndef EFFECTS_H
#define EFFECTS_H

void drawStreetLamp(float lx, float ly);
void drawRadialGlow(float cx, float cy, float r1, float a1,
                    float r2, float a2, float gr, float gg, float gb);
void drawGroundGlowEllipse(float cx, float cy, float rx, float ry,
                           float gr, float gg, float gb, float alpha);
void drawNightOverlayAndLights();
void drawRainSystem();
void generateBolt();
void drawLightningSystem();

#endif
