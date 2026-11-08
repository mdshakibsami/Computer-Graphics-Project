/* ============================================================================
 *  CLOCK CONFIGURATION
 *  ---------------------------------------------------------------------------
 *  Project : Analog Clock Project
 *  File    : clock_config.h
 *
 *  Every tunable value lives here: the project title, clock geometry, hand
 *  lengths, colours and the Turbo C++ BGI directory. The drawing modules read
 *  these macros, so changing the clock's look never requires touching the
 *  algorithms themselves.
 *
 *  Include <graphics.h> before this header so the BGI colour names below are
 *  defined.
 * ==========================================================================*/

#ifndef CLOCK_CONFIG_H
#define CLOCK_CONFIG_H

/* Title shown at the top of the clock and in the SDL window title bar.
 * Keep it short enough to fit the 640-pixel-wide canvas at TITLE_SIZE. */
#define PROJECT_TITLE "Analog Clock Project"

/* Directory that holds EGAVGA.BGI for Turbo C++ 3.0. */
#define BGI_PATH "C:\\TURBOC3\\BGI"

/* PI is not guaranteed by old Turbo C++ headers; define it only if missing. */
#ifndef PI
#define PI 3.14159265358979323846
#endif

/* Clock centre and dial radius (640 x 480 canvas). */
#define CX      320
#define CY      240
#define RADIUS  170

/* Tick lengths: normal ticks and the longer 12 / 3 / 6 / 9 ticks. */
#define TICK_INNER       (RADIUS - 12)
#define TICK_INNER_MAJOR (RADIUS - 22)

/* Hand lengths: hour shortest, minute medium, second longest. */
#define HOUR_LEN    88
#define MIN_LEN    112
#define SEC_LEN    158

/* Radius at which the 1..12 labels are centred, and border thickness. */
#define NUM_RADIUS  (RADIUS - 36)
#define DIAL_THICKNESS 6

/* Project-title placement and text scale. */
#define TITLE_Y     12
#define TITLE_SIZE   3

/* BGI colours: dark strokes on a white background. */
#define DIAL_COLOR  BLACK
#define TICK_COLOR  DARKGRAY
#define HOUR_COLOR  BLUE
#define MIN_COLOR   GREEN
#define SEC_COLOR   RED
#define TEXT_COLOR  BLACK

#endif /* CLOCK_CONFIG_H */
