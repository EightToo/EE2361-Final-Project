/* 
 * File:   timerTilt.h
 * Author: Peter
 *
 * Created on December 16, 2026, 1:17 PM
 */

#ifndef TIMERTILT_H
#define	TIMERTILT_H

#ifdef	__cplusplus
extern "C" {
#endif

extern volatile unsigned int time;
extern volatile unsigned short int isDone;
    
void timerInit(void);
void setTime(unsigned int);
unsigned int getTime(void);
unsigned int readDirection(void);
void tiltTest(void);
unsigned int userTimer(void);
unsigned int mainTimer(void);

#ifdef	__cplusplus
}
#endif

#endif	/* TIMERTILT_H */

