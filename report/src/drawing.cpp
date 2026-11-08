#include <graphics.h>
#include <stdlib.h>

#include "drawing.h"

int iround(double v)
{
    return (int)(v >= 0.0 ? v + 0.5 : v - 0.5);
}

void drawBresenhamLine(int x1, int y1, int x2, int y2, int color)
{
    int dx  = abs(x2 - x1);
    int dy  = abs(y2 - y1);
    int sx  = (x1 < x2) ? 1 : -1;
    int sy  = (y1 < y2) ? 1 : -1;
    int err = dx - dy;
    int e2;

    for (;;) {
        putpixel(x1, y1, color);

        if (x1 == x2 && y1 == y2)
            break;

        e2 = 2 * err;
        if (e2 > -dy) {
            err -= dy;
            x1  += sx;
        }
        if (e2 < dx) {
            err += dx;
            y1  += sy;
        }
    }
}

static void plot8(int xc, int yc, int x, int y, int color)
{
    putpixel(xc + x, yc + y, color);
    putpixel(xc - x, yc + y, color);
    putpixel(xc + x, yc - y, color);
    putpixel(xc - x, yc - y, color);
    putpixel(xc + y, yc + x, color);
    putpixel(xc - y, yc + x, color);
    putpixel(xc + y, yc - x, color);
    putpixel(xc - y, yc - x, color);
}

void drawMidpointCircle(int xc, int yc, int r, int color)
{
    int x = 0;
    int y = r;
    int p = 1 - r;

    if (r <= 0)
        return;

    plot8(xc, yc, x, y, color);

    while (x < y) {
        ++x;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            --y;
            p += 2 * (x - y) + 1;
        }
        plot8(xc, yc, x, y, color);
    }
}

void drawThickCircle(int xc, int yc, int r, int thickness, int color)
{
    int i;

    for (i = 0; i < thickness; ++i)
        drawMidpointCircle(xc, yc, r + i, color);
}
