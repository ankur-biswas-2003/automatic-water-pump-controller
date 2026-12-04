// configuration file
#pragma once
#include <Arduino.h>

//pin assignment
const int startButtonPin = 2;                           //start + stop button
const int pauseButtonPin = 3;                           //pause + long press reset button
const int modeSelectorButtonPin = 4;                    //selects modes- auto, bypass, timer
const int timerUpButtonPin = 5;                         //increments the time set value in timer mode
const int timerDownButtonPin = 6;                       //decrements the time set value in timer mode
const int RelayPin = 7;                                 //controls the relay, which eventually controlls pump
const int pumpLedPin = 8;                               //turns on when pump is running
const int faultLedPin = 9;                              //blinks during fault
const int reservoirFullLedPin = 10;                     //glows when reservoir is full
const int reservoirEmptyLedPin = 11;                    //glows on when reservoir is empty
const int tankEmptyLedPin = 12;                         //glows on when tank is empty
const int tankFullLedPin = 13;                          //glows on when tank is full
const int reservoirSensorPin = A0;
const int tankSensorPin = A1;
const int buzzerPin = A2;

//timing settings (in ms)
const unsigned long buttonDebounceTime = 20;            //debounce interval before accepting the stable value as input
const unsigned long buttonLongPressTime = 3000;         //for buttons with long press modes, the time interval
const unsigned long lcdPageChangeTime = 3000;           //3s gat before changing the lcd page
const unsigned long sensorDebounceTime = 1000;          //1s wait before finalizing the sensor reading
const unsigned long pumpMaxRuntimeSeconds = 660;
const unsigned long lcdBacklightTimeoutMs = 30000;

//relay settings
const bool relayOnLevel = HIGH;                         //relay on when high signal given
const bool relayOffLevel = LOW;                         //relay off when low signal given

//lcd settings
const int lcdI2cAddress = 0x27;
const int lcdRows = 2;
const int lcdColumns = 16;
const unsigned long lcdSettingHoldTime = 3000UL;        //keep setting screen visible for 3 seconds

//timer settings
const unsigned long timerDefaultSeconds = 600;          //default timer runtime= 10min
const unsigned long timerStepSeconds = 60;              //1 min step size
const unsigned long timerMinimumSeconds = 60;           //minimum value= 1min
const unsigned long timerMaximumSeconds = 600;          //max value= 10min
const unsigned long lcdPageHoldTimeSeconds = 300;

//sensor Settings
const bool reservoirEmptyLevel = LOW;
const bool tankFullLevel = HIGH;
