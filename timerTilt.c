/* 
 * File:   timerTilt.c
 * Author: Peter
 *
 * Created on December 16, 2026, 1:17 PM
 */

#include <xc.h>
#include "timerTilt.h"
#include "lis3dh.h"
#include "lcd.h"
#include "buzzer.h"
#include "circleBuffer.h"

#define FCY 16000000UL
#include <libpic30.h>

#define FLAT 0U
#define RIGHT 1U
#define LEFT 2U
#define BACK 3U

volatile unsigned int time = 0;
volatile unsigned short int isDone = 0;

void __attribute__((__interrupt__)) _T2Interrupt(void) {
    _T2IF = 0;
    if (time > 0) time--;
}

void timerInit(void) {
    T2CON = 0;
    T2CONbits.T32 = 0;
    T2CONbits.TCKPS = 0b11; //1:256
    
    TMR2 = 0;
    PR2 = 62499; //1 second with 1:256 prescale
    
    _T2IE = 1;
    T2CONbits.TON = 1;
}

void setTime(unsigned int input) {
    time = input;
    return;
}

unsigned int getTime(void) {
    return time;
}

unsigned int readDirection(void) {
    int16_t ax, ay, az;
    lis3dh_read(&ax, &ay, &az);
    putVal(az);
    if (getAvg() < 100) return BACK;
    
    if (ax < 150 && ax > -150) {
        if (ay < 100 && ay > -100) return FLAT;
        else if (ay < -700 && ay > -900) return BACK;
    }
    else if (az > 750 && az < 950) {
        if (ax > 450 && ax < 650) return RIGHT;
        else if (ax < -450 && ax > -650) return LEFT;
    }
    else return FLAT;
}

void tiltTest(void) {
    unsigned int direction = readDirection();
    switch(direction) {
        case FLAT:
            lcd_clear();
            lcd_printStr("flat");
            break;
        case RIGHT:
            lcd_clear();
            lcd_printStr("right");
            break;
        case LEFT:
            lcd_clear();
            lcd_printStr("left");
            break;
        case BACK:
            lcd_clear();
            lcd_printStr("back");
            break;
    }
}

unsigned int userTimer(void) {
    unsigned short int out = 0;
    unsigned int tempTime = 0;
    unsigned int direction;
    while (!out) {
        direction = readDirection();
        switch(direction) {
            case FLAT:
                lcdPrintTime(tempTime);
                __delay_ms(100);
                break;
                
            case RIGHT:
                if (tempTime < 100) tempTime++;
                lcdPrintTime(tempTime);
                __delay_ms(100);
                break;
                
            case LEFT:
                if (tempTime > 0) tempTime--;
                lcdPrintTime(tempTime);
                __delay_ms(100);
                break;
                
            case BACK:
                stopSong();
                setTime(tempTime);
                out = 1;
                lcdPrintTime(tempTime);
                break;
        }
    }
    TMR2 = 0;
    if (tempTime) return 1;
    else return 0;
}

void lcdPrintTime(unsigned int inTime) {
    char str[8];
    sprintf(str, "%5d", inTime);
    
    lcd_clear();
    lcd_printStr(str);
    lcd_setCursor(0, 1);
    lcd_printStr("seconds");
}

unsigned int mainTimer(void) {
    while(time) {
        lcdPrintTime(time);
        __delay_ms(200);
    }
    lcd_clear();
    lcd_printStr("DONE");
    return 1;
}
