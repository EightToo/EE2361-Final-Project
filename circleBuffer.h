/* 
 * File:   circleBuffer.h
 * Author: Peter
 *
 * Created on December 16, 2026, 5:01 PM
 */

#ifndef CIRCLEBUFFER_H
#define	CIRCLEBUFFER_H

#ifdef	__cplusplus
extern "C" {
#endif

    void initBuffer(void);
    void putVal(int);
    int getAvg(void);

#ifdef	__cplusplus
}
#endif

#endif	/* CIRCLEBUFFER_H */

