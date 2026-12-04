#include "Output/lcdDisplay.h"
#include "config.h"
#include <LiquidCrystal_I2C.h>
#include "Input/buttons.h"
#include "Processing/faults.h"
#include "Processing/modeControl.h"
#include "Processing/timers.h"

LiquidCrystal_I2C lcd(lcdI2cAddress, lcdColumns, lcdRows);

typedef enum {
    page_mode_pump,
    page_tank_reservoir,
    page_runtime_state,
    page_fault
} lcdPageName;

static lcdPageName currentPage = page_mode_pump;                            //start from first normal page
static unsigned long lastPageChangeTime = 0;                                //save the last page change time
static displayData lastShownData = {};                                      //save the last drawn data
static bool hasShownData = false;
static unsigned long lcdBacklightOnTime = 0;
static bool backlightIsOn = false;
static bool timerSetDisplayActive = false;
static unsigned long timerSetDisplayStartTime = 0;
static bool lastShownTimerSet = false;

static void setBacklight(bool shouldBeOn) {                                 //update backlight only when state changes to avoid flooding I2C
    if (shouldBeOn == backlightIsOn) {
        return;
    }

    backlightIsOn = shouldBeOn;
    if (shouldBeOn) {
        lcd.backlight();
    }
    else {
        lcd.noBacklight();
    }
}

static const char* getModeText(modeName mode) {                             //returns the mode name text
    switch (mode) {
        case mode_auto: return "AUTO";
        case mode_bypass: return "BYPASS";
        case mode_timer: return "TIMER";
        default: return "UNKNOWN";
    }
}

static const char* getStateText(stateName state) {                          //returns the state name text
    switch (state) {
        case state_fault: return "FAULT";
        case state_idle: return "IDLE";
        case state_paused: return "PAUSED";
        case state_running: return "RUNNING";
        case state_standby: return "STANDBY";
        default: return "UNKNOWN";
    }
}

static const char* getFaultText(faultStateName fault) {                     //returns the state name text
    switch (fault) {
        case fault_dryRun: return "PUMP DRY RUN";
        case fault_none: return "NO FAULT";
        case fault_pumpTimeout: return "PUMP TIMEOUT";
        case fault_reservoirEmpty: return "RESERVOIR EMPTY";
        case fault_sensorFailure: return "SENSOR FAILURE";
        case fault_tankfull: return "TANK FULL";
        default: return "UNKNOWN";
    }
}

static void clearRow(int row) {                                             //clears the requested row, by printing 16 spaces
    lcd.setCursor(0, row);
    lcd.print("                ");
}

static void printTwoDigits(unsigned long value) {
    if (value < 10) lcd.print('0');
    lcd.print(value);
}

static void drawModePumpPage(const displayData& data) {                     //page 1: mode name & pump state
    clearRow(0);
    lcd.setCursor(0, 0);
    lcd.print("Mode :");
    lcd.print(getModeText(data.currentMode));

    clearRow(1);
    lcd.setCursor(0, 1);
    lcd.print("Pump :");
    if (data.pumpIsRunning) lcd.print("ON");
    else lcd.print("OFF");
}

static void drawTankReservoirPage(const displayData& data) {                //page 2: reservoir and tank state
    clearRow(0);
    lcd.setCursor(0, 0);
    lcd.print("Resv :");
    if (data.reservoirIsfull) lcd.print("FULL");
    else lcd.print("EMPTY");

    clearRow(1);
    lcd.setCursor(0, 1);
    lcd.print("Tank :");
    if (data.tankIsFull) lcd.print("FULL");
    else lcd.print("EMPTY");
}

static bool shouldShowTimerSet(const displayData& data) {
    if (data.currentMode != mode_timer) {
        return false;
    }

    return (data.timerRemainingSeconds == 0) || timerSetDisplayActive;
}

