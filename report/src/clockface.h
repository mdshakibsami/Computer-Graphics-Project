#ifndef CLOCKFACE_H
#define CLOCKFACE_H

#include <time.h>

void drawProjectTitle(void);
void drawTickMarks(int xc, int yc, int r, int color);
void drawHourNumbers(int xc, int yc, int r, int color);
void drawHand(int xc, int yc, double angle, double length, int color);
void drawDigitalTime(const struct tm *t);

#endif
