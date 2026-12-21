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
    uint8_t adc_ch; //ADC MUX channel for Potentiometer
    void (*calculate)(uint16_t); //pwm calculation function callback
}motor_t;

typedef struct {
    motor_t TBBBF; //Toyota brushless battery blower fan
    motor_t VJ293; //Volkswagen J293: Radiator fan control unit
}motors_t;

typedef enum {
    SET = 0,
    COUNTH,
    COUNTL
}d_c_states_t;

typedef struct {
    uint16_t ticks;
    d_c_states_t state;
}dummy_counter_t;

extern motors_t MOTORS;
extern dummy_counter_t DC1;

void ADC_Init();
void ADC_Read(motor_t *motor);
void TMcalc(uint16_t adc_result);
void VWMcalc(uint16_t adc_result);


#ifdef	__cplusplus
}
#endif

#endif	/* ADC_H */

