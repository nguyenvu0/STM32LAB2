#include "software_timer.h"

#define TICK 10  // 10ms mỗi lần gọi timerRun()

int timer_counter[MAX_TIMERS] = {0};
int timer_flag[MAX_TIMERS] = {0};

void setTimer(int index, int duration)
{
    if (index >= MAX_TIMERS) return;
    timer_counter[index] = duration / TICK;
    timer_flag[index] = 0;
}

int isFlag(int index)
{
    if (index >= MAX_TIMERS) return 0;
    if (timer_flag[index] == 1)
    {
        timer_flag[index] = 0; // clear flag sau khi đọc
        return 1;
    }
    return 0;
}

void timerRun(void)
{
    for (int i = 0; i < MAX_TIMERS; i++)
    {
        if (timer_counter[i] > 0)
        {
            timer_counter[i]--;
            if (timer_counter[i] <= 0)
                timer_flag[i] = 1;
        }
    }
}
