/* 
 * File:   buzzer.c
 * Author: Fuad Mohamed
 *
 * Created on December 7, 2026, 5:19 PM
 */

#include <stdio.h>
#include <stdlib.h>
#include "xc.h"
#define FCY 16000000UL
#include <libpic30.h>

// CW1: FLASH CONFIGURATION WORD 1
#pragma config WDTPS = PS32768
#pragma config FWPSA = PR128
#pragma config WINDIS = ON
#pragma config FWDTEN = OFF
#pragma config ICS = PGx1
#pragma config GWRP = OFF
#pragma config GCP = OFF
#pragma config JTAGEN = OFF

// CW2: FLASH CONFIGURATION WORD 2
#pragma config POSCMOD = NONE
#pragma config I2C1SEL = PRI
#pragma config IOL1WAY = OFF
#pragma config OSCIOFNC = ON
#pragma config FCKSM = CSECME
#pragma config FNOSC = FRCPLL
#pragma config SOSCSEL = SOSC
#pragma config WUTSEL = LEG
#pragma config IESO = ON

#define TMR2_HZ 2000000UL          // 16 MHz / 8 prescaler

// Note frequencies in Hz (0 = rest)
#define REST 0

#define C4  262
#define CS4 277   // C#4 / Db4
#define D4  294
#define DS4 311   // D#4 / Eb4
#define E4  330
#define F4  349
#define FS4 370   // F#4 / Gb4
#define G4  392
#define GS4 415   // G#4 / Ab4
#define A4  440
#define AS4 466   // A#4 / Bb4
#define B4  494
#define C5  523   // top of the scale

#define BPM 175
#define BEAT_MS (60000UL / BPM)   // quarter note = 1 beat
#define GAP_MS  0                // articulation gap inside each note

#define N_S   (BEAT_MS / 4)       // sixteenth (0.25 beat)
#define N_E   (BEAT_MS / 2)       // eighth      (0.5 beat)
#define N_DE  (BEAT_MS * 3 / 4)   // dotted eighth (0.75 beat)
#define N_Q   (BEAT_MS)           // quarter     (1 beat)
#define N_H   (BEAT_MS * 2)       // half        (2 beats)
#define N_DH  (BEAT_MS * 3)       // dotted half (3 beats)
#define N_W   (BEAT_MS * 4)       // whole       (4 beats)

void delayMs(uint16_t ms){
    while (ms--) {
        __delay_ms(1);
    }
}

#define OCT_UP 1   // 0 = as written, 3 = C4 becomes ~2.1 kHz

