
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

    ts_lcd_init();

    sleep_ms(500);

    sensor_init();
    timing_init();
    display_init();


    uint32_t sensor_last = time_us_32();
    uint32_t timing_last = time_us_32();
    uint32_t display_last = time_us_32();


    while (true)
    {
        uint32_t current_time = time_us_32();

        if ((uint32_t)(current_time - sensor_last) >= SENSOR_PERIOD_US)
        {
            sensor_last += SENSOR_PERIOD_US;
            sensor_tick();
        }


        if ((uint32_t)(current_time - timing_last) >= TIMING_PERIOD_US)
        {
            timing_last += TIMING_PERIOD_US;
            timing_tick();
        }


        if ((uint32_t)(current_time - display_last) >= DISPLAY_PERIOD_US)
        {
            display_last += DISPLAY_PERIOD_US;
            display_tick();
        }
    }

    return 0;
}
