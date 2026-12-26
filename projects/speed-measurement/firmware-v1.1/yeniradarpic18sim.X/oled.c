#include <xc.h>
#include <stdint.h>
#include <stdio.h>
#include "oled.h"

#define OLED_ADRES 0x3C
#define I2C_TIMEOUT 3000U

static void i2c_init(void)
{
    SSP1CON1 = 0;
    SSP1CON2 = 0;
    TRISCbits.TRISC3 = TRISCbits.TRISC4 = 1;
    SSP1STAT = 0x80;
    SSP1ADD = 19;
    PIR1bits.SSP1IF = 0;
    PIR2bits.BCL1IF = 0;
    SSP1CON1 = 0x28;
}

static uint8_t i2c_bekle(void)
{
    uint16_t count = I2C_TIMEOUT;
    while (!PIR1bits.SSP1IF) {
        if (PIR2bits.BCL1IF || --count == 0) return 0;
    }
    PIR1bits.SSP1IF = 0;
    return !PIR2bits.BCL1IF;
}

static uint8_t i2c_start(void)
{
    if ((SSP1CON2 & 0x1F) || (SSP1STAT & 0x04)) return 0;
    PIR1bits.SSP1IF = 0;
    PIR2bits.BCL1IF = 0;
    SSP1CON1bits.WCOL = 0;
    SSP1CON2bits.SEN = 1;
    return i2c_bekle();
}

static uint8_t i2c_stop(void)
{
    if (SSP1CON2 & 0x1F) return 0;
    PIR1bits.SSP1IF = 0;
    SSP1CON2bits.PEN = 1;
    return i2c_bekle();
}

static uint8_t i2c_yaz(uint8_t veri)
{
    PIR1bits.SSP1IF = 0;
    SSP1BUF = veri;
    if (SSP1CON1bits.WCOL) return 0;
    return i2c_bekle() && !SSP1CON2bits.ACKSTAT;
}

/* Fail boundedly, reset MSSP, let main retry OLED initialization. */
static uint8_t oled_gonder(uint8_t kontrol, const uint8_t *veri, uint8_t n)
{
    if (!i2c_start()) { i2c_init(); return 0; }
    if (!i2c_yaz(OLED_ADRES << 1) || !i2c_yaz(kontrol)) goto fail;
    while (n--)
        if (!i2c_yaz(*veri++)) goto fail;
    if (!i2c_stop()) { i2c_init(); return 0; }
    return 1;
fail:
    (void)i2c_stop();
    i2c_init();
    return 0;
}

// 5x7 OLED fontu: rakamlar ve buyuk harfler
static const uint8_t font[36][5] = {
 {0x3E,0x51,0x49,0x45,0x3E}, {0,0x42,0x7F,0x40,0},
 {0x42,0x61,0x51,0x49,0x46}, {0x21,0x41,0x45,0x4B,0x31},
 {0x18,0x14,0x12,0x7F,0x10}, {0x27,0x45,0x45,0x45,0x39},
 {0x3C,0x4A,0x49,0x49,0x30}, {1,0x71,9,5,3},
 {0x36,0x49,0x49,0x49,0x36}, {6,0x49,0x49,0x29,0x1E},
 {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36},
 {0x3E,0x41,0x41,0x41,0x22}, {0x7F,0x41,0x41,0x22,0x1C},
 {0x7F,0x49,0x49,0x49,0x41}, {0x7F,9,9,9,1},
 {0x3E,0x41,0x49,0x49,0x7A}, {0x7F,8,8,8,0x7F},
 {0,0x41,0x7F,0x41,0}, {0x20,0x40,0x41,0x3F,1},
 {0x7F,8,0x14,0x22,0x41}, {0x7F,0x40,0x40,0x40,0x40},
 {0x7F,2,0x0C,2,0x7F}, {0x7F,4,8,0x10,0x7F},
 {0x3E,0x41,0x41,0x41,0x3E}, {0x7F,9,9,9,6},
 {0x3E,0x41,0x51,0x21,0x5E}, {0x7F,9,0x19,0x29,0x46},
 {0x46,0x49,0x49,0x49,0x31}, {1,1,0x7F,1,1},
 {0x3F,0x40,0x40,0x40,0x3F}, {0x1F,0x20,0x40,0x20,0x1F},
 {0x3F,0x40,0x38,0x40,0x3F}, {0x63,0x14,8,0x14,0x63},
 {7,8,0x70,8,7}, {0x61,0x51,0x49,0x45,0x43}
};

static uint8_t karakter(char c, uint8_t sutun)
{
    if (c >= '0' && c <= '9') return font[c-'0'][sutun];
    if (c >= 'A' && c <= 'Z') return font[c-'A'+10][sutun];
    if (c == ':') return sutun == 2 ? 0x36 : 0;
    if (c == '.') return sutun == 2 ? 0x60 : 0;
    if (c == '-') return 8;
    if (c == '/') return (uint8_t)(0x20U >> sutun);
    return 0;
}


uint8_t oled_satir(uint8_t sayfa, const char *yazi)
{
    uint8_t konum[] = {0xB0 | sayfa, 0, 0x10};
    uint8_t veri[128] = {0}, i, j;
    if (sayfa >= 8U) return 0;
    for (i = 0; i < 21 && *yazi; i++, yazi++)
        for (j = 0; j < 5; j++) veri[i*6+j] = karakter(*yazi, j);
    return oled_gonder(0, konum, 3) && oled_gonder(0x40, veri, 128);
}

uint8_t oled_baslat(void)
{
    static const uint8_t ayar[] = {0xAE,0xD5,0x80,0xA8,0x3F,0xD3,0,
        0x40,0x8D,0x14,0x20,2,0xA1,0xC8,0xDA,0x12,
        0x81,0x7F,0xD9,0xF1,0xDB,0x40,0xA4,0xA6,0x2E};
    static const uint8_t ac[] = {0xAF};
    uint8_t i;
    i2c_init();
    if (!oled_gonder(0, ayar, sizeof(ayar))) return 0;
    for (i = 0; i < 8; i++)
        if (!oled_satir(i, "")) return 0;
    return oled_gonder(0, ac, 1);
}

uint8_t oled_hiz_limit(uint32_t hiz10, uint8_t limit, uint8_t gecerli)
{
    char yazi[24];
    if (gecerli)
        sprintf(yazi, "HIZ: %lu.%lu KM/H", (unsigned long)(hiz10/10UL),
                (unsigned long)(hiz10%10UL));
    else sprintf(yazi, "HIZ: -- KM/H");
    if (!oled_satir(0, yazi)) return 0;
    sprintf(yazi, "LIMIT: %u KM/H", (unsigned int)limit);
    return oled_satir(2, yazi);
}
