/* 
 * File:   timerTilt.c
 * Author: Peter
 *
 * Created on December 16, 2026, 1:17 PM
 */

#include <xc.h>
#include "timerTilt.h"
#include "lis3dh.h"

volatile unsigned int time;

void __attribute__((__interrupt__)) _T2Interrupt(void) {
    _T2IF = 0;
    if (time > 0) time--;
}

void timerInit(void) {
    T2CON = 0;
    T2CONbits.T32 = 1;
    T2CONbits.TCKPS = 0b11; //1:256
    
    TMR2 = 0;
    PR2 = 62499; //1 second with 1:256 prescale
    
    _T2IE = 1;
    T2CONbits.TON = 1;
}
