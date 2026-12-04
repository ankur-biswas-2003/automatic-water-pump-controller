#include "Input/buttons.h"
#include "Input/debounce.h"
#include "config.h"

//innitializes all the buttons and parameters of typedef struct {...}button type
static button startButton = {};
static button pauseButton = {};
static button modeSelectorButton = {};
static button timerUpButton = {};
static button timerDownButton = {};

//initializes the buttons
void buttonsBegin() {
    buttonBegin(startButton, startButtonPin);
    buttonBegin(pauseButton, pauseButtonPin);
    buttonBegin(modeSelectorButton, modeSelectorButtonPin);
    buttonBegin(timerUpButton, timerUpButtonPin);
    buttonBegin(timerDownButton, timerDownButtonPin);
}

//updates / debounces every buttons, to be called once per loop
void buttonsUpdate() {
    buttonUpdate(startButton);
    buttonUpdate(pauseButton);
    buttonUpdate(modeSelectorButton);
    buttonUpdate(timerUpButton);
    buttonUpdate(timerDownButton);
}

//returns true if start button was pressed
bool wasStartButtonPressed() {
    return buttonWasPressed(startButton);
}

//returns true if pause button pressed
bool wasPauseButtonPressed() {
    return buttonWasPressed(pauseButton);
}

//returns true if pause button was long pressed
bool wasPauseButtonLongPressed() {
    return buttonLongPressed(pauseButton);
}

//returns true if mode selector button pressed
bool wasModeButtonPressed() {
    return buttonWasPressed(modeSelectorButton);
}

//returns true if timer up button pressed
bool wasTimerUpButtonPressed() {
    return buttonWasPressed(timerUpButton);
}

//returns true if timer down button pressed
bool wasTimerDownButtonPressed() {
    return buttonWasPressed(timerDownButton);
}
