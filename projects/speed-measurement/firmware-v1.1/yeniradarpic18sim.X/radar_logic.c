#include "radar_logic.h"

void radar_init(volatile Radar *r)
{
    r->phase = WAIT_CLEAR;
    r->status = WAITING;
    r->alarm = r->led = r->samples = r->quiet = 0;
    r->elapsed_ms = r->blocked1_ms = r->blocked2_ms = r->flash_ms = 0;
    r->revision = 0;
    r->limit = LIMIT_DEFAULT;
    r->button_candidate = r->button_count = r->buttons_armed = 0;
    r->first_tick = r->pending_ticks = r->result_ticks = 0;
}

uint32_t radar_speed10(uint32_t ticks)
{
    if (ticks < MIN_TICKS || ticks >= MAX_TICKS) return 0;
    return (MESAFE_MM * 9000UL + ticks/2UL)/ticks;
}

/* Compare the latest valid measurement without display rounding. */
static void update_alarm(volatile Radar *r)
{
    uint8_t alarm = (r->status == VALID &&
        MESAFE_MM * 9000UL > (uint32_t)r->limit * 10UL * r->result_ticks);
    if (!alarm || !r->alarm) r->flash_ms = 0;
    r->alarm = alarm;
    if (!alarm) r->led = 0;
}

static void publish(volatile Radar *r, uint8_t status, uint32_t ticks)
{
    r->status = status;
    r->result_ticks = status == VALID ? ticks : 0;
    update_alarm(r);
    ++r->revision;
    r->phase = WAIT_CLEAR;
    r->quiet = r->samples = 0;
    r->elapsed_ms = 0;
}

/* s1/s2: 1 = detected (physical pin LOW).
 * Store original edge timestamps, then qualify the pulses separately.
 */
void radar_edges(volatile Radar *r, uint8_t edges, uint8_t s1, uint8_t s2, uint32_t ticks)
{
    if (r->phase == WAIT_CLEAR) {
        r->quiet = 0;
        return;
    }
    if (r->phase == ARMED) {
        if (((edges & EDGE2) && s2) || ((edges & EDGE1) && s1 && s2)) {
            publish(r, REVERSE, 0);
        } else if ((edges & EDGE1) && s1) {
            r->first_tick = ticks;
            r->elapsed_ms = r->samples = 0;
            r->phase = FILTER_FIRST;
        }
        return;
    }
    if (r->phase == FILTER_FIRST && (edges & EDGE2) && s2) {
        publish(r, INVALID, 0);
        return;
    }
    if (r->phase == MEASURING && (edges & EDGE2) && s2) {
        uint32_t delta = ticks - r->first_tick;
        if (delta < MIN_TICKS) publish(r, INVALID, 0);
        else if (delta >= MAX_TICKS) publish(r, TIMEOUT, 0);
        else {
            r->pending_ticks = delta;
            r->samples = 0;
            r->phase = FILTER_SECOND;
        }
    }
}

/* Call once every 1 ms from Timer2. */
void radar_tick(volatile Radar *r, uint8_t s1, uint8_t s2)
{
    if (!s1) r->blocked1_ms = 0;
    else if (r->blocked1_ms < TIMEOUT_MS) ++r->blocked1_ms;
    if (!s2) r->blocked2_ms = 0;
    else if (r->blocked2_ms < TIMEOUT_MS) ++r->blocked2_ms;

    if (r->blocked1_ms >= TIMEOUT_MS || r->blocked2_ms >= TIMEOUT_MS) {
        if (r->status != BLOCKED) publish(r, BLOCKED, 0);
        r->phase = WAIT_CLEAR;
        r->quiet = 0;
    } else if (r->phase == WAIT_CLEAR) {
        if (s1 || s2) r->quiet = 0;
        else if (++r->quiet >= CLEAR_MS) {
            if (r->status == BLOCKED) publish(r, WAITING, 0);
            r->quiet = 0;
            r->phase = ARMED;
        }
    } else if (r->phase == FILTER_FIRST || r->phase == MEASURING || r->phase == FILTER_SECOND) {
        if (++r->elapsed_ms >= TIMEOUT_MS) publish(r, TIMEOUT, 0);
        else if (r->phase == FILTER_FIRST) {
            if (!s1) publish(r, INVALID, 0);
            else if (++r->samples >= FILTER_SAMPLES) {
                r->phase = MEASURING;
                r->samples = 0;
            }
        } else if (r->phase == FILTER_SECOND) {
            if (!s2) publish(r, INVALID, 0);
            else if (++r->samples >= FILTER_SAMPLES)
                publish(r, VALID, r->pending_ticks);
        }
    }

    if (r->alarm) {
        r->led = r->flash_ms < FLASH_HALF_MS;
        if (++r->flash_ms >= 2U * FLASH_HALF_MS) r->flash_ms = 0;
    } else {
        r->led = 0;
        r->flash_ms = 0;
    }
}


/* 1 ms call. 1 = pressed (LOW). Require 25 matching samples,
 * then exactly one step per press; require full release before next step.
 * Both buttons together are ignored. No autorepeat.
 */
void radar_buttons(volatile Radar *r, uint8_t plus, uint8_t minus)
{
    uint8_t raw = (plus ? 1U : 0U) | (minus ? 2U : 0U);
    uint8_t previous;
    if (raw != r->button_candidate) {
        r->button_candidate = raw;
        r->button_count = 1;
    } else if (r->button_count < BUTTON_DEBOUNCE_MS) {
        ++r->button_count;
    }
    if (r->button_count < BUTTON_DEBOUNCE_MS) return;

    if (raw == 0U) {
        r->buttons_armed = 1;
        return;
    }
    if (!r->buttons_armed) return;
    r->buttons_armed = 0;

    previous = r->limit;
    if (raw == 1U && r->limit < LIMIT_MAX) ++r->limit;
    else if (raw == 2U && r->limit > LIMIT_MIN) --r->limit;

    if (r->limit != previous) {
        update_alarm(r);
        ++r->revision;
    }
}
