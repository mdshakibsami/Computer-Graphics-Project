#include <graphics.h>

#ifdef _SDL_BGI_H

#include <SDL2/SDL.h>
#else
#include <conio.h>
#include <dos.h>
#endif

#include <time.h>
#include <stdio.h>

#include "clock_config.h"
#include "clockface.h"
#include "drawing.h"

#ifdef _SDL_BGI_H

static volatile int g_close_requested = 0;

static int clockEventFilter(void *userdata, SDL_Event *event)
{
    (void)userdata;

    if (event->type == SDL_QUIT ||
        (event->type == SDL_WINDOWEVENT &&
         event->window.event == SDL_WINDOWEVENT_CLOSE)) {
        g_close_requested = 1;
    }

    return 1;
}
#endif

int main(void)
{
    int gd = DETECT;
    int gm;
#ifdef _SDL_BGI_H
    char path[] = "";
#else
    char path[] = BGI_PATH;
#endif
    time_t now;
    struct tm *lt;
    double hourAngle, minuteAngle, secondAngle;

#ifdef _SDL_BGI_H

    SDL_setenv("SDL_VIDEODRIVER", "x11", 0);
    SDL_setenv("SDL_VIDEO_X11_XINPUT2", "0", 1);

    gd = SDL;
    gm = SDL_640x480;
    initgraph(&gd, &gm, path);
    sdlbgifast();
    SDL_SetEventFilter(clockEventFilter, 0);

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

    setbkcolor(WHITE);
    cleardevice();

#ifdef _SDL_BGI_H
    while (!g_close_requested && !kbhit()) {
#else
    while (!kbhit()) {
#endif
        cleardevice();

        time(&now);
        lt = localtime(&now);

        secondAngle = (double)lt->tm_sec * 6.0;

        minuteAngle = (double)lt->tm_min * 6.0
                    + (double)lt->tm_sec * 0.1;

        hourAngle   = (double)(lt->tm_hour % 12) * 30.0
                    + (double)lt->tm_min * 0.5
                    + (double)lt->tm_sec * (0.5 / 60.0);

        drawProjectTitle();
        drawThickCircle(CX, CY, RADIUS, DIAL_THICKNESS, DIAL_COLOR);
        drawTickMarks(CX, CY, RADIUS, TICK_COLOR);
        drawHourNumbers(CX, CY, NUM_RADIUS, TEXT_COLOR);

        drawHand(CX, CY, hourAngle,   HOUR_LEN, HOUR_COLOR);
        drawHand(CX, CY, minuteAngle, MIN_LEN,  MIN_COLOR);
        drawHand(CX, CY, secondAngle, SEC_LEN,  SEC_COLOR);

        drawDigitalTime(lt);

#ifdef _SDL_BGI_H
        refresh();
#endif
        delay(1000);
    }

#ifdef _SDL_BGI_H
    if (!g_close_requested)
        getch();
#else
    getch();
#endif
    closegraph();
    return 0;
}
