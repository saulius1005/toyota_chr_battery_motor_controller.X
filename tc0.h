/* 
 * File:   tc0.h
 * Author: Saulius
 *
 * Created on Sekmadienis, 2026, gruodis 20, 23.21
 */

#ifndef TC0_H
#define	TC0_H

#ifdef	__cplusplus
extern "C" {
#endif

void PWM_Init();
void PWM_SetDuty(uint16_t duty);


#ifdef	__cplusplus
}
#endif

#endif	/* TC0_H */

