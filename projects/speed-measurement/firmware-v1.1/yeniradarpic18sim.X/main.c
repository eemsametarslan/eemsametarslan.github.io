/*
 * PIC18F45K22 - firmware V1.1 - candidate for validation.
 * MPLAB X / XC8 2.46. Keep tested V1.0 separately.
 * RB0/INT0 sensor 1, RB1/INT1 sensor 2 (active LOW).
 * RC2 red warning LED; RC3 SCL, RC4 SDA; OLED 0x3C.
 * 50 mm; limit defaults to 5 km/h, adjustable 1..30 via RA0 / RA1.
 * MCLR reset switch and green power LED are hardware only.
 */
#include <xc.h>
#include <stdint.h>
#include "radar_logic.h"
#include "oled.h"

#pragma config FOSC = INTIO67
#pragma config PLLCFG = OFF
#pragma config WDTEN = ON
#pragma config WDTPS = 1024   /* nominal 4.096 s, not a precision timer */
#pragma config BOREN = SBORDIS
#pragma config BORV = 285     /* nominal 2.85 V MCU reset only */
#pragma config PWRTEN = ON
#pragma config STVREN = ON
#pragma config LVP = OFF
#pragma config XINST = OFF
#pragma config MCLRE = EXTMCLR
#pragma config PBADEN = OFF

#define _XTAL_FREQ 8000000UL
#define OLED_RETRY_MS 500UL
#define OLED_REFRESH_MS 1000UL
#define LED LATCbits.LATC2

static volatile Radar radar;
static volatile uint16_t timer1_high;
static volatile uint32_t ms_counter;

/* Timer1 free-running at 4 us/tick. RD16: read low then high.
 * Re-snapshot if an overflow is pending; clear/increment separately in ISR.
 */
static uint32_t timer1_now(void)
{
    uint16_t high = timer1_high;
    uint8_t lo = TMR1L;
    uint8_t hi = TMR1H;
    if (PIR1bits.TMR1IF) {
        ++high;
        lo = TMR1L;
        hi = TMR1H;
    }
    return ((uint32_t)high << 16) | ((uint16_t)hi << 8) | lo;
}

void __interrupt() kesme(void)
{
    uint8_t edges = 0;
    uint8_t pins;
    if (INTCONbits.INT0IF) {
        INTCONbits.INT0IF = 0;
        edges |= EDGE1;
    }
    if (INTCON3bits.INT1IF) {
        INTCON3bits.INT1IF = 0;
        edges |= EDGE2;
    }
    if (edges) {
        uint32_t ticks = timer1_now();
        pins = PORTB;
        radar_edges(&radar, edges, !(pins & 1U), !(pins & 2U), ticks);
    }
    if (PIR1bits.TMR1IF) {
        PIR1bits.TMR1IF = 0;
        ++timer1_high;
    }
    if (PIR1bits.TMR2IF) {
        PIR1bits.TMR2IF = 0;
        ++ms_counter;
        pins = PORTB;
        {
            uint8_t buttons = PORTA;
            radar_buttons(&radar, !(buttons & 1U), !(buttons & 2U));
        }
        radar_tick(&radar, !(pins & 1U), !(pins & 2U));
        LED = radar.led;
    }
}

static void baslat(void)
{
    INTCON = 0;
    INTCON3 = 0;
    OSCCON = 0x62;
    OSCTUNEbits.PLLEN = 0;
    ANSELA = ANSELB = ANSELC = ANSELD = ANSELE = 0;
    /* RA0/RA1 active LOW; external 10k pull-ups per schematic. */
    LATA = 0;
    TRISA = 0xFF;
    TRISB = 0xFF;
    LATC = 0;
    TRISC = 0xFB;
    WPUB = 3;
    INTCON2bits.RBPU = 0;
    radar_init(&radar);
    timer1_high = 0;
    ms_counter = 0;

    T1GCON = 0;
    T1CON = 0x32;
    TMR1H = 0;
    TMR1L = 0;
    T2CON = 0;
    TMR2 = 0;
    PR2 = 124;
    RCONbits.IPEN = 0;
    INTCON2bits.INTEDG0 = INTCON2bits.INTEDG1 = 0;
    PIR1bits.TMR1IF = PIR1bits.TMR2IF = 0;
    PIE1bits.TMR1IE = PIE1bits.TMR2IE = 1;
    T1CONbits.TMR1ON = 1;
    T2CON = 0x06;
    INTCON3 = 0x08;
    INTCON = 0xD0;
}

static uint8_t ekran(uint8_t status, uint8_t alarm, uint8_t limit, uint32_t ticks)
{
    const char *text = "ARAC BEKLENIYOR";
    switch (status) {
        case VALID: text = alarm ? "LIMIT ASILDI" : "LIMIT ICINDE"; break;
        case INVALID: text = "HATALI OLCUM"; break;
        case REVERSE: text = "TERS YON"; break;
        case TIMEOUT: text = "ZAMAN ASIMI"; break;
        case BLOCKED: text = "SENSOR BLOKE"; break;
        default: break;
    }
    return oled_hiz_limit(radar_speed10(ticks), limit, status == VALID)
        && oled_satir(4, text);
}

void main(void)
{
    uint32_t now, last_feed = 0, retry_at = 0, last_draw = 0;
    uint32_t ticks;
    uint16_t revision, drawn_revision = 0;
    uint8_t status, alarm, limit, oled_ready = 0, redraw = 1;
    baslat();
    CLRWDT();
    __delay_ms(200);
    CLRWDT();

    for (;;) {
        /* Atomic snapshot of ISR data; never run OLED from the ISR. */
        uint8_t gie = INTCONbits.GIE;
        INTCONbits.GIE = 0;
        now = ms_counter;
        revision = radar.revision;
        status = radar.status;
        alarm = radar.alarm;
        limit = radar.limit;
        ticks = radar.result_ticks;
        INTCONbits.GIE = gie;

        /* A stuck main loop or missing timer progress does not feed WDT. */
        if (now != last_feed) {
            last_feed = now;
            CLRWDT();
        }

        /* Retry a failed/disconnected display without stopping measurement. */
        if (!oled_ready && (int32_t)(now - retry_at) >= 0) {
            oled_ready = oled_baslat();
            redraw = 1;
            if (!oled_ready) retry_at = now + OLED_RETRY_MS;
        }
        if (oled_ready && (redraw || revision != drawn_revision ||
                           now - last_draw >= OLED_REFRESH_MS)) {
            if (ekran(status, alarm, limit, ticks)) {
                drawn_revision = revision;
                last_draw = now;
                redraw = 0;
            } else {
                oled_ready = 0;
                retry_at = now + OLED_RETRY_MS;
            }
        }
    }
}
