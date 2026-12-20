/* 
 * File:   main.c
 * Author: Saulius
 *
 * Created on Ketvirtadienis, 2026, vasaris 26, 16.10
 */

#include "settings.h"

int main() {
    CLOCK_clock_init(); //cpu
    GPIO_init();
    ADC_Init(); //for potentiometer
    while(1){ //digital pwm
        PORTB |= (1<<DDB1);
        for(uint16_t i = 0; i< DPWM.High; i++){
            _delay_us(1);
        }
        PORTB &=~ (1<<DDB1);
        for(uint16_t i = 0; i< DPWM.Low; i++){
            _delay_us(1);
        }
        ADC_Read();       
    }
}