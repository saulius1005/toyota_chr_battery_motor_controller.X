#include "settings.h"
#include "adcVar.h"

void ADC_Init(){
    ADCSRA = (1 << ADEN) | (1 << ADPS1) | (1 << ADPS0); //enable and set prescaller to 8 (8M/8 = 1Mhz adc internal clock)
}

void TMcalc(uint16_t adc_result){
    if(adc_result > 870) //set 85% as low speed (15% fan speed)
        adc_result = 870;
    else if(adc_result < 102) //set 10% as max speed (90% fan speed (same as 85-99%))
        adc_result = 102;
    PWM_SetDuty(adc_result);     
}


void VWMcalc(uint16_t adc_result){   //actual result 83% - 9.7% (instead of teorical 85% and 10%)
      
    static uint16_t High = 0;
    static uint16_t Low = 0;    
    
    switch(DC1.state){
        case SET:
            if(adc_result > 870) //if more than 85% set at this point other if reach top motor will stop. Actually nothing changes after 85%, but it possible change up to 99% and when reach 100% motor will stop!
                High = 870; //set top as 85%
            else if (adc_result < 102)
                High = 102; //set low as 10%
            else
                High = adc_result;

            Low = 1023 - High;
            PORTB |= (1<<DDB3); //set high pwm signal
            DC1.ticks = 0;
            DC1.state = COUNTH;
        break;
        case COUNTH:           
            if(DC1.ticks == High){ //
                PORTB &= ~(1<<DDB3); //set low pwm signal
                DC1.ticks = 0;
                DC1.state = COUNTL;
            }
            else
                DC1.ticks++;
        break;
        case COUNTL:           
            if(DC1.ticks == Low){
                DC1.ticks = 0;
                DC1.state = SET;
            }
            else
                DC1.ticks++;            
        break;
    }  
}



void ADC_Read(motor_t *motor) {
    
    ADMUX = (ADMUX & 0xF0) | (motor->adc_ch & 0x0F);
    
    ADCSRA |= (1 << ADSC); //start conversion
    while (ADCSRA & (1 << ADSC)); //wait

    uint16_t result = 0;
    result = ADCL;
    result |= ((uint16_t)ADCH << 8); //combine answer from two registers

    
    motor->calculate(result);
}
