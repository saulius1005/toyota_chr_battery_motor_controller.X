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

digital_pwm_t DPWM = {
    .High = 3482, //85% high
    .Low = 614 //15% low
};


#ifdef	__cplusplus
}
#endif

#endif	/* ADCVAR_H */

