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


// Reads one byte from the chip. 
// After that we tell it what to do next: ACKs (send another byte) or NACKs (that was the last one).
// use ack = 1 for every byte execpt the final one. 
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

// Writes one byte to a LIS3DH setting register. datasheet has more info.
// the ones listed above are the registers that we are going to use. 
static void writeReg(uint8_t reg, uint8_t value) {
    I2C1_Start();
    I2C1_Write(ADDR_W);
    I2C1_Write(reg);
    I2C1_Write(value);
    I2C1_Stop();
}


// Reads the value from one of the chips registers. used to read the ID.
// also used by the register to confirm whats there.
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
// Sets up the accelerometer. call this one at startup after I2C1_Init().
// it checks the chips ID first. if it fails it will let you know. main.c shows an example with the !init if statement.
// then it turns on X, Y, and Z at 100 samples/sec with a +/- 2g range.
// returns 1 if the chip is answered. 0 if it didnt. (check wiring, power and the adrress in LIS3DH_ADDR).

uint8_t lis3dh_init(void) {
    if (readReg(REG_WHO_AM_I) != WHO_AM_I_VAL) {
        return 0;
    }
    writeReg(REG_CTRL1, CTRL1_100HZ_XYZ);
    writeReg(REG_CTRL4, CTRL4_BDU_HR);
    return 1;
}

// Reads the current acceleration on all three axes at once.
// Results are in milli-g, so 1000 = 1g.
// Sitting on a flat table should give 0 0 on x and y. (roughly). and z at +1000.
// pass in the address of your variables, like lis3dh_read(&ax, &ay, &az)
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