void playNote(uint16_t freq, uint16_t ms){
    if (freq == REST){
        OC1RS = 0;
    } 
    else {
        freq <<= OCT_UP;
        PR2 = (TMR2_HZ / freq) - 1;
        TMR2 = 0;
        OC1RS = PR2 / 2;
    }
    delayMs(ms - GAP_MS);
    OC1RS = 0;
    delayMs(GAP_MS);
}
void playGuile(void){
    // Guile Theme
        for (uint8_t i = 0; i < 2; i++){
            playNote(DS4, N_E); playNote(DS4, N_S); playNote(D4, N_E); playNote(D4, N_S);
            playNote(DS4, N_Q); playNote(REST, N_E); playNote(DS4, N_E); playNote(D4, N_Q);

            playNote(DS4, N_E); playNote(DS4, N_S); playNote(D4, N_E); playNote(D4, N_S);
            playNote(DS4, N_Q); playNote(REST, N_E); playNote(DS4, N_E); playNote(D4, N_Q);

            playNote(DS4, N_E); playNote(D4, N_E); playNote(DS4, N_E); playNote(D4, N_E);
            playNote(G4, N_Q); playNote(G4, N_E); playNote(F4, N_E); playNote(DS4, N_E); playNote(C4, N_Q);
        }

        playNote(C4, N_S); playNote(D4, N_S); playNote(DS4, N_S); playNote(F4, N_S);
        playNote(G4, N_Q); playNote(G4, N_E); playNote(F4, N_E);
        playNote(AS4, N_Q); playNote(GS4, N_E); playNote(G4, N_E); playNote(GS4, N_Q);

        playNote(D4, N_E); playNote(DS4, N_E); playNote(F4, N_Q);
        playNote(C4, N_S); playNote(D4, N_S); playNote(DS4, N_S); playNote(F4, N_S);
        playNote(GS4, N_Q); playNote(AS4, N_E); playNote(G4, N_E); playNote(G4, N_E); playNote(F4, N_E); playNote(D4, N_Q);

        playNote(C4, N_S); playNote(D4, N_S); playNote(DS4, N_S); playNote(F4, N_S);
        playNote(G4, N_Q); playNote(G4, N_E); playNote(GS4, N_E);
        playNote(F4, N_Q); playNote(F4, N_E); playNote(G4, N_E); playNote(GS4, N_Q);

        playNote(AS4, N_S); playNote(C5, N_S); playNote(AS4, N_S); playNote(GS4, N_S);
        playNote(G4, N_Q); playNote(F4, N_E); playNote(DS4, N_E); playNote(D4, N_H);

        playNote(C4, N_S); playNote(D4, N_S); playNote(DS4, N_S); playNote(F4, N_S);
        playNote(G4, N_H); playNote(C5, N_Q);
        playNote(AS4, N_Q); playNote(GS4, N_E); playNote(G4, N_E); playNote(GS4, N_Q);

        playNote(G4, N_E); playNote(F4, N_E); playNote(DS4, N_E); playNote(C4, N_E);
        playNote(D4, N_Q); playNote(G4, N_Q);
        playNote(C4, N_Q); playNote(C4, N_E);

        playNote(C4, N_S); playNote(D4, N_S); playNote(DS4, N_S); playNote(F4, N_S);
        playNote(G4, N_E); playNote(GS4, N_E);
        playNote(AS4, N_Q); playNote(G4, N_E); playNote(DS4, N_E); playNote(D4, N_E); playNote(DS4, N_Q);

        playNote(DS4, N_E); playNote(F4, N_E); playNote(G4, N_E); playNote(C4, N_E);
        playNote(G4, N_E); playNote(AS4, N_E);
        playNote(GS4, N_E); playNote(G4, N_E); playNote(GS4, N_E); playNote(G4, N_E); playNote(F4, N_Q);
        playNote(D4, N_E); playNote(DS4, N_E); playNote(F4, N_E); playNote(G4, N_E);
        playNote(G4, N_Q); playNote(GS4, N_E); playNote(F4, N_E); playNote(DS4, N_Q);
        playNote(DS4, N_E); playNote(F4, N_E); playNote(D4, N_H);
    
    playNote(REST, N_W);      // one full bar of rest before it loops
}

void playSongOfStorms(void){
    // Song of Storms (Transposed to G Minor to fit strictly within C4 - C5)
    for (uint8_t i = 0; i < 2; i++){
        playNote(G4, N_E); playNote(AS4, N_E); playNote(G4, N_H);
        playNote(G4, N_E); playNote(AS4, N_E); playNote(G4, N_H);

        playNote(A4, N_Q); playNote(A4, N_E); playNote(AS4, N_E);
        playNote(A4, N_E); playNote(AS4, N_E); playNote(A4, N_E); playNote(F4, N_E);
        playNote(D4, N_H); playNote(REST, N_Q);

        playNote(D4, N_Q); playNote(G4, N_Q); playNote(AS4, N_E); playNote(C5, N_E);
        playNote(D4, N_H); playNote(REST, N_Q);

        if (i == 0) {
            playNote(D4, N_Q); playNote(G4, N_Q); playNote(AS4, N_E); playNote(C5, N_E);
            playNote(A4, N_H); playNote(REST, N_Q);
        } else {
            playNote(D4, N_Q); playNote(G4, N_Q);
            playNote(G4, N_H); playNote(REST, N_Q);
        }
    }

    playNote(REST, N_W);      // one full bar of rest before it loops
}

void buzzerInit(void){
    // Route OC1 to RB5 (RP5)
    __builtin_write_OSCCONL(OSCCON & 0xBF);   // Unlock PPS
    RPOR2bits.RP5R = 18;                      // 18 = OC1 output
    __builtin_write_OSCCONL(OSCCON | 0x40);   // Lock PPS

    T2CON = 0;
    T2CONbits.TCKPS = 0b01;                   // 1:8 prescaler
    PR2 = 0xFFFF;

    OC1CON = 0;
    OC1CONbits.OCTSEL = 0;                    // Timer2 is the time base
    OC1R = 0;
    OC1RS = 0;                                // 0% duty = silent
    OC1CONbits.OCM = 0b110;                   // Edge-aligned PWM, no fault pin

    T2CONbits.TON = 1;
}