// Customers, shopkeepers and walking people.
#ifndef PEOPLE_H
#define PEOPLE_H

void drawCustomerBackView(float px, float py,
                          float sr, float sg, float sb,
                          float cr, float cg, float cb,
                          float hs, int pose);
void drawShopkeeper(float x, float y,
                    float sr, float sg, float sb,
                    float cr, float cg, float cb,
                    int action = 0);
void drawPerson(float px, float py, int dir, float ph,
                float sr, float sg, float sb,
                float cr, float cg, float cb,
                float hs);

#endif
