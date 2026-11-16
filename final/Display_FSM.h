#ifndef DISPLAY_FSM_H
#define DISPLAY_FSM_H

#include <stdbool.h>
#include <stdint.h>

/*GPIO pin position for breakbeam */
#define beamPin 13

typedef enum {
    STATE_INIT,
    STARTING_SCREEN,
    RUNNING_SCREEN,
    STOPPED_SCREEN,
    RESULTS_SCREEN,
} screen_t;

void display_FSM(int screen);

void breakbeam_init(void);

void testBreakbeam(void);

void setBreakbeamActivated(bool activated);

#endif