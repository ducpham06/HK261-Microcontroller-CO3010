#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define TICK_MS      10
#define NUM_TIMERS   2
#define TIMER_RESEND 0
#define TIMER_LED    1

void setTimer(int id, int duration_ms);
int isTimerExpired(int id);
void timer_Run(void);

#endif
