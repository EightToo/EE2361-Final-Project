/*
 * File:   lis3dh.c
 * Author: moha2214
 *
 * Created on December 15, 2026, 7:49 PM
 */


#include "xc.h"
#include <stdint.h>
#include "lcd.h"   // I2C1_Start/Write/Restart/Stop
#include "lis3dh.h"

#define REG_WHO_AM_I   0x0F      // Read only ID register. reads 0x33 on the LIS3DH so it proves the chip exists.
#define REG_CTRL1      0x20      // oupute data rate, powermode, and axis enables.
#define REG_CTRL4      0x23      // rage, resolution, date update behavior.
#define REG_OUT_X_L    0x28      // first of 6 data regesters. x, y and z, each with low and high. 0x028 - 0x2D
#define AUTO_INC       0x80      // Set MSB of register address to auto-increment
#define WHO_AM_I_VAL   0x33      // see reg who am i val.
#define CTRL1_100HZ_XYZ 0x57     // ODR 100 Hz, normal power, X/Y/Z on
#define CTRL4_BDU_HR   0x88      // Block data update, +/-2 g, high-res (12-bit)
#define ADDR_W         ((LIS3DH_ADDR << 1) | 0)
#define ADDR_R         ((LIS3DH_ADDR << 1) | 1)

static uint8_t i2cRead(uint8_t ack) {
    uint8_t data;

    I2C1CONbits.RCEN = 1;
    while (I2C1CONbits.RCEN);
    while (!I2C1STATbits.RBF);
    data = I2C1RCV;
    I2C1CONbits.ACKDT = !ack;    // 0 = ACK, 1 = NACK
    I2C1CONbits.ACKEN = 1;
    while (I2C1CONbits.ACKEN);
    return data;
}

static void writeReg(uint8_t reg, uint8_t value) {
    I2C1_Start();
    I2C1_Write(ADDR_W);
    I2C1_Write(reg);
    I2C1_Write(value);
    I2C1_Stop();
}

static uint8_t readReg(uint8_t reg) {
    uint8_t value;

    I2C1_Start();
    I2C1_Write(ADDR_W);
    I2C1_Write(reg);
    I2C1_Restart();
    I2C1_Write(ADDR_R);
    value = i2cRead(0);          // Single byte, so NACK
    I2C1_Stop();
    return value;
}

uint8_t lis3dh_init(void) {
    if (readReg(REG_WHO_AM_I) != WHO_AM_I_VAL) {
        return 0;
    }
    writeReg(REG_CTRL1, CTRL1_100HZ_XYZ);
    writeReg(REG_CTRL4, CTRL4_BDU_HR);
    return 1;
}

void lis3dh_read(int16_t *x, int16_t *y, int16_t *z) {
    uint8_t buf[6];
    uint8_t i;

    I2C1_Start();
    I2C1_Write(ADDR_W);
    I2C1_Write(REG_OUT_X_L | AUTO_INC);
    I2C1_Restart();
    I2C1_Write(ADDR_R);
    for (i = 0; i < 6; i++) {
        buf[i] = i2cRead(i < 5); // ACK all but the last byte
    }
    I2C1_Stop();

    // Data is left-justified 12-bit, so >> 4 gives 1 mg per count at +/-2 g
    *x = ((int16_t)((buf[1] << 8) | buf[0])) >> 4;
    *y = ((int16_t)((buf[3] << 8) | buf[2])) >> 4;
    *z = ((int16_t)((buf[5] << 8) | buf[4])) >> 4;
}