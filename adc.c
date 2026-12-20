#include "settings.h"
#include "adcVar.h"

void ADC_Init(){
    ADMUX = 6; //pb1 as input- adc ch 6

    ADCSRA = (1 << ADEN) | (1 << ADPS1) | (1 << ADPS0); //enable and set prescaller to 8 (8M/8 = 1Mhz adc internal clock)
}

void ADC_Read() {
    ADCSRA |= (1 << ADSC); //start conversion
    while (ADCSRA & (1 << ADSC)); //wait

    uint16_t result = 0;
    result = ADCL;
    result |= ((uint16_t)ADCH << 8); //combine answer from two registers
    result *= 4; //to fit into middle of toyota signal period interval (min 1.8ms and max 10ms). Here it will be ~4.096ms
    
    if(result > 3481) //if more than 85% set at this point other if reach top motor will stop. Actually nothing changes after 85%, but it possible change up to 99% and when reach 100% motor will stop!
        DPWM.High = 3481; //set top as 85%
    else if (result < 614)
        DPWM.High = 614; //set low as 15%
    else
        DPWM.High = result;
    
    DPWM.Low = 3481 - DPWM.High;
}
