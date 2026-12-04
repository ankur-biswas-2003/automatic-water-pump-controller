#pragma once

//Call once in setup() to initialize the buzzer pin.
void buzzerBegin();

//Call continuously inside loop() to run buzzer patterns without delay().
void buzzerUpdate();

//Play one short beep after a normal button press.
void buzzerPlayButtonPress();

//Play three short beeps when the Timer-mode countdown finishes.
void buzzerPlayTimerFinished();

//Turn repeating fault alarm on or off.
void buzzerSetFaultActive(bool active);
