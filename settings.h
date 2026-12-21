/* 
 * File:   settings.h
 * Author: Saulius
 *
 * Created on Ketvirtadienis, 2026, vasaris 26, 16.18
 */

#ifndef SETTINGS_H
#define	SETTINGS_H

#ifdef	__cplusplus
extern "C" {
#endif
    
#define F_CPU 8000000UL    
    
#include <xc.h>
#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <util/delay.h> 
#include "CLK.h"
#include "adc.h"
#include "tc0.h"

void GPIO_init();    


#ifdef	__cplusplus
}
#endif

#endif	/* SETTINGS_H */

