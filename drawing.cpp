/* ============================================================================
 *  DRAWING PRIMITIVES
 *  ---------------------------------------------------------------------------
 *  File : drawing.cpp
 *
 *  ACADEMIC CONSTRAINT
 *  -------------------
 *  BGI's built-in line() and circle() are deliberately NOT used. Every stroke
 *  is rasterised pixel by pixel with putpixel():
 *      - drawBresenhamLine()  : Bresenham's integer line algorithm
 *      - drawMidpointCircle() : Midpoint circle algorithm, 8-way symmetry
 *
 *  Keeping these primitives in their own file makes the algorithms reusable
 *  and keeps the clock-face code focused on positions, colours and text.
 * ==========================================================================*/

#include <graphics.h>
#include <stdlib.h>      /* abs() */

#include "drawing.h"

/* --------------------------------------------------------------------------
 *  iround() - round a double to the nearest int (Turbo C++ has no round()).
 *  Handles negative values symmetrically so mirror-image angles stay exact.
 * ------------------------------------------------------------------------ */
int iround(double v)
{
    return (int)(v >= 0.0 ? v + 0.5 : v - 0.5);
}

/* ==========================================================================
 *  drawBresenhamLine()
 *  --------------------------------------------------------------------------
 *  Draw a straight line from (x1, y1) to (x2, y2) using Bresenham's
 *  incremental integer algorithm.
 *
 *  Parameters:
 *      x1, y1 : start pixel (inclusive)
 *      x2, y2 : end pixel   (inclusive)
 *      color  : BGI palette index
 *
 *  How it works:
 *      dx, dy are the absolute spans, sx, sy are +1/-1 direction signs.
 *      err = dx - dy is the signed distance from the ideal line. At each
 *      iteration the doubled error e2 tells us whether to step in x, in y,
 *      or both:  e2 > -dy -> step x,   e2 < dx -> step y.
 *      No floating point and no multiplications inside the loop.
 * ======================================================================== */
void drawBresenhamLine(int x1, int y1, int x2, int y2, int color)
{
    int dx  = abs(x2 - x1);                 /* horizontal span             */
    int dy  = abs(y2 - y1);                 /* vertical span               */
    int sx  = (x1 < x2) ? 1 : -1;           /* x direction                 */
    int sy  = (y1 < y2) ? 1 : -1;           /* y direction                 */
    int err = dx - dy;                      /* initial error term          */
    int e2;                                 /* doubled error               */

    for (;;) {
        putpixel(x1, y1, color);            /* plot the current pixel      */

        if (x1 == x2 && y1 == y2)           /* reached the end point       */
            break;

        e2 = 2 * err;
        if (e2 > -dy) {                     /* step in x                   */
            err -= dy;
            x1  += sx;
        }
        if (e2 < dx) {                      /* step in y                   */
            err += dx;
            y1  += sy;
        }
    }
}

/* ==========================================================================
 *  plot8()
 *  --------------------------------------------------------------------------
 *  Plot one point of a circle and its seven symmetric counterparts.
 *
 *  The midpoint algorithm only computes one octant (x <= y). Mirroring the
 *  point across the x axis, the y axis and both diagonals produces the whole
 *  circle without any extra trigonometric evaluation.
 * ======================================================================== */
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

/* ==========================================================================
 *  drawMidpointCircle()
 *  --------------------------------------------------------------------------
 *  Draw a circle of radius r centred on (xc, yc) with the Midpoint Circle
 *  Algorithm (a.k.a. Bresenham's circle algorithm).
 *
 *  Decision parameter:
 *      p = 1 - r
 *      while x < y:
 *          ++x
 *          if p < 0  : p += 2*x + 1                (choose E pixel)
 *          else      : --y; p += 2*(x - y) + 1     (choose SE pixel)
 *          plot8(...)
 *
 *  All arithmetic is integer, so the circle is exactly symmetric and fast.
 * ======================================================================== */
void drawMidpointCircle(int xc, int yc, int r, int color)
{
    int x = 0;
    int y = r;
    int p = 1 - r;                          /* initial decision parameter  */

    if (r <= 0)                             /* degenerate radius           */
        return;

    plot8(xc, yc, x, y, color);             /* seed point (0, r)           */

    while (x < y) {                         /* walk the first octant       */
        ++x;
        if (p < 0) {
            p += 2 * x + 1;                 /* midpoint inside the circle  */
        } else {
            --y;
            p += 2 * (x - y) + 1;           /* midpoint outside/on circle  */
        }
        plot8(xc, yc, x, y, color);
    }
}

/* ==========================================================================
 *  drawThickCircle()
 *  --------------------------------------------------------------------------
 *  Draw a bolder dial border by plotting several concentric midpoint circles
 *  just outside the dial radius. Every ring is still rasterised with putpixel(),
 *  so the assignment rule is respected; only the radius changes from one ring
 *  to the next.
 * ======================================================================== */
void drawThickCircle(int xc, int yc, int r, int thickness, int color)
{
    int i;

    for (i = 0; i < thickness; ++i)
        drawMidpointCircle(xc, yc, r + i, color);
}
