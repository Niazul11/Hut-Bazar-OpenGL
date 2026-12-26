// The shops, the cattle market and the decorations.
#ifndef MARKET_H
#define MARKET_H

#include <string>

void drawStandaloneSignboard(float cx, float cy);
void drawGorurHut(float zx, float zy);
void drawShopBase(float x, float y,
                  float hw, float h,
                  float wr, float wg, float wb,
                  float rr, float rg, float rb,
                  const std::string& name,
                  float nr, float ng, float nb,
                  int roofType = 0,
                  float depth  = 0.06f);
void drawFishMarket(float x, float y);
void drawKachaBazar(float x, float y);
void drawChaDokan(float x, float y);
void drawModikhana(float x, float y);
void drawMistiDokan(float x, float y);
void drawPanBiriShop(float x, float y);
void drawMeatShop(float x, float y);
void drawGroceryStore(float x, float y);
void drawFarmShop(float x, float y);
void drawPharmacy(float x, float y);
void drawBunting(float x1, float y1, float x2, float y2);
void drawSwingingDecorations(float x, float y);
void drawTransformShearedBanner(float x, float y);

#endif
