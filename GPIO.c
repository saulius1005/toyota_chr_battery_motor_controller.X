#include "settings.h"

void GPIO_init(){
    DIDR0 |= (1 << ADC1D); //turn off in adc settings PA1 digital signal buffer (VW)
    
    DDRB |= (1 << PB1) | (1 << PB3);//set as out on PB1(toyota) and PB3(VW)
    DIDR0 |= (1 << ADC6D); //turn off in adc settings PB2 digital signal buffer (Toyota)
}
