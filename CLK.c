#include "settings.h"

void CLOCK_clock_init() {
    CCP = 0xD8; //allow to change
    CLKPSR = 0x00; //set cpu precaller to 1
}
