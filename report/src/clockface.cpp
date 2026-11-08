#include <graphics.h>
#include <math.h>
#include <stdio.h>
#include <time.h>

#include "clock_config.h"
#include "clockface.h"
#include "drawing.h"

void drawProjectTitle(void)
{
    char title[] = PROJECT_TITLE;

    setcolor(TEXT_COLOR);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, TITLE_SIZE);
    settextjustify(CENTER_TEXT, TOP_TEXT);
    outtextxy(CX, TITLE_Y, title);
}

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

        ox = iround(cos(rad));
        oy = iround(sin(rad));
        drawBresenhamLine(x1 + ox, y1 + oy, x2 + ox, y2 + oy, color);
    }
}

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

void drawHand(int xc, int yc, double angle, double length, int color)
{
    double rad = angle * PI / 180.0;
    int x2 = xc + iround(length * sin(rad));
    int y2 = yc - iround(length * cos(rad));

    drawBresenhamLine(xc, yc, x2, y2, color);
}

void drawDigitalTime(const struct tm *t)
{
    char buf[16];

    sprintf(buf, "%02d:%02d:%02d", t->tm_hour, t->tm_min, t->tm_sec);

    setcolor(TEXT_COLOR);
    settextstyle(DEFAULT_FONT, HORIZ_DIR, 2);
    settextjustify(CENTER_TEXT, TOP_TEXT);
    outtextxy(CX, CY + RADIUS + 30, buf);
}