static void updateTimerSetDisplayState(const displayData& data) {
    if (data.currentMode != mode_timer ||
        wasStartButtonPressed() ||
        wasPauseButtonPressed() ||
        wasModeButtonPressed()) {
        timerSetDisplayActive = false;
        return;
    }

    const bool timerSetAdjusted =
        wasTimerUpButtonPressed() ||
        wasTimerDownButtonPressed() ||
        (hasShownData && lastShownData.currentMode == mode_timer && data.timerSetSeconds != lastShownData.timerSetSeconds);

    if (timerSetAdjusted) {
        timerSetDisplayActive = true;
        timerSetDisplayStartTime = millis();
        return;
    }

    if (timerSetDisplayActive && (millis() - timerSetDisplayStartTime >= lcdSettingHoldTime)) {
        timerSetDisplayActive = false;
    }
}

static void drawRuntimePage(const displayData& data) {                      //page 3: runtime and current state name
    clearRow(0);
    lcd.setCursor(0, 0);

    if (data.currentMode == mode_timer) {
        if (!shouldShowTimerSet(data)) {                                    //countdown active and not adjusting setpoint
            lcd.print("Left  :");                                           //show remaining time
            printTwoDigits(data.timerRemainingSeconds / 60UL);
            lcd.print(":");
            printTwoDigits(data.timerRemainingSeconds % 60UL);
        }
        else {
            lcd.print("Set   :");                                           //show selected timer value
            printTwoDigits(data.timerSetSeconds / 60UL);
            lcd.print(":");
            printTwoDigits(data.timerSetSeconds % 60UL);
        }
    }
    else {                                                                  //auto, bypass mode shows pump runtime
        const unsigned long hours = data.pumpRuntimeSeconds / 3600UL;
        const unsigned long minutes = (data.pumpRuntimeSeconds % 3600UL) / 60UL;
        const unsigned long seconds = data.pumpRuntimeSeconds % 60UL;

        lcd.print("Run   :");
        printTwoDigits(hours);
        lcd.print(":");
        printTwoDigits(minutes);
        lcd.print(":");
        printTwoDigits(seconds);
    }

    clearRow(1);
    lcd.setCursor(0, 1);
    lcd.print("State :");
    lcd.print(getStateText(data.currentState));
}

static void drawFaultPage(const displayData& data) {                        //Page 4: current fault name
    clearRow(0);
    lcd.setCursor(0, 0);
    lcd.print("***  FAULT  ***");

    clearRow(1);
    lcd.setCursor(0, 1);
    lcd.print(getFaultText(data.activeFault));
}

static bool pageDataChanged(const displayData& data) {                      //updates any page only if any previously printed values change
    if (hasShownData == false) return true;

    switch (currentPage) {
        case page_mode_pump:
            return (data.currentMode != lastShownData.currentMode ||
                    data.pumpIsRunning != lastShownData.pumpIsRunning);
        case page_tank_reservoir:
            return (data.reservoirIsfull != lastShownData.reservoirIsfull ||
                    data.tankIsFull != lastShownData.tankIsFull);
        case page_runtime_state:
            return (data.currentMode != lastShownData.currentMode ||
                    shouldShowTimerSet(data) != lastShownTimerSet ||
                    data.pumpRuntimeSeconds != lastShownData.pumpRuntimeSeconds ||
                    data.timerRemainingSeconds != lastShownData.timerRemainingSeconds ||
                    data.timerSetSeconds != lastShownData.timerSetSeconds ||
                    data.currentState != lastShownData.currentState);
        case page_fault:
            return (data.activeFault != lastShownData.activeFault);
        default:
            return true;
    }
}

static void drawCurrentPage(const displayData& data) {                      //sends the data to draw
    switch (currentPage) {
        case page_fault:
            drawFaultPage(data);
            break;
        case page_mode_pump:
            drawModePumpPage(data);
            break;
        case page_runtime_state:
            drawRuntimePage(data);
            break;
        case page_tank_reservoir:
            drawTankReservoirPage(data);
            break;
        default:
            break;
    }

    lastShownData = data;
    lastShownTimerSet = shouldShowTimerSet(data);
    hasShownData = true;
}

