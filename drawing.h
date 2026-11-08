/* ============================================================================
 *  DRAWING PRIMITIVES
 *  ---------------------------------------------------------------------------
 *  File : drawing.h
 *
 *  Declarations for the pixel-level drawing helpers. Every primitive uses
 *  putpixel(); BGI's line() and circle() are never called.
 * ==========================================================================*/

#ifndef DRAWING_H
#define DRAWING_H

/* Round a double to the nearest integer (Turbo C++ has no round()). */
int iround(double v);

/* Bresenham integer line, works in all eight octants. */
void drawBresenhamLine(int x1, int y1, int x2, int y2, int color);

/* Midpoint circle with 8-way symmetry. */
void drawMidpointCircle(int xc, int yc, int r, int color);

/* Several concentric circles, used for the bold dial border. */
void drawThickCircle(int xc, int yc, int r, int thickness, int color);

#endif /* DRAWING_H */
