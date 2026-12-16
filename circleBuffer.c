/* 
 * File:   circleBuffer.c
 * Author: Peter
 *
 * Created on December 16, 2026, 5:01 PM
 */

#include <xc.h>
#include "circleBuffer.h"

#define BUFSIZE 256
#define NUMSAMPLES 128

int adcBuffer[BUFSIZE];
int index = 0;

    void initBuffer(void){
        for (int i = 0; i < BUFSIZE; i++) {
            adcBuffer[i] = 0;
        }
    }
    void putVal(int adcVal) {
        adcBuffer[index++] = adcVal;
        if (index >= BUFSIZE) index = 0;
    }
    
    int getAvg(void) {
        int avgIndex = (index - NUMSAMPLES);
        if (avgIndex < 0) avgIndex += BUFSIZE;
        
        long int sum = 0;
        for (int i = 0; i < NUMSAMPLES; i++) {
            sum += adcBuffer[avgIndex];
            avgIndex++;
            avgIndex %= BUFSIZE;
        }
        return sum / NUMSAMPLES;
    }