void lcdDisplayBegin() {                                                    //initializes the displey
    lcd.init();
    lcd.backlight();
    backlightIsOn = true;
    lcdBacklightOnTime = millis();
    clearRow(0);
    clearRow(1);
    lcd.setCursor(0, 0);
    lcd.print("PUMP CONTROLLER");
    lcd.setCursor(0, 1);
    lcd.print("STARTING...");
    currentPage = page_mode_pump;
    lastPageChangeTime = millis();
    hasShownData = false;
    timerSetDisplayActive = false;
    timerSetDisplayStartTime = 0;
    lastShownTimerSet = false;
}

void lcdDisplayUpdate(const displayData& data) {                            //updated display data every loop/ when required
    bool pageChanged = false;
    updateTimerSetDisplayState(data);

    if (data.activeFault != fault_none) {                                   //if there is some fault (i.e. not fault_none)
        lcdBacklightOnTime = millis();                                      //keep backlight on while fault is active
        setBacklight(true);
        if (currentPage != page_fault) {                                    //and is the page is not set to fault page
            currentPage = page_fault;                                       //make the current page to fault page
            pageChanged = true;                                             //update the page changed tracker
        }
    }
    else {                                                                  //no fault, show normal pages
        // if(currentPage== page_fault){                                   //if the current page is fault page, and there is no fault (if there were fault then the previous condition would get triggered)
        //     currentPage= page_mode_pump;                                //fault page --> mode page
        //     lastPageChangeTime= millis();                               //initialize the time counter
        //     pageChanged= true;
        // }
        // else if(millis()- lastPageChangeTime>= lcdPageChangeTime){
        //     lastPageChangeTime= millis();
        //     if(currentPage== page_mode_pump) currentPage= page_tank_reservoir;
        //     else if(currentPage== page_tank_reservoir) currentPage= page_runtime_state;
        //     else currentPage= page_mode_pump;
        //     pageChanged= true;
        // }

        if (modeSettingIsActive()) {
            //this changes page on each loop

            // if(data.currentMode== mode_timer){                              //timer mode
            //     currentPage= page_runtime_state;                            //show the runtime page
            // }
            // else{
            //     currentPage= page_mode_pump;                                //shows selected mode
            // }

            // lastPageChangeTime= millis();                                   //restart normal page delay
            // pageChanged= true;

            lcdPageName requiredPage;                                       //declaring another variable to keep track of the page which needs to be shown

            if (data.currentMode == mode_timer) {
                requiredPage = page_runtime_state;                          //if timer mode, then show the runtime page
            }
            else requiredPage = page_mode_pump;                             //for every other case the starting page (mode page) is shown and cycled

            if (currentPage != requiredPage) {                              //change page only when required, not on every loop
                currentPage = requiredPage;
                pageChanged = true;
            }
            lastPageChangeTime = millis();
        }
        else if (currentPage == page_fault) {                               //currently in fault page
            currentPage = page_mode_pump;                                   //move to mode page
            lastPageChangeTime = millis();
            pageChanged = true;
        }
        else if (millis() - lastPageChangeTime >= lcdPageChangeTime) {      //time to move to next page
            lastPageChangeTime = millis();

            //mode/pump page --> tank/resv. page --> runtime page
            if (currentPage == page_mode_pump) currentPage = page_tank_reservoir;
            else if (currentPage == page_tank_reservoir) currentPage = page_runtime_state;
            else currentPage = page_mode_pump;

            pageChanged = true;
        }
    }

    if (pageChanged || pageDataChanged(data)) drawCurrentPage(data);
}

//turns of display backlight, if no interaction for 30sec
void lcdbacklightTimeout() {
    const unsigned long now = millis();

    if (wasStartButtonPressed() || wasPauseButtonPressed() || wasPauseButtonLongPressed() ||
        wasModeButtonPressed() || wasTimerDownButtonPressed() || wasTimerUpButtonPressed() ||
        faultIsActive()) {
        lcdBacklightOnTime = now;
        setBacklight(true);
        return;
    }

    if (backlightIsOn && (now - lcdBacklightOnTime >= lcdBacklightTimeoutMs)) {
        setBacklight(false);
    }
}
