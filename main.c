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
    ADC_Init(); //for potentiometers
    PWM_Init(); // for toyota motor
    while(1){ 
        
        ADC_Read(&MOTORS.VJ293); //reads pot and run dummy PWM (software) for VW motor at 570Hz (not tested)
        ADC_Read(&MOTORS.TBBBF); //reads pot and run tc0 10bit phase corect PWM (hardware) at 511Hz (tested)
         
    }
}