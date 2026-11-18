
/*
* Authors: Alexis and David
* Main program for touchscreen display and timing system.
*/

#include <stdio.h>
#include <stdint.h>
#include "pico/stdlib.h"
#include "UserInterface.h"
#include "TFTMaster.h"
#include "TouchScreen.h"
#include "ts_lcd.h"
#include "Display_FSM.h"
#include "timer.h"

int main() {

    //input/output
    stdio_init_all();

    // Initialize LCD
    tft_init_hw();
    tft_begin();
    tft_setRotation(3);

    // Initialize touchscreen
    ts_lcd_init();
    sleep_ms(500);
    uint32_t last_time = 0;

    // Initialize breakbeam
    breakbeam_init();
   
    int setDistance = 400; // Set the distance for speed calculation (in meters)

    // Draw display screen
       

        while (true) {
            // Report the current sensor level (assuming HIGH means activated).

            // Update display based on current state
            display_FSM(0);

        
       }
        
    return 0;
}
