#pragma once
#include "debounce.h"
#include <Arduino.h>

//initializes the buttons
void buttonsBegin();

//updates / debounces every buttons, to be called once per loop
void buttonsUpdate();

//returns true if start button was pressed
bool wasStartButtonPressed();

//returns true if pause button pressed
bool wasPauseButtonPressed();

//returns true if pause button was long pressed
bool wasPauseButtonLongPressed();

//returns true if mode selector button pressed
bool wasModeButtonPressed();

//returns true if timer up button pressed
bool wasTimerUpButtonPressed();

//returns true if timer down button pressed
bool wasTimerDownButtonPressed();
