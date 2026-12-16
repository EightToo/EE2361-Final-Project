///
//  File   main.c
//  Author eightoo
// 
//  Created on December 10, 2026, 501 PM
///


#include "lcd.h"
#include "buzzer.h"
#include "xc.h"
#include <stdio.h>
#include "lis3dh.h"
#define FCY 16000000UL
#include <libpic30.h>
 
int main(void) {
    int16_t ax, ay, az;
    char str[20];
    I2C1_Init();
    lcd_init();
    buzzerInit();
    
    if(!lis3dh_init()){
        lcd_printStr("NO SENSOR");
        while(1);
    }
    while (1){
        lis3dh_read(&ax, &ay, &az);
        sprintf(str,"%5d, %5d", ax, ay);
        lcd_setCursor(0, 0);
        lcd_printStr(str);
        sprintf(str, "%5d", az);
        lcd_setCursor(0, 1);
        lcd_printStr(str);
        __delay_ms(500);
    }
    return 0;
}
