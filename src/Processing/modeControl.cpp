#include "Processing/modeControl.h"
#include "Input/buttons.h"
#include "Processing/faults.h"
#include "config.h"

static modeName currentMode = mode_auto;

static unsigned long timerSeconds = timerDefaultSeconds;
static unsigned long lastSettingChangeTime = 0;

//set default mode and timer value
void modeControlBegin() {
    currentMode = mode_auto;                                //default mode at startup is auto mode
    timerSeconds = timerDefaultSeconds;                     //default timer value is 10min
    lastSettingChangeTime = millis() - lcdSettingHoldTime;  //setting screen not active at startup
}

//call every loop to update the mode details
void modeDetailUpdate() {
    if (faultIsActive()) {                                  //block mode and timer edits while a fault is active
        return;
    }

    const bool modePressed = wasModeButtonPressed();
    const bool timerUpPressed = wasTimerUpButtonPressed();
    const bool timerDownPressed = wasTimerDownButtonPressed();

    if (modePressed) {                                      //auto-> timer-> bypass mode
        lastSettingChangeTime = millis();                   //keep setting screen active briefly
        if (currentMode == mode_auto) currentMode = mode_timer;
        else if (currentMode == mode_timer) currentMode = mode_bypass;
        else currentMode = mode_auto;
    }

    if (currentMode == mode_timer) {                        //timer up button and down button functions
        if (timerUpPressed || timerDownPressed) {
            lastSettingChangeTime = millis();               //keep setting screen active briefly
        }
        if (timerUpPressed) {
            if (timerSeconds <= timerMaximumSeconds - timerStepSeconds) {
                timerSeconds += timerStepSeconds;
            }
        }
        if (timerDownPressed) {
            if (timerSeconds >= timerMinimumSeconds + timerStepSeconds) {
                timerSeconds -= timerStepSeconds;
            }
        }
    }
}

//returns the current mode
modeName getMode() {
    return currentMode;
}

//returns the set time in seconds
unsigned long getTimerSeconds() {
    return timerSeconds;
}

//returns true for short time after any setting button pressed
bool modeSettingIsActive() {
    return (millis() - lastSettingChangeTime < lcdSettingHoldTime);
}
