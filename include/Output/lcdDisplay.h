#pragma once
#include "system_types.h"

typedef struct {
    modeName currentMode;
    bool pumpIsRunning;
    bool tankIsFull;
    bool reservoirIsfull;
    unsigned long pumpRuntimeSeconds;
    stateName currentState;
    faultStateName activeFault;
    unsigned long timerRemainingSeconds;
    unsigned long timerSetSeconds;
} displayData;

//call at startup once to initialize the display
void lcdDisplayBegin();

//call at every loop to update the lcd
void lcdDisplayUpdate(const displayData& data);

//turns of display backlight, if no interaction for 30sec
void lcdbacklightTimeout();
