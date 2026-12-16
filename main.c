///
//  File   main.c
//  Author eightoo
// 
//  Created on December 10, 2026, 501 PM
///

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

#include "lcd.h"
#include "buzzer.h"
#include "xc.h"
#include <stdio.h>
#include "lis3dh.h"
#define FCY 16000000UL
#include <libpic30.h>
 
void testAccel(void);

int main(void) {
//    int16_t ax, ay, az;
//    char str[20];
    I2C1_Init();
    lcd_init();
    buzzerInit();
    
    if(!lis3dh_init()){
        lcd_printStr("NO SENSOR");
        while(1);
    }
    while (1){
//        lis3dh_read(&ax, &ay, &az);
//        sprintf(str,"%3d, %4d", ax, ay);
//        lcd_setCursor(0, 0);
//        lcd_printStr(str);
//        sprintf(str, "%5d", az);
//        lcd_setCursor(0, 1);
//        lcd_printStr(str);
//        __delay_ms(500);
        testAccel();
    }
    return 0;
}

void testAccel() {
    int16_t ax, ay, az;
    char str[20];
    
    lis3dh_read(&ax, &ay, &az);
    sprintf(str,"%3d, %4d", ax, ay);
    lcd_setCursor(0, 0);
    lcd_printStr(str);
    sprintf(str, "%5d", az);
    lcd_setCursor(0, 1);
    lcd_printStr(str);
    __delay_ms(500);
    
    return;
}
