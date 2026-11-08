/* ============================================================================
 *  INTERACTIVE ANALOG CLOCK
 *  ---------------------------------------------------------------------------
 *  Platform : Turbo C++ 3.0 (16-bit DOS), BGI graphics.h
 *  File     : AnalogClock.cpp
 *
 *  ACADEMIC CONSTRAINT
 *  -------------------
 *  BGI's built-in line() and circle() are deliberately NOT used. Every stroke
 *  below (dial, ticks, hands) is rasterised pixel by pixel with putpixel():
 *      - drawBresenhamLine()  : Bresenham's integer line algorithm
 *      - drawMidpointCircle() : Midpoint circle algorithm, 8-way symmetry
 *
 *  ALGORITHM SUMMARY
 *  -----------------
 *  Bresenham line:
 *      err = dx - dy; at every step the sign of the doubled error selects
 *      the next pixel, so the whole line is drawn with integer maths only.
 *      The sx / sy direction signs make it work in all eight octants.
 *  Midpoint circle:
 *      Start at (0, r) with decision parameter p = 1 - r. Increase x, then
 *      either keep y or decrement it depending on p, and mirror each computed
 *      point into the other seven octants.
 *
 *  ANGLE CONVENTION (important)
 *  ----------------------------
 *      0 degrees = 12 o'clock, angles grow clockwise:
 *          x = xc + len * sin(rad)
 *          y = yc - len * cos(rad)     (minus: BGI y axis grows downward)
 *      Example: 90 deg -> (xc + len, yc), i.e. 3 o'clock.
 *
 *  BUILD (Turbo C++ 3.0)
 *  ---------------------
 *      1. Save this file as AnalogClock.cpp.
 *      2. Options -> Directories:
 *             include   C:\TURBOC3\INCLUDE
 *             libraries C:\TURBOC3\LIB
 *             BGI       C:\TURBOC3\BGI
 *         If your installation lives in C:\TC, edit BGI_PATH below.
 *      3. Compile with Alt+F9, run with Ctrl+F9. Any key exits.
 *
 *  BUILD (modern BGI, optional)
 *  ----------------------------
 *      WinBGIm/MinGW : g++ AnalogClock.cpp -o AnalogClock.exe
 *                      -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
 *                      (use initwindow(640,480,"Clock") instead of initgraph)
 *      SDL_bgi/Linux : g++ AnalogClock.cpp -o AnalogClock -lSDL_bgi -lSDL2
 *
 *  NOTE ON SMOOTHNESS
 *  ------------------
 *      cleardevice() wipes the whole frame and then the dial, ticks and all
 *      three hands are redrawn, so no ghosting is ever visible. The cost is
 *      roughly 1.5k putpixel() calls per second, which is negligible.
 * ==========================================================================*/

#include <graphics.h>   /* BGI drawing primitives                        */

#ifdef _SDL_BGI_H
/* SDL_bgi declares delay(), kbhit() and getch() itself, and Linux has no
 * <conio.h> or <dos.h>. The Turbo C++ path below stays untouched.          */
#include <SDL2/SDL.h>   /* SDL_SetEventFilter() for the close button      */
#else
#include <conio.h>      /* kbhit(), getch()                              */
#include <dos.h>        /* delay()                                       */
#endif

#include <time.h>       /* time(), localtime(), struct tm                */
#include <math.h>       /* sin(), cos()                                  */
#include <stdio.h>      /* sprintf()                                     */
#include <stdlib.h>     /* abs()                                         */

/* --------------------------------------------------------------------------
 *  Configuration
 * ------------------------------------------------------------------------ */

/* Directory that holds EGAVGA.BGI. Change to "C:\\TC\\BGI" if needed. */
#define BGI_PATH "C:\\TURBOC3\\BGI"

/* PI is not guaranteed by old Turbo C++ headers; define it only if missing. */
#ifndef PI
#define PI 3.14159265358979323846
#endif

#define CX      320                 /* clock centre X                     */
#define CY      240                 /* clock centre Y                     */
#define RADIUS  170                 /* dial radius in pixels              */

#define TICK_INNER       (RADIUS - 12)  /* inner end of a normal hour tick */
#define TICK_INNER_MAJOR (RADIUS - 22)  /* inner end at 12, 3, 6, 9        */

#define HOUR_LEN    88              /* shortest hand                      */
#define MIN_LEN    112              /* stops short of the hour numbers    */
#define SEC_LEN    158              /* longest hand                       */

#define NUM_RADIUS  (RADIUS - 36)   /* centre of the 1..12 labels         */
#define DIAL_THICKNESS 4            /* bold outer border, in pixels       */

/* Dark colours on a white background, so every stroke stays readable. */
#define DIAL_COLOR  BLACK
#define TICK_COLOR  DARKGRAY
#define HOUR_COLOR  BLUE
#define MIN_COLOR   GREEN
#define SEC_COLOR   RED
#define TEXT_COLOR  BLACK

/* --------------------------------------------------------------------------
 *  iround() - round a double to the nearest int (Turbo C++ has no round()).
 *  Handles negative values symmetrically so mirror-image angles stay exact.
 * ------------------------------------------------------------------------ */
static int iround(double v)
{
    return (int)(v >= 0.0 ? v + 0.5 : v - 0.5);
}

