#ifndef DISPLAY_FSM_H
#define DISPLAY_FSM_H

#include <stdbool.h>
#include <stdint.h>

/* GPIO pin position for breakbeam */
#define beamPin 13

typedef enum {
    STATE_INIT,
    STARTING_SCREEN,
    RUNNING_SCREEN,
    STOPPED_SCREEN,
    RESULTS_SCREEN
} screen_t;

/* Shared state variables */
extern screen_t current_state;
extern uint32_t elapsed_time;

/* Display state machine */
void display_FSM(int screen);

/* Breakbeam sensor initialization */
void breakbeam_init(void);

/* Scheduler task initialization functions */
void sensor_init(void);
void timing_init(void);
void display_init(void);

/* Scheduler task tick functions */
void sensor_tick(void);
void timing_tick(void);
void display_tick(void);

/* Existing testing functions */
void testBreakbeam(void);
void setBreakbeamActivated(bool activated);

#endif
