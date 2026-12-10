
/*
 * Authors: Alexis and David
 * Main program for touchscreen display and timing system.
 */

#include <stdio.h>
#include <stdint.h>

#include "pico/stdlib.h"
#include "hardware/timer.h"

#include "UserInterface.h"
#include "TFTMaster.h"
#include "TouchScreen.h"
#include "ts_lcd.h"
#include "Display_FSM.h"
#include "timer.h"


// Task periods in microseconds
#define SENSOR_PERIOD_US  1000
#define TIMING_PERIOD_US  10000
#define DISPLAY_PERIOD_US 50000


int main(void)
{
    // Initialize standard input/output
    stdio_init_all();


    // Initialize LCD
    tft_init_hw();
    tft_begin();
    tft_setRotation(3);


    // Initialize touchscreen
    ts_lcd_init();

    // Allow hardware to initialize
    sleep_ms(500);


    // Initialize scheduler tasks
    sensor_init();
    timing_init();
    display_init();


    // Set initial scheduler timestamps
    uint32_t sensor_last = time_us_32();
    uint32_t timing_last = time_us_32();
    uint32_t display_last = time_us_32();


    // Main cooperative scheduler
    while (true)
    {
        uint32_t current_time = time_us_32();


        // Task 1: Read breakbeam sensor every 1 ms
        if ((uint32_t)(current_time - sensor_last) >= SENSOR_PERIOD_US)
        {
            sensor_last += SENSOR_PERIOD_US;
            sensor_tick();
        }


        // Task 2: Update timing system every 10 ms
        if ((uint32_t)(current_time - timing_last) >= TIMING_PERIOD_US)
        {
            timing_last += TIMING_PERIOD_US;
            timing_tick();
        }


        // Task 3: Update display every 50 ms
        if ((uint32_t)(current_time - display_last) >= DISPLAY_PERIOD_US)
        {
            display_last += DISPLAY_PERIOD_US;
            display_tick();
        }
    }

    return 0;
}
