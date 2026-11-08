#ifndef DRAWING_H
#define DRAWING_H

int iround(double v);

void drawBresenhamLine(int x1, int y1, int x2, int y2, int color);

void drawMidpointCircle(int xc, int yc, int r, int color);

void drawThickCircle(int xc, int yc, int r, int thickness, int color);

#endif
