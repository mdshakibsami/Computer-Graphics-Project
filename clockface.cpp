/* ============================================================================
 *  CLOCK FACE
 *  ---------------------------------------------------------------------------
 *  File : clockface.cpp
 *
 *  All visible clock components are drawn here. The heavy pixel work is
 *  delegated to drawing.cpp; this file computes positions and draws text.
 * ==========================================================================*/

#include <graphics.h>
#include <math.h>
#include <stdio.h>
#include <time.h>

#include "clock_config.h"
#include "clockface.h"
#include "drawing.h"

/* ==========================================================================
 *  drawProjectTitle()
 *  --------------------------------------------------------------------------
 *  Print the project title centred at the top of the screen. The title is a
 *  single constant in clock_config.h, so it is easy to rename the project.
 * ======================================================================== */
void drawProjectTitle(void)
{
    char title[] = PROJECT_TITLE;

    setcolor(TEXT_COLOR);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, TITLE_SIZE);
    settextjustify(CENTER_TEXT, TOP_TEXT);
    outtextxy(CX, TITLE_Y, title);
}

/* ==========================================================================
 *  drawTickMarks()
 *  --------------------------------------------------------------------------
 *  Draw the twelve hour ticks around the inside of the dial.
 *
 *  Tick i sits at angle i * 30 degrees. The outer end touches the dial at
 *  radius r, the inner end is shorter. The four cardinal ticks (12, 3, 6, 9)
 *  are made longer so the dial reads like a real clock.
 *
 *  Coordinates are found with the same polar mapping as the hands, so the
 *  ticks and the hands always agree about where "12 o'clock" is.
 *
 *  Each tick is drawn twice with a one-pixel perpendicular offset, making it
 *  two pixels wide so it stands out clearly against the white background.
 * ======================================================================== */
void drawTickMarks(int xc, int yc, int r, int color)
{
    int i;
    double rad;
    double inner;
    int x1, y1, x2, y2;
    int ox, oy;

    for (i = 0; i < 12; ++i) {
        rad   = (double)i * 30.0 * PI / 180.0;
        inner = (i % 3 == 0) ? (double)TICK_INNER_MAJOR
                             : (double)TICK_INNER;

        x1 = xc + iround((double)r * sin(rad));
        y1 = yc - iround((double)r * cos(rad));
        x2 = xc + iround(inner * sin(rad));
        y2 = yc - iround(inner * cos(rad));

        drawBresenhamLine(x1, y1, x2, y2, color);

        /* Perpendicular offset: (cos, sin) is perpendicular to the radial. */
        ox = iround(cos(rad));
        oy = iround(sin(rad));
        drawBresenhamLine(x1 + ox, y1 + oy, x2 + ox, y2 + oy, color);
    }
}

/* ==========================================================================
 *  drawHourNumbers()
 *  --------------------------------------------------------------------------
 *  Print the twelve hour labels 1..12 around the dial.
 *
 *  Each label is centred on a point at NUM_RADIUS, using the same polar
 *  mapping as the ticks and hands:
 *      x = xc + r * sin(rad)
 *      y = yc - r * cos(rad)
 *
 *  settextjustify(CENTER_TEXT, CENTER_TEXT) makes outtextxy() treat (x, y)
 *  as the middle of the string, so every label sits exactly on its radial.
 * ======================================================================== */
void drawHourNumbers(int xc, int yc, int r, int color)
{
    int h;
    double rad;
    int x, y;
    char buf[3];

    setcolor(color);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    settextjustify(CENTER_TEXT, CENTER_TEXT);

    for (h = 1; h <= 12; ++h) {
        rad = (double)h * 30.0 * PI / 180.0;
        x = xc + iround((double)r * sin(rad));
        y = yc - iround((double)r * cos(rad));

        sprintf(buf, "%d", h);
        outtextxy(x, y, buf);
    }
}

/* ==========================================================================
 *  drawHand()
 *  --------------------------------------------------------------------------
 *  Draw one clock hand from the centre (xc, yc) outwards.
 *
 *  Parameters:
 *      angle  : degrees, 0 = 12 o'clock, increasing clockwise
 *      length : hand length in pixels
 *      color  : BGI palette index
 *
 *  Mapping:
 *      rad = angle * PI / 180
 *      x2  = xc + length * sin(rad)
 *      y2  = yc - length * cos(rad)    (BGI y grows downwards)
 *
 *  The actual rasterisation is delegated to drawBresenhamLine(), so the
 *  hand is a genuine Bresenham stroke, not a BGI line().
 * ======================================================================== */
void drawHand(int xc, int yc, double angle, double length, int color)
{
    double rad = angle * PI / 180.0;
    int x2 = xc + iround(length * sin(rad));
    int y2 = yc - iround(length * cos(rad));

    drawBresenhamLine(xc, yc, x2, y2, color);
}

/* ==========================================================================
 *  drawDigitalTime()
 *  --------------------------------------------------------------------------
 *  Print the 24-hour time (HH:MM:SS) centred below the clock.
 *
 *  outtextxy() is BGI's bitmap-font text output and is explicitly allowed
 *  by the assignment. Zero padding keeps the string width constant so the
 *  centred text never "jitters" horizontally as the digits change.
 * ======================================================================== */
void drawDigitalTime(const struct tm *t)
{
    char buf[16];

    sprintf(buf, "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);

    setcolor(TEXT_COLOR);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    settextjustify(CENTER_TEXT, TOP_TEXT);
    outtextxy(CX, CY + RADIUS + 30, buf);
}
