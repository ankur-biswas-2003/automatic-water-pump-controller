#pragma once

//initializes the relay output, forces it off
void initializeRelayOutput();

//sets relay on or off
void relayOutputSet(bool shouldRun);

//returns the last set relay state, true if relay was on, false if off
bool IsOn();
