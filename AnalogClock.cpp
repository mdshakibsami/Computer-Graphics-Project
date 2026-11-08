/* ============================================================================
 *  ANALOG CLOCK PROJECT
 *  ---------------------------------------------------------------------------
 *  Platform : Turbo C++ 3.0 (16-bit DOS), BGI graphics.h
 *  File     : AnalogClock.cpp  (program entry point)
 *
 *  FILE LAYOUT
 *  -----------
 *      clock_config.h   : project title, geometry, colours and BGI path
 *      drawing.h/.cpp   : Bresenham line, midpoint circle, thick border
 *      clockface.h/.cpp : title, ticks, hour numbers, hands, digital time
 *      AnalogClock.cpp  : BGI/SDL setup, event handling and the main loop
 *
 *  ACADEMIC CONSTRAINT
 *  -------------------
 *  BGI's built-in line() and circle() are deliberately NOT used. Every stroke
 *  is rasterised pixel by pixel with putpixel() in drawing.cpp:
 *      - drawBresenhamLine()  : Bresenham's integer line algorithm
 *      - drawMidpointCircle() : Midpoint circle algorithm, 8-way symmetry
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
 *      1. Create a project and add AnalogClock.cpp, drawing.cpp and
 *         clockface.cpp to it.
 *      2. Options -> Directories:
 *             include   C:\TURBOC3\INCLUDE
 *             libraries C:\TURBOC3\LIB
 *             BGI       C:\TURBOC3\BGI
 *         If your installation lives in C:\TC, edit BGI_PATH in clock_config.h.
 *      3. Compile with Alt+F9, run with Ctrl+F9. Any key exits.
 *
 *  BUILD (modern BGI, optional)
 *  ----------------------------
 *      SDL_bgi/Linux : g++ AnalogClock.cpp drawing.cpp clockface.cpp \
 *                          -o AnalogClock -lSDL_bgi -lSDL2 -lm
 *      WinBGIm/MinGW : link the same three .cpp files with
 *                      -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
 *                      (use initwindow(640,480,PROJECT_TITLE) in main)
 *
 *  NOTE ON SMOOTHNESS
 *  ------------------
 *      cleardevice() wipes the whole frame and then the title, dial, ticks,
 *      hour numbers and all three hands are redrawn, so no ghosting is ever
 *      visible. The cost is roughly 1.5k putpixel() calls per second, which is
 *      negligible.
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
#include <stdio.h>      /* printf()                                      */

#include "clock_config.h"
#include "clockface.h"
#include "drawing.h"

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
 *  main()
 *  --------------------------------------------------------------------------
 *  Set up BGI, then refresh the clock once per second:
 *      1. clear the frame
 *      2. read the real system time with time() / localtime()
 *      3. compute the three hand angles
 *      4. draw title -> dial -> ticks -> hour numbers -> hands -> digital time
 *      5. delay(1000)
 *  The loop ends as soon as any key is pressed or the window is closed.
 * ======================================================================== */
int main(void)
{
    int gd = DETECT;                /* let BGI pick the best driver        */
    int gm;                         /* driver-selected mode                */
#ifdef _SDL_BGI_H
    char path[] = "";               /* SDL_bgi needs a writable char array */
#else
    char path[] = BGI_PATH;         /* Turbo C++ BGI directory             */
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

    /* Give the window a real project title instead of SDL_bgi's default. */
    {
        char window_title[] = PROJECT_TITLE;
        setwintitle(0, window_title);
    }
#else
    initgraph(&gd, &gm, path);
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
        drawProjectTitle();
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
