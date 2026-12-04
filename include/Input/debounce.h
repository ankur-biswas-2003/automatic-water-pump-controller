#pragma once
#include "system_types.h"
#include <Arduino.h>

//initialize the button, save pin, set input_pullup
void buttonBegin(button& currentButton, uint8_t pin);

//call this continuously inside loop() to update the button state
void buttonUpdate(button& currentButton);

//returns true if the button was pressed
bool buttonWasPressed(const button& currentButton);

//returns true if the button was released
bool buttonWasReleased(const button& currentButton);

//returns true continuously when the button is pressed and held
bool buttonIsPressed(const button& currentButton);

//returns true if button was long pressed
bool buttonLongPressed(const button& currentButton);
