//system types

#pragma once
#include <Arduino.h>

//fault states
typedef enum {
    fault_none,
    fault_reservoirEmpty,
    fault_tankfull,
    fault_pumpTimeout,
    fault_dryRun,
    fault_sensorFailure
} faultStateName;

//pump states
typedef enum {
    state_idle,                         //auto disabled, manual operation stopped
    state_running,                      //pump running
    state_paused,                       //user paused system + pump off
    state_fault,                        //fault detected + pump stopped
    state_standby                       //auto enables but tank is full
} stateName;

//button states
typedef struct {
    uint8_t pin;
    bool rawPressed;                    //raw input value
    bool isPressed;                     //after debounce
    bool wasPressed;                    //after debounce
    unsigned long lastRawChangeTime;
    unsigned long pressedStartTime;
    bool longPressReported;
    bool longPressTriggered;
} button;

//mode names
typedef enum {
    mode_auto,
    mode_bypass,
    mode_timer
} modeName;
