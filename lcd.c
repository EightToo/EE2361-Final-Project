/*
 * File:   moha2214_lab5_lcd.c
 * Author: Fuad Mohamed
 *
 * Created on November 20, 2026, 1:30 PM
 */

#include "xc.h"
#include <stdint.h>

#define FCY 16000000UL
#include <libpic30.h>

#include "lcd.h"

void I2C1_Init(void){
    CLKDIVbits.RCDIV = 0;
    AD1PCFG = 0xFFFF; 

    I2C1CONbits.I2CEN = 0;
    TRISBbits.TRISB8 = 1; 
    TRISBbits.TRISB9 = 1; 
    TRISBbits.TRISB6 = 0;
    
    I2C1CONbits.I2CEN = 0;
    I2C1BRG = 157;
    I2C1CON = 0x1000;
    I2C1STAT = 0x0000;
    I2C1CONbits.I2CEN = 1;
    IFS1bits.MI2C1IF = 0;
}

void I2C1_Start(void){
    I2C1CONbits.SEN = 1;
    while(I2C1CONbits.SEN);
}

void I2C1_Stop(void){
    I2C1CONbits.PEN = 1;
    while(I2C1CONbits.PEN);
}

uint8_t I2C1_Write(uint8_t data){
    IFS1bits.MI2C1IF = 0;
    I2C1TRN = data;
    while (I2C1STATbits.TRSTAT);
    return !I2C1STATbits.ACKSTAT;
}

void I2C1_Restart(void){
    I2C1CONbits.RSEN = 1;
    while(I2C1CONbits.RSEN);
}


void lcd_cmd(char command){
    I2C1_Start();
    I2C1_Write(0x78);    // LCD Slave Write Address (0x3E << 1) - check datasheet if 0x78
    I2C1_Write(0x00);    // Control byte: Co = 0, RS = 0 (command)
    I2C1_Write(command); // Command byte
    I2C1_Stop();
}

void lcd_init(void){
    LATBbits.LATB6 = 0;
    __delay_ms(10);
    LATBbits.LATB6 = 1;
    
    __delay_ms(50);
    lcd_cmd(0x3A);
    lcd_cmd(0x09);
    lcd_cmd(0x06);
    lcd_cmd(0x1A);
    lcd_cmd(0x39);
    lcd_cmd(0x1B);
    lcd_cmd(0x6E);
    lcd_cmd(0x56);
    __delay_ms(50);
    lcd_cmd(0x7A);
    lcd_cmd(0x38);
    lcd_cmd(0x01);
    __delay_ms(2);
    lcd_cmd(0x0F);
    __delay_ms(2);
    
}

void lcd_print_char(char command){
    I2C1_Start();
    I2C1_Write(0x78);    // LCD Slave Write Address (0x3E << 1) - check datasheet if 0x78
    I2C1_Write(0x40);    // Control byte: Co = 0, RS = 0 (command)
    I2C1_Write(command); // Command byte
    I2C1_Stop();
}

void lcd_setCursor(uint8_t x, uint8_t y) {
    uint8_t address;

    if (y == 0) {
        address = 0x80 + x;
    }
    else {
        address = 0xC0 + x;
    }

    lcd_cmd(address);
}

void lcd_printStr(const char *str) {
    while (*str != '\0') {
        lcd_print_char(*str);
        str++;
    }
}

void lcd_clear(void) {
    lcd_cmd(0x01);
    return;
}
