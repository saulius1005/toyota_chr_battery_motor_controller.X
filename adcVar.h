/* 
 * File:   adcVar.h
 * Author: Saulius
 *
 * Created on Sekmadienis, 2026, gruodis 20, 20.53
 */

#ifndef ADCVAR_H
#define	ADCVAR_H

#ifdef	__cplusplus
extern "C" {
#endif
    
motors_t MOTORS = {
    .TBBBF = {
        .adc_ch = 6, //PB2
        .calculate = TMcalc
    },
    .VJ293 = {
        .adc_ch = 1, //PA1
        .calculate = VWMcalc
    },
};

dummy_counter_t DC1 = {
    SET,
    0
};

#ifdef	__cplusplus
}
#endif

#endif	/* ADCVAR_H */

