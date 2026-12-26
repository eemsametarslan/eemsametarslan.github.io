// PIC18F45K22 - XC8 2.46 - Hiz Radari
#include <xc.h>
#include <stdint.h>
#include "oled.h"

#pragma config FOSC = INTIO67
#pragma config PLLCFG = OFF
#pragma config WDTEN = OFF
#pragma config LVP = OFF
#pragma config XINST = OFF
#pragma config MCLRE = EXTMCLR
#pragma config BOREN = OFF

#define _XTAL_FREQ 8000000UL
#define MESAFE_MM 50UL
#define LIMIT_KMH 5U           // Sabit hiz limiti
#define SENSOR_AKTIF 0          // DO: nesne algilaninca LOW
#define LED LATCbits.LATC2      // RC2, pin 17 (LED1 ve J3)

enum { BEKLE, HAZIR, OLCUM, SONUC };
volatile uint8_t durum = BEKLE, alarm = 0;
volatile uint16_t tasma = 0, sure_ms = 0, flasor_ms = 0;
volatile uint32_t olcum = 0;
uint32_t son_olcum = 0, hiz10 = 0;

// INT0: RB0 (33), INT1: RB1 (34)
void __interrupt() kesme(void)
{
    if (INTCONbits.INT0IF) {
        INTCONbits.INT0IF = 0;
        if (durum == HAZIR && PORTBbits.RB1 != SENSOR_AKTIF && !INTCON3bits.INT1IF) {
            T1CONbits.TMR1ON = 0;
            TMR1H = 0;
            TMR1L = 0;
            PIR1bits.TMR1IF = 0;
            tasma = sure_ms = 0;
            T1CONbits.TMR1ON = 1;
            durum = OLCUM;
        }
    }

    if (INTCON3bits.INT1IF) {
        INTCON3bits.INT1IF = 0;
        if (durum == OLCUM) {
            uint8_t lo, hi;
            T1CONbits.TMR1ON = 0;
            lo = TMR1L;          // RD16: once alt byte okunur
            hi = TMR1H;
            if (PIR1bits.TMR1IF) {
                tasma++;
                PIR1bits.TMR1IF = 0;
            }
            olcum = ((uint32_t)tasma << 16) | ((uint16_t)hi << 8) | lo;
            durum = SONUC;
        } else if (durum == HAZIR) {
            durum = BEKLE;       // Sensor 2 once gelirse ters yon
            sure_ms = 0;
        }
    }

    if (PIR1bits.TMR1IF) {       // 16-bit sayac tasmasi
        PIR1bits.TMR1IF = 0;
        tasma++;
    }

    if (PIR1bits.TMR2IF) {       // Her 1 ms
        PIR1bits.TMR2IF = 0;
        if (durum == OLCUM && ++sure_ms >= 10000U) {
            T1CONbits.TMR1ON = 0;
            olcum = 0;           // Ikinci sensor gelmedi
            durum = SONUC;
        }
        if (durum == BEKLE) {
            if (PORTBbits.RB0 != SENSOR_AKTIF &&
                PORTBbits.RB1 != SENSOR_AKTIF) {
                if (++sure_ms >= 30) durum = HAZIR;
            } else sure_ms = 0;
        }
        if (alarm) {
            LED = (flasor_ms < 250U);
            if (++flasor_ms == 500U) flasor_ms = 0;
        } else {
            LED = 0;
            flasor_ms = 0;
        }
    }
}

static void ekran(void)
{
    oled_hiz_limit(hiz10, LIMIT_KMH, son_olcum != 0);
    if (alarm) oled_satir(4, "LIMIT ASILDI");
    else if (son_olcum) oled_satir(4, "LIMIT ICINDE");
    else oled_satir(4, "ARAC BEKLENIYOR");
}

static void baslat(void)
{
    OSCCON = 0x62;                // Dahili 8 MHz
    OSCTUNEbits.PLLEN = 0;
    ANSELA = ANSELB = ANSELC = ANSELD = ANSELE = 0;
    LATA = 0;
    TRISA = 0xFC;                 // RA0 / RA1 bos, cikis LOW
    TRISB = 0xFF;
    LATC = 0;
    TRISC = 0xFB;                 // RC2 cikis, RC3/RC4 I2C giris
    WPUB = 3;
    INTCON2bits.RBPU = 0;

    T1GCON = 0;
    T1CON = 0x32;                // Fosc/4, 1:8 prescaler, RD16, kapali
    TMR1H = 0;
    TMR1L = 0;
    T2CON = 0;
    TMR2 = 0;
    PR2 = 124;
    T2CON = 0x06;                // 1:16 prescaler -> 1 ms
    RCONbits.IPEN = 0;
    INTCON2bits.INTEDG0 = (SENSOR_AKTIF != 0);
    INTCON2bits.INTEDG1 = (SENSOR_AKTIF != 0);
    PIR1bits.TMR1IF = PIR1bits.TMR2IF = 0;
    PIE1bits.TMR1IE = PIE1bits.TMR2IE = 1;
    INTCON3 = 0x08;              // INT1IE
    INTCON = 0xD0;               // GIE, PEIE, INT0IE
}

void main(void)
{
    baslat();
    __delay_ms(200);
    oled_baslat();
    ekran();

    while (1) {
        if (durum == SONUC) {
            INTCONbits.GIE = 0;
            son_olcum = olcum;
            sure_ms = 0;
            durum = BEKLE;
            INTCONbits.GIE = 1;
            if (son_olcum < 250UL) son_olcum = 0;
            // Timer1 adimi 4 us: hiz*10 = mesafe(mm)*9000/sayac
            hiz10 = son_olcum ? (MESAFE_MM*9000UL + son_olcum/2)/son_olcum : 0;
            alarm = son_olcum && MESAFE_MM*9000UL > (uint32_t)LIMIT_KMH*10UL*son_olcum;
            ekran();
        }
    }
}
