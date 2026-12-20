#include "settings.h"

void GPIO_init(){
    DDRB |= (1 << PB1);//set as out on PB1
    DDRB &= ~(1 << PB2);    //set adc input as PB2
    DIDR0 |= (1 << ADC6D); //turn off in adc settings PB2 digital signal buffer
}
