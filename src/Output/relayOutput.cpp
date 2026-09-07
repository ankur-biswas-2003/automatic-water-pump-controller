#include "Output/relayOutput.h"
#include "config.h"

static bool relayIson= false;

//initializes the relay output, forces it off
void initializeRelayOutput(){

    pinMode(RelayPin, OUTPUT);                                  //set relay pin as output pin
    digitalWrite(RelayPin, relayOffLevel);                      //at startup force the relay output off
    relayIson= false;                                           //initialize relay state--> off 
}

//sets relay on or off
void relayOutputSet(bool shouldRun){

    if (shouldRun== true){                                     //if on signal given, turn the relay on
        digitalWrite(RelayPin, relayOnLevel);
    }
    else{
        digitalWrite(RelayPin, relayOffLevel);                 //if no on signal, turn the relay off
    }

    relayIson= shouldRun;                                      //the state tracker variable updated
}

//returns the last set relay state, true if relay was on, false if off
bool IsOn(){
    return relayIson;
}