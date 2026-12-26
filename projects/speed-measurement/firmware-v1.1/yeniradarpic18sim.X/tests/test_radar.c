/* Host-only tests; do not add this file to the MPLAB project. */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include "radar_logic.h"

static Radar r;
static void tick_n(unsigned n, uint8_t s1, uint8_t s2)
{
    while (n--) radar_tick(&r, s1, s2);
}
static void arm(void)
{
    radar_init(&r);
    tick_n(CLEAR_MS-1, 0, 0);
    assert(r.phase == WAIT_CLEAR);
    tick_n(1, 0, 0);
    assert(r.phase == ARMED);
}
static void first(uint32_t t)
{
    radar_edges(&r, EDGE1, 1, 0, t);
    assert(r.phase == FILTER_FIRST);
    tick_n(2, 1, 0);
    assert(r.phase == MEASURING);
    tick_n(1, 0, 0);
}
static void second(uint32_t t)
{
    radar_edges(&r, EDGE2, 0, 1, t);
    assert(r.phase == FILTER_SECOND);
    tick_n(2, 0, 1);
    assert(r.status == VALID);
}
static void valid(uint32_t start, uint32_t delta, uint8_t alarm, uint32_t speed10)
{
    arm();
    first(start);
    if (delta/250U > 3U) tick_n((unsigned)(delta/250U-3U),0,0);
    second(start+delta);
    assert(r.result_ticks == delta);
    assert(r.alarm == alarm);
    assert(radar_speed10(r.result_ticks) == speed10);
}

static void buttons(unsigned n, uint8_t plus, uint8_t minus)
{
    while (n--) radar_buttons(&r,plus,minus);
}
static void press(uint8_t plus, uint8_t minus)
{
    buttons(BUTTON_DEBOUNCE_MS,0,0);
    buttons(BUTTON_DEBOUNCE_MS,plus,minus);
    buttons(BUTTON_DEBOUNCE_MS,0,0);
}
int main(void)
{
    valid(1000, 15000, 0, 30); /* 60 ms: 3 km/h */
    puts("PASS: 60 ms / 3.0 km/h, alarm OFF");
    valid(1000, 9000, 0, 50); /* 36 ms: 5 km/h exactly */
    puts("PASS: 36 ms / 5.0 km/h exact, alarm OFF");
    valid(1000, 8999, 1, 50); /* display rounding does not affect alarm */
    puts("PASS: just above 5 km/h, alarm ON despite displayed 5.0");
    valid(1000, 4500, 1, 100); /* 18 ms: 10 km/h */
    puts("PASS: 18 ms / 10.0 km/h, alarm ON");
    r.flash_ms=0;
    unsigned high=0;
    for (unsigned i=0;i<1000;i++) {
        radar_tick(&r,0,0);
        high += r.led;
        assert(r.led == (i%500 < 250));
    }
    assert(high==500);
    puts("PASS: flasher 2 cycles, 250 ticks ON / 250 ticks OFF");

    arm(); radar_edges(&r,EDGE2,0,1,100);
    assert(r.status==REVERSE && !r.alarm && r.phase==WAIT_CLEAR);
    arm(); radar_edges(&r,EDGE1|EDGE2,1,1,100);
    assert(r.status==REVERSE && !r.alarm);
    puts("PASS: reverse/simultaneous edges rejected");

    arm(); radar_edges(&r,EDGE1,1,0,100);
    tick_n(1,1,0); tick_n(1,0,0);
    assert(r.status==INVALID && !r.alarm);
    arm(); first(1000);
    radar_edges(&r,EDGE2,0,1,5500); tick_n(1,0,1); tick_n(1,0,0);
    assert(r.status==INVALID && !r.alarm);
    puts("PASS: short sensor pulses rejected");

    arm(); first(1000);
    radar_edges(&r,EDGE2,0,1,1249);
    assert(r.status==INVALID && !r.alarm);
    puts("PASS: interval below 1 ms rejected");

    arm(); first(1000); tick_n(TIMEOUT_MS,0,0);
    assert(r.status==TIMEOUT && !r.alarm);
    puts("PASS: missing second sensor -> timeout");

    valid(1000,4500,1,100);
    tick_n(TIMEOUT_MS,0,1);
    assert(r.status==BLOCKED && !r.alarm && !r.led);
    tick_n(30,0,0);
    assert(r.status==WAITING && r.phase==ARMED);
    puts("PASS: stuck sensor clears alarm and rearms after 30 ms clear");

    valid(UINT32_MAX-1000U,9000,0,50);
    puts("PASS: 32-bit Timer1 tick wrap");

    valid(1000,4500,1,100); tick_n(CLEAR_MS,0,0); first(9000); second(24000);
    assert(!r.alarm && r.status==VALID);
    puts("PASS: later valid under-limit result clears old alarm");
    assert(radar_speed10(0)==0 && radar_speed10(249)==0 && radar_speed10(MAX_TICKS)==0);
    puts("PASS: invalid calculation bounds");

    arm();
    assert(r.limit==5);
    buttons(25,0,0);
    for (unsigned i=0;i<10;i++) { buttons(1,1,0); buttons(1,0,0); }
    buttons(24,1,0);
    assert(r.limit==5);
    buttons(1,1,0);
    assert(r.limit==6);
    buttons(1000,1,0);
    assert(r.limit==6);
    buttons(25,0,0);
    press(0,1);
    assert(r.limit==5);
    puts("PASS: button debounce, single step per press and release");

    press(1,1);
    assert(r.limit==5);
    for (unsigned i=0;i<40;i++) press(1,0);
    assert(r.limit==30);
    for (unsigned i=0;i<40;i++) press(0,1);
    assert(r.limit==1);
    puts("PASS: simultaneous buttons ignored; limits bounded at 1 and 30");

    valid(1000,4500,1,100);
    for (unsigned i=0;i<5;i++) press(1,0);
    assert(r.limit==10 && r.status==VALID && !r.alarm);
    press(0,1);
    assert(r.limit==9 && r.alarm);
    puts("PASS: limit adjustment re-evaluates latest valid measurement");

    radar_init(&r);
    buttons(100,1,0);
    assert(r.limit==5);
    buttons(25,0,0);
    press(1,0);
    assert(r.limit==6);
    radar_init(&r);
    assert(r.limit==5);
    puts("PASS: held-at-start button ignored; reset restores default");
    puts("All 17 test groups passed (portable logic only; not a PIC/Proteus test).");
    return 0;
}