#ifdef _SDL_BGI_H
/* --------------------------------------------------------------------------
 *  Window-close handling (SDL_bgi only)
 *  --------------------------------------------------------------------------
 *  SDL_bgi's delay() pumps SDL events and silently consumes the window-close
 *  event, so a plain while (!kbhit()) loop can outlive the window. This event
 *  filter only raises a flag (it keeps the event in the queue), and the main
 *  loop checks that flag on every iteration.
 * ------------------------------------------------------------------------ */
static volatile int g_close_requested = 0;

static int clockEventFilter(void *userdata, SDL_Event *event)
{
    (void)userdata;

    if (event->type == SDL_QUIT ||
        (event->type == SDL_WINDOWEVENT &&
         event->window.event == SDL_WINDOWEVENT_CLOSE)) {
        g_close_requested = 1;
    }

    return 1;                   /* keep the event for SDL_bgi             */
}
#endif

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
 *  Draw a bolder dial border by plotting several concentric midpoint circles.
 *  Every ring is still rasterised with putpixel(), so the assignment rule is
 *  respected; only the radius changes from one ring to the next.
 * ======================================================================== */
void drawThickCircle(int xc, int yc, int r, int thickness, int color)
{
    int i;

    for (i = 0; i < thickness; ++i)
        drawMidpointCircle(xc, yc, r - i, color);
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

/* ==========================================================================
 *  main()
 *  --------------------------------------------------------------------------
 *  Set up BGI, then refresh the clock once per second:
 *      1. clear the frame
 *      2. read the real system time with time() / localtime()
 *      3. compute the three hand angles
 *      4. draw dial -> ticks -> hour numbers -> hands -> digital time
 *      5. delay(1000)
 *  The loop ends as soon as any key is pressed.
 * ======================================================================== */
int main(void)
{
    int gd = DETECT;                /* let BGI pick the best driver        */
    int gm;                         /* driver-selected mode                */
#ifdef _SDL_BGI_H
    char path[] = "";               /* SDL_bgi needs a writable char array */
#endif
    time_t now;
    struct tm *lt;
    double hourAngle, minuteAngle, secondAngle;

#ifdef _SDL_BGI_H
    /* This machine's XWayland setup can hang inside SDL's XInput2 initialisation,
       and the Wayland/libdecor path pulls in GTK3, which aborts on a broken
       GNOME settings schema. The clock is keyboard-only, so X11 without
       XInput2 is the safe combination. These must precede SDL_Init().        */
    SDL_setenv("SDL_VIDEODRIVER", "x11", 0);      /* keep an explicit choice  */
    SDL_setenv("SDL_VIDEO_X11_XINPUT2", "0", 1);  /* disable broken XInput2   */

    /* SDL_bgi: exact 640x480 window; fast mode batches the putpixel calls. */
    gd = SDL;
    gm = SDL_640x480;
    initgraph(&gd, &gm, path);
    sdlbgifast();
    SDL_SetEventFilter(clockEventFilter, 0);
#else
    initgraph(&gd, &gm, BGI_PATH);
#endif
    if (graphresult() != grOk) {
        printf("BGI initialisation failed.\n");
        printf("Check BGI_PATH (currently %s).\n", BGI_PATH);
        return 1;
    }

    setbkcolor(WHITE);              /* clean white paper-like background   */
    cleardevice();

#ifdef _SDL_BGI_H
    while (!g_close_requested && !kbhit()) {    /* key or close button      */
#else
    while (!kbhit()) {              /* animate until a key is pressed      */
#endif
        cleardevice();              /* fresh frame: no ghost hands/text    */

        time(&now);
        lt = localtime(&now);

        /* --- angles ------------------------------------------------------
         * second : 360 / 60            = 6 degrees per second
         * minute : 360 / 60 per minute = 6 deg/min + 0.1 deg per second
         * hour   : 360 / 12 per hour   = 30 deg/hr + 0.5 deg per minute
         *          plus the tiny second contribution for true continuity
         * ---------------------------------------------------------------- */
        secondAngle = (double)lt->tm_sec * 6.0;

        minuteAngle = (double)lt->tm_min * 6.0
                    + (double)lt->tm_sec * 0.1;

        hourAngle   = (double)(lt->tm_hour % 12) * 30.0
                    + (double)lt->tm_min * 0.5
                    + (double)lt->tm_sec * (0.5 / 60.0);

        /* --- static face ------------------------------------------------- */
        drawThickCircle(CX, CY, RADIUS, DIAL_THICKNESS, DIAL_COLOR);
        drawTickMarks(CX, CY, RADIUS, TICK_COLOR);
        drawHourNumbers(CX, CY, NUM_RADIUS, TEXT_COLOR);

        /* --- hands (hour shortest, second longest) ----------------------- */
        drawHand(CX, CY, hourAngle,   HOUR_LEN, HOUR_COLOR);
        drawHand(CX, CY, minuteAngle, MIN_LEN,  MIN_COLOR);
        drawHand(CX, CY, secondAngle, SEC_LEN,  SEC_COLOR);

        /* --- digital readout below the dial ------------------------------ */
        drawDigitalTime(lt);

#ifdef _SDL_BGI_H
        refresh();                  /* present the completed frame         */
#endif
        delay(1000);                /* one full second between frames      */
    }

#ifdef _SDL_BGI_H
    if (!g_close_requested)         /* don't wait for a key on a dead window */
        getch();
#else
    getch();                        /* consume the key that ended the loop */
#endif
    closegraph();
    return 0;
}
