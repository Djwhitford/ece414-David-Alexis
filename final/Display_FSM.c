/*
 * Authors: Alexis and David
 * C file for the Screen Display Finite State Machine (FSM)
 * of our timing system.
 */

#include "Display_FSM.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "hardware/gpio.h"

#include "userInterface.h"
#include "ts_lcd.h"
#include "timer.h"


screen_t current_state = STATE_INIT;

static screen_t last_displayed_state = STATE_INIT;

uint32_t start_time = 0;
uint32_t elapsed_time = 0;

// Breakbeam sensor variables
static bool previous_beam_state = false;
static bool beam_event = false;

// Time when the system entered the stopped screen
static uint32_t stopped_timestamp = 0;

void breakbeam_init(void)
{
    gpio_init(beamPin);
    gpio_set_dir(beamPin, GPIO_IN);
    gpio_pull_up(beamPin);
}

void sensor_init(void)
{
    breakbeam_init();

    // Read the initial breakbeam condition
    previous_beam_state = (gpio_get(beamPin) == 0);

    beam_event = false;
}

void sensor_tick(void)
{
    // The breakbeam is active when the signal is LOW
    bool beam_blocked = (gpio_get(beamPin) == 0);

    // Detect a new interruption of the beam
    if (beam_blocked && !previous_beam_state)
    {
        beam_event = true;
    }

    previous_beam_state = beam_blocked;
}

void timing_init(void)
{
    start_time = 0;
    elapsed_time = 0;
    stopped_timestamp = 0;
    beam_event = false;
}

void timing_tick(void)
{
    if (beam_event)
    {
        beam_event = false;

        // First interruption starts the timer
        if (current_state == STARTING_SCREEN)
        {
            start_time = timer_read();
            elapsed_time = 0;

            current_state = RUNNING_SCREEN;
        }

        // Second interruption stops the timer
        else if (current_state == RUNNING_SCREEN)
        {
            elapsed_time = timer_elapsed_ms(start_time, timer_read());

            stopped_timestamp = time_us_32();

            current_state = STOPPED_SCREEN;
        }
    }

    // Continuously update elapsed time while running
    if (current_state == RUNNING_SCREEN)
    {
        elapsed_time = timer_elapsed_ms(start_time, timer_read());
    }
}



void display_init(void)
{
    last_displayed_state = STATE_INIT;
}

void display_tick(void)
{
    display_FSM(0);
}


void display_FSM(int screen)
{
   
    (void)screen;

    switch (current_state)
    {
        case STATE_INIT:

            current_state = STARTING_SCREEN;

            break;


        case STARTING_SCREEN:

            if (last_displayed_state != STARTING_SCREEN)
            {
                displayStartingScreen();

                last_displayed_state = STARTING_SCREEN;
            }

            break;


        case RUNNING_SCREEN:

            if (last_displayed_state != RUNNING_SCREEN)
            {
                displayRunningScreen();

                last_displayed_state = RUNNING_SCREEN;
            }

            displayRunningTime(elapsed_time);

            break;


        case STOPPED_SCREEN:

            if (last_displayed_state != STOPPED_SCREEN)
            {
                displayStoppedScreen();
                displayStoppedTime(elapsed_time);

                last_displayed_state = STOPPED_SCREEN;
            }

            // Wait 5 seconds without blocking the scheduler
            if ((uint32_t)(time_us_32() - stopped_timestamp) >= 5000000)
            {
                current_state = RESULTS_SCREEN;
            }

            break;


        case RESULTS_SCREEN:

            if (last_displayed_state != RESULTS_SCREEN)
            {
                displayResultsScreen();
                displayResultsTime(elapsed_time);

                last_displayed_state = RESULTS_SCREEN;
            }

            {
                uint16_t touch_x;
                uint16_t touch_y;

                if (get_ts_lcd(&touch_x, &touch_y))
                {
                    // Return to the starting screen
                    current_state = STARTING_SCREEN;

                    // Force the starting screen to redraw
                    last_displayed_state = STATE_INIT;
                }
            }

            break;


        default:

            current_state = STATE_INIT;

            break;
    }
}
void setBreakbeamActivated(bool activated)
{
    // Simulate a new beam interruption when activated
    if (activated)
    {
        beam_event = true;
    }
}
