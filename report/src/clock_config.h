#ifndef CLOCK_CONFIG_H
#define CLOCK_CONFIG_H

#define PROJECT_TITLE "Analog Clock Project"

#define BGI_PATH "C:\\TURBOC3\\BGI"

#ifndef PI
#define PI 3.14159265358979323846
#endif

#define CX      320
#define CY      240
#define RADIUS  170

#define TICK_INNER       (RADIUS - 12)
#define TICK_INNER_MAJOR (RADIUS - 22)

#define HOUR_LEN    88
#define MIN_LEN    112
#define SEC_LEN    158

#define NUM_RADIUS  (RADIUS - 36)
#define DIAL_THICKNESS 6

#define TITLE_Y     12
#define TITLE_SIZE   3

#define DIAL_COLOR  BLACK
#define TICK_COLOR  DARKGRAY
#define HOUR_COLOR  BLUE
#define MIN_COLOR   GREEN
#define SEC_COLOR   RED
#define TEXT_COLOR  BLACK

#endif
