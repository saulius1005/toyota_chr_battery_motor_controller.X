#include "settings.h"

void PWM_Init(){   
    TCCR0A = (1 << COM0A1) | (1 << WGM00) | (1 << WGM01);//PWM, Phase Correct, 10-bit. (on lower end) Fast 10bit pwm with 64 prescaller is on higher end of supported period for toyota motor
    TCCR0B = (1 << CS01);//prescaller is 8. 8M/8 = 1M / 1024 (10bit mode) =  976.5625 / 2 (phase correct counting up and down) = 488Hz (Actual 510Hz)
    OCR0A = 0; //default value set to 0
}

void PWM_SetDuty(uint16_t duty) {
    OCR0A = duty;
}
