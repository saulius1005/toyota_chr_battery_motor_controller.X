/* 
 * File:   adc.h
 * Author: Saulius
 *
 * Created on Sekmadienis, 2026, gruodis 20, 20.46
 */

#ifndef ADC_H
#define	ADC_H

#ifdef	__cplusplus
extern "C" {
#endif
    
typedef struct {
    uint16_t High;
    uint16_t Low;
}digital_pwm_t;

extern digital_pwm_t DPWM;

void ADC_Init();
void ADC_Read();


#ifdef	__cplusplus
}
#endif

#endif	/* ADC_H */

