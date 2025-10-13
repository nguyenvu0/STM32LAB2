/*
 * exercise10.c
 */

#include "exercise10.h"
#include "exercise9.h"

extern const int MAX_LED_MATRIX;
extern int index_led_matrix;
extern uint8_t matrix_buffer[8];

#define TIMER_SCAN_LED        13
#define TIME_SCAN_LED         2      // 20ms per row (assuming 10ms tick)

#define TIMER_UPDATE_BUFFER   14
#define TIME_UPDATE_BUFFER    8      // 80ms per shift (assuming 10ms tick)

#define TIMER_MAIN_LOOP       15
#define TIME_MAIN_LOOP        10

static int main_loop_flag = 0;

void exercise10_init()
{
    setTimer(TIMER_SCAN_LED, TIME_SCAN_LED);
    setTimer(TIMER_UPDATE_BUFFER, TIME_UPDATE_BUFFER);
    setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
}

void exercise10_run()
{
    if (isFlag(TIMER_MAIN_LOOP)) {
        main_loop_flag = 1;
        setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
    }
}

void exercise10_main_loop()
{
    if (main_loop_flag == 0) return;
    main_loop_flag = 0;

    if (isFlag(TIMER_SCAN_LED))
    {
        updateLEDMatrix(index_led_matrix);
        index_led_matrix++;
        if (index_led_matrix >= MAX_LED_MATRIX) index_led_matrix = 0;
        setTimer(TIMER_SCAN_LED, TIME_SCAN_LED);
    }

    if (isFlag(TIMER_UPDATE_BUFFER))
    {
        shift_left_matrix();
        setTimer(TIMER_UPDATE_BUFFER, TIME_UPDATE_BUFFER);
    }
}

void shift_left_matrix()
{
    for (int i = 0; i < MAX_LED_MATRIX; ++i)
    {
        matrix_buffer[i] = (uint8_t)((matrix_buffer[i] << 1) | (matrix_buffer[i] >> 7));
    }
}


