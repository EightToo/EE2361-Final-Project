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
#include "buzzer.h"
#define TMR_HZ 2000000UL          // 16 MHz / 8 prescaler
#define SONG_END 0xFFFF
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

#define OCT_UP 1   // 0 = as written, 3 = C4 becomes ~2.1 kHz

#define GUILE_INTRO \
    {DS4, N_E}, {DS4, N_S}, {D4, N_E}, {D4, N_S}, \
    {DS4, N_Q}, {REST, N_E}, {DS4, N_E}, {D4, N_Q}, \
    {DS4, N_E}, {DS4, N_S}, {D4, N_E}, {D4, N_S}, \
    {DS4, N_Q}, {REST, N_E}, {DS4, N_E}, {D4, N_Q}, \
    {DS4, N_E}, {D4, N_E}, {DS4, N_E}, {D4, N_E}, \
    {G4, N_Q}, {G4, N_E}, {F4, N_E}, {DS4, N_E}, {C4, N_Q},

const Note guileSong[] = {
    GUILE_INTRO
    GUILE_INTRO

    {C4, N_S}, {D4, N_S}, {DS4, N_S}, {F4, N_S},
    {G4, N_Q}, {G4, N_E}, {F4, N_E},
    {AS4, N_Q}, {GS4, N_E}, {G4, N_E}, {GS4, N_Q},

    {D4, N_E}, {DS4, N_E}, {F4, N_Q},
    {C4, N_S}, {D4, N_S}, {DS4, N_S}, {F4, N_S},
    {GS4, N_Q}, {AS4, N_E}, {G4, N_E}, {G4, N_E}, {F4, N_E}, {D4, N_Q},

    {C4, N_S}, {D4, N_S}, {DS4, N_S}, {F4, N_S},
    {G4, N_Q}, {G4, N_E}, {GS4, N_E},
    {F4, N_Q}, {F4, N_E}, {G4, N_E}, {GS4, N_Q},

    {AS4, N_S}, {C5, N_S}, {AS4, N_S}, {GS4, N_S},
    {G4, N_Q}, {F4, N_E}, {DS4, N_E}, {D4, N_H},

    {C4, N_S}, {D4, N_S}, {DS4, N_S}, {F4, N_S},
    {G4, N_H}, {C5, N_Q},
    {AS4, N_Q}, {GS4, N_E}, {G4, N_E}, {GS4, N_Q},

    {G4, N_E}, {F4, N_E}, {DS4, N_E}, {C4, N_E},
    {D4, N_Q}, {G4, N_Q},
    {C4, N_Q}, {C4, N_E},

    {C4, N_S}, {D4, N_S}, {DS4, N_S}, {F4, N_S},
    {G4, N_E}, {GS4, N_E},
    {AS4, N_Q}, {G4, N_E}, {DS4, N_E}, {D4, N_E}, {DS4, N_Q},

    {DS4, N_E}, {F4, N_E}, {G4, N_E}, {C4, N_E},
    {G4, N_E}, {AS4, N_E},
    {GS4, N_E}, {G4, N_E}, {GS4, N_E}, {G4, N_E}, {F4, N_Q},
    {D4, N_E}, {DS4, N_E}, {F4, N_E}, {G4, N_E},
    {G4, N_Q}, {GS4, N_E}, {F4, N_E}, {DS4, N_Q},
    {DS4, N_E}, {F4, N_E}, {D4, N_H},

    {REST, N_W},
    {SONG_END, 0}
};

// Song of Storms (G minor): shared part, then the two different endings
#define STORMS_COMMON \
    {G4, N_E}, {AS4, N_E}, {G4, N_H}, \
    {G4, N_E}, {AS4, N_E}, {G4, N_H}, \
    {A4, N_Q}, {A4, N_E}, {AS4, N_E}, \
    {A4, N_E}, {AS4, N_E}, {A4, N_E}, {F4, N_E}, \
    {D4, N_H}, {REST, N_Q}, \
    {D4, N_Q}, {G4, N_Q}, {AS4, N_E}, {C5, N_E}, \
    {D4, N_H}, {REST, N_Q},

const Note stormsSong[] = {
    STORMS_COMMON
    {D4, N_Q}, {G4, N_Q}, {AS4, N_E}, {C5, N_E}, {A4, N_H}, {REST, N_Q},

    STORMS_COMMON
    {D4, N_Q}, {G4, N_Q}, {G4, N_H}, {REST, N_Q},

    {REST, N_W},
    {SONG_END, 0}
};

static const Note * volatile curSong = 0;
static volatile uint16_t songIndex = 0;
static volatile uint16_t noteLeft = 0;     // ms left in the current note

// Starts the tone at the given frequency
static void toneStart(uint16_t freq) {
    freq <<= OCT_UP;
    PR4 = (TMR_HZ / (2UL * freq)) - 1;     // Half period, since we toggle
    TMR4 = 0;
    T4CONbits.TON = 1;
}

// Stops the tone and drives the pin low
static void toneStop(void) {
    T4CONbits.TON = 0;
    LATBbits.LATB5 = 0;
}

// Loads the note at songIndex and starts it. Wraps at SONG_END.
static void loadNote(void) {
    if (curSong[songIndex].freq == SONG_END) {
        songIndex = 0;
    }
    noteLeft = curSong[songIndex].ms;
    if (curSong[songIndex].freq == REST) {
        toneStop();
    } else {
        toneStart(curSong[songIndex].freq);
    }
}

void __attribute__((interrupt, auto_psv)) _T4Interrupt(void) {
    IFS1bits.T4IF = 0;
    LATBbits.LATB5 ^= 1;                   // Each interrupt is half a period
}

void __attribute__((interrupt, auto_psv)) _T5Interrupt(void) {
    IFS1bits.T5IF = 0;
    if (curSong == 0) {
        return;
    }
    if (noteLeft > 0) {
        noteLeft--;
    }
    if (noteLeft == 0) {
        songIndex++;
        loadNote();
    } else if (noteLeft == GAP_MS) {
        toneStop();                        // Short silence ends each note
    }
}

void buzzerInit(void) {
    TRISBbits.TRISB5 = 0;
    LATBbits.LATB5 = 0;

    T4CON = 0;                             // Also clears T32, so 16-bit mode
    T4CONbits.TCKPS = 0b01;                // 1:8
    PR4 = 0xFFFF;
    IFS1bits.T4IF = 0;
    IEC1bits.T4IE = 1;

    T5CON = 0;
    T5CONbits.TCKPS = 0b01;                // 1:8
    PR5 = (TMR_HZ / 1000) - 1;             // 1 ms tick (1999)
    TMR5 = 0;
    IFS1bits.T5IF = 0;
    IEC1bits.T5IE = 1;
    T5CONbits.TON = 1;
}

void playSong(const Note *song) {
    IEC1bits.T5IE = 0;                     // Keep the note clock out while switching
    songIndex = 0;
    curSong = song;
    loadNote();
    IEC1bits.T5IE = 1;
}

void stopSong(void) {
    IEC1bits.T5IE = 0;
    curSong = 0;
    toneStop();
    IEC1bits.T5IE = 1;
}

void delayMs(uint16_t ms){
    while (ms--) {
        __delay_ms(1);
    }
}

/* 
 * OLD DELAY BASED NOTE SETUP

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
 */