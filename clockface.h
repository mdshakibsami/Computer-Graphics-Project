/* ============================================================================
 *  CLOCK FACE
 *  ---------------------------------------------------------------------------
 *  File : clockface.h
 *
 *  Declarations for the visible clock: project title, ticks, hour labels,
 *  hands and the digital time readout.
 * ==========================================================================*/

#ifndef CLOCKFACE_H
#define CLOCKFACE_H

#include <time.h>       /* struct tm */

void drawProjectTitle(void);
void drawTickMarks(int xc, int yc, int r, int color);
void drawHourNumbers(int xc, int yc, int r, int color);
void drawHand(int xc, int yc, double angle, double length, int color);
void drawDigitalTime(const struct tm *t);

#endif /* CLOCKFACE_H */

