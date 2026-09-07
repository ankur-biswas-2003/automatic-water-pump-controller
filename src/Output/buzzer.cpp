#include "Output/buzzer.h"
#include "config.h"
#include <Arduino.h>

//The possible one-time buzzer patterns.
typedef enum {
    buzzer_pattern_none,
    buzzer_pattern_button_press,
    buzzer_pattern_timer_finished
} buzzerPatternName;

static buzzerPatternName currentPattern = buzzer_pattern_none; //Current one-time pattern.
static bool faultAlarmActive = false;                           //True while a fault must beep repeatedly.
static bool buzzerIsOn = false;                                 //Stores current physical buzzer output.
static unsigned long patternStartTime = 0;                       //When current one-time pattern began.
static unsigned long faultCycleStartTime = 0;                    //When the current fault-beep cycle began.

//Turn the buzzer ON or OFF only if its state actually changes.
static void buzzerSetOutput(bool shouldBeOn) {

    if (shouldBeOn == buzzerIsOn) {                              //Output is already correct.
        return;
    }

    buzzerIsOn = shouldBeOn;                                     //Remember the new output state.
    digitalWrite(buzzerPin, shouldBeOn ? HIGH : LOW);            //Control active buzzer.
}

//Initialize buzzer safely in OFF state.
void buzzerBegin() {

    pinMode(buzzerPin, OUTPUT);                                  //A2 is used as output.
    buzzerSetOutput(false);                                      //Buzzer must start OFF.

    currentPattern = buzzer_pattern_none;                        //No normal beep at startup.
    faultAlarmActive = false;                                    //No fault at startup.
    patternStartTime = millis();                                 //Initialize timing reference.
    faultCycleStartTime = millis();                              //Initialize fault timing reference.
}

//Request one short beep for a button press.
void buzzerPlayButtonPress() {

    if (faultAlarmActive) {                                      //Fault alarm has higher priority.
        return;
    }

    currentPattern = buzzer_pattern_button_press;                //Select button-beep pattern.
    patternStartTime = millis();                                 //Start timing this beep.
}

//Request three short beeps after timer reaches zero.
void buzzerPlayTimerFinished() {

    if (faultAlarmActive) {                                      //Fault alarm has higher priority.
        return;
    }

    currentPattern = buzzer_pattern_timer_finished;              //Select timer-finished pattern.
    patternStartTime = millis();                                 //Start timing this pattern.
}

//Enable or disable the repeating fault alarm.
void buzzerSetFaultActive(bool active) {

    if (active == faultAlarmActive) {                            //No change needed.
        return;
    }

    faultAlarmActive = active;                                   //Save new fault-alarm state.

    if (faultAlarmActive) {
        currentPattern = buzzer_pattern_none;                    //Fault alarm cancels normal beeps.
        faultCycleStartTime = millis();                          //Start fault beep cycle now.
    }
    else {
        buzzerSetOutput(false);                                  //Ensure buzzer is silent after fault clears.
    }
}

//Update buzzer timing without using delay().
void buzzerUpdate() {

    const unsigned long now = millis();                          //Read current time once.

    if (faultAlarmActive) {                                      //Fault alarm: 200 ms ON, 800 ms OFF.

        const unsigned long faultElapsed = now - faultCycleStartTime;

        if (faultElapsed >= 1000UL) {                            //One complete 1-second cycle ended.
            faultCycleStartTime = now;                           //Start a fresh fault-beep cycle.
        }

        buzzerSetOutput((now - faultCycleStartTime) < 200UL);    //ON for first 200 ms only.
        return;                                                  //Fault has priority over other patterns.
    }

    const unsigned long elapsed = now - patternStartTime;        //Time since one-time pattern began.

    if (currentPattern == buzzer_pattern_button_press) {

        buzzerSetOutput(elapsed < 100UL);                        //One 100 ms beep.

        if (elapsed >= 100UL) {
            currentPattern = buzzer_pattern_none;                //Pattern is complete.
        }
    }
    else if (currentPattern == buzzer_pattern_timer_finished) {

        const bool shouldBeOn =
            (elapsed < 100UL) ||                                 //First beep: 0–100 ms.
            (elapsed >= 200UL && elapsed < 300UL) ||             //Second beep: 200–300 ms.
            (elapsed >= 400UL && elapsed < 500UL);               //Third beep: 400–500 ms.

        buzzerSetOutput(shouldBeOn);                             //Apply calculated pattern.

        if (elapsed >= 500UL) {
            currentPattern = buzzer_pattern_none;                //Three-beep pattern finished.
        }
    }
    else {
        buzzerSetOutput(false);                                  //No pattern: keep silent.
    }
}