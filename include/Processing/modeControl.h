#pragma once
#include "system_types.h"

//set default mode and timer value
void modeControlBegin();

//call every loop to update the mode details
void modeDetailUpdate();

//returns the current mode
modeName getMode();

//returns the set time in seconds
unsigned long getTimerSeconds();

//returns true briefly after mode, timer up, timer down is pressed
bool modeSettingIsActive();
