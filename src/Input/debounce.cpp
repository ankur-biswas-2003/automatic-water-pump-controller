#include "Input/debounce.h"
#include "config.h"

//initialize the button, save pin, set input_pullup
void buttonBegin(button& currentButton, uint8_t pin){

    currentButton.pin= pin;                                                                         //assigns button pin number

    pinMode(currentButton.pin, INPUT_PULLUP);                                                       //assigns the pinmode; pullup low when pressed, high when released

    currentButton.rawPressed= (digitalRead(currentButton.pin)== LOW);                               //if button pressed i.e low detected, this line makes that high

    currentButton.isPressed= currentButton.rawPressed;                                              //initializes the readings as the startup reading
    currentButton.wasPressed= currentButton.rawPressed; 
    currentButton.lastRawChangeTime= millis(); 
    currentButton.pressedStartTime= 0; 
    currentButton.longPressReported= false; 
}

//call this continuously inside loop(), checks the button fluctions continuously
void buttonUpdate(button& currentButton){

    currentButton.wasPressed = currentButton.isPressed;                                             //after every loop, the previous valur is updated

    bool new_RawButtonState= (digitalRead(currentButton.pin)== LOW);                                //detects the raw button state, and converts low(for pullup)--> high
    if (new_RawButtonState!= currentButton.rawPressed){                                             //if raw state mismatches the current button state, it updates the raw button value
        currentButton.rawPressed= new_RawButtonState; 
        currentButton.lastRawChangeTime= millis();                                                  //stores the time everytime the raw button state changes, so it can measure if debounce time passed after the state changed
    }

    bool debounceTimePassed= (millis()- currentButton.lastRawChangeTime)>= buttonDebounceTime;      //returns true if the debounce time passed after the last state change

    if (debounceTimePassed && currentButton.rawPressed != currentButton.isPressed){                 //if debounce time passed and raw button state not updated to current button state
        currentButton.isPressed= currentButton.rawPressed;                                          //update the current button value to raw state value
        if (currentButton.isPressed){                                                               //after we get a constant current button value
            currentButton.pressedStartTime= millis();                                               //update this variable, this tracks for how much time the button is kept pressed, to calculate long press or not
            currentButton.longPressReported= false;                                                 //if long press was detected in the previous loop, then no need to detect it again, so make it false
        }
        else currentButton.longPressReported= false;                                                //if button released before long press time, then make this variable false
    }

     
}

//returns true if the button was pressed
bool buttonWasPressed(const button& currentButton){

    if (currentButton.isPressed== true && currentButton.wasPressed== false){                        // returns true at positive edge trigger of the button (when button pressed)
        return true; 
    }

    return false;
}


//returns true if the button was released
bool buttonWasReleased(const button& currentButton){

    if (currentButton.wasPressed== true && currentButton.isPressed== false){                        //returns true at negative edge trigger of button (when button released)
        return true; 
    }

    return false;
}

//returns true continuously when the button is pressed and held
bool buttonIsPressed(const button& currentButton){

    if (currentButton.isPressed== true){                                                            //returns true continuously when button kept pressed
        return true; 
    }

    return false;
}

//returns true if button was long pressed
bool buttonLongPressed(button& currentButton){

    if (currentButton.isPressed== false){                                                           //if button is not yet pressed or releasd before the long press delay time returns false
        return false;
    }

    if (currentButton.longPressReported== true){                                                    //if already long press reported, make it false
        return false;
    }

    if (millis()- currentButton.pressedStartTime>= buttonLongPressTime){                            //if press time>= loaded long press time, change the reported value to true and also return true
        currentButton.longPressReported= true;
        return true;
    }

    return false;                                                                                   //if 5s not passed yet or any other case evey loop, return false continuously

}