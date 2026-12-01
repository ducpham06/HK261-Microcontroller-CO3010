#include "software_timer.h"

static int timer_counter[NUM_TIMERS];
static int timer_flag[NUM_TIMERS];

void setTimer(int id, int duration_ms) {
    timer_counter[id] = duration_ms / TICK_MS;
    timer_flag[id] = 0;
}

int isTimerExpired(int id) {
    if (timer_flag[id] == 0) return 0;
    timer_flag[id] = 0;
    return 1;
}

void timer_Run(void) {
    for (int i = 0; i < NUM_TIMERS; i++) {
        if (timer_counter[i] <= 0) continue;
        timer_counter[i]--;
        if (timer_counter[i] == 0) timer_flag[i] = 1;
    }
}
