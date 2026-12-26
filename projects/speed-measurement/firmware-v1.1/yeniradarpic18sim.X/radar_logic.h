#ifndef RADAR_LOGIC_H
#define RADAR_LOGIC_H
#include <stdint.h>

#define MESAFE_MM 50UL
#define LIMIT_DEFAULT 5U
#define LIMIT_MIN 1U
#define LIMIT_MAX 30U
#define BUTTON_DEBOUNCE_MS 25U
#define MIN_TICKS 250UL       /* 1 ms */
#define MAX_TICKS 2500000UL   /* 10 s */
#define CLEAR_MS 30U
#define FILTER_SAMPLES 2U
#define TIMEOUT_MS 10000U
#define FLASH_HALF_MS 250U
#define EDGE1 1U
#define EDGE2 2U

enum { WAIT_CLEAR, ARMED, FILTER_FIRST, MEASURING, FILTER_SECOND };
enum { WAITING, VALID, INVALID, REVERSE, TIMEOUT, BLOCKED };

typedef struct {
    uint8_t phase, status, alarm, led, samples, quiet;
    uint8_t limit, button_candidate, button_count, buttons_armed;
    uint16_t elapsed_ms, blocked1_ms, blocked2_ms, flash_ms, revision;
    uint32_t first_tick, pending_ticks, result_ticks;
} Radar;

void radar_init(volatile Radar *r);
void radar_edges(volatile Radar *r, uint8_t edges, uint8_t s1, uint8_t s2, uint32_t ticks);
void radar_tick(volatile Radar *r, uint8_t s1, uint8_t s2);
void radar_buttons(volatile Radar *r, uint8_t plus, uint8_t minus);
uint32_t radar_speed10(uint32_t ticks);
#endif
