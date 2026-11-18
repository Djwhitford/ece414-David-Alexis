/*
* H file for the user interface of the timer.
*Authors Alexis and Davidd
*/
#ifndef USER_INTERFACE_H
#define USER_INTERFACE_H


//Updates the bottom display screen
void displayStartingScreen(void);
void displayRunningScreen(void);
void displayRunningTime(uint32_t elapsedTime);
void displayStoppedScreen(void);
void displayResultsScreen(void);
void displayResultsTime(uint32_t elapsedTime);
void displayStoppedTime(uint32_t elapsedTime);
void calcSpeed(uint32_t elapsedTime, int setDistance);

int getTouch(void); 

#endif // USER_INTERFACE_H

