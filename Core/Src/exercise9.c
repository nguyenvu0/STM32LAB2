/*
 * exercise9.c
 */

#include "exercise9.h"

#define TIMER_MATRIX       11
#define TIME_MATRIX        2      // scan each row every 2*10ms = 20ms

#define TIMER_MAIN_LOOP    12
#define TIME_MAIN_LOOP     10

#define ENABLE_LED         GPIO_PIN_RESET
#define UNABLE_LED         GPIO_PIN_SET

#define ROW0_ON HAL_GPIO_WritePin(ROW0_GPIO_Port, ROW0_Pin, GPIO_PIN_RESET)
#define ROW1_ON HAL_GPIO_WritePin(ROW1_GPIO_Port, ROW1_Pin, GPIO_PIN_RESET)
#define ROW2_ON HAL_GPIO_WritePin(ROW2_GPIO_Port, ROW2_Pin, GPIO_PIN_RESET)
#define ROW3_ON HAL_GPIO_WritePin(ROW3_GPIO_Port, ROW3_Pin, GPIO_PIN_RESET)
#define ROW4_ON HAL_GPIO_WritePin(ROW4_GPIO_Port, ROW4_Pin, GPIO_PIN_RESET)
#define ROW5_ON HAL_GPIO_WritePin(ROW5_GPIO_Port, ROW5_Pin, GPIO_PIN_RESET)
#define ROW6_ON HAL_GPIO_WritePin(ROW6_GPIO_Port, ROW6_Pin, GPIO_PIN_RESET)
#define ROW7_ON HAL_GPIO_WritePin(ROW7_GPIO_Port, ROW7_Pin, GPIO_PIN_RESET)

#define ROW0_OFF HAL_GPIO_WritePin(ROW0_GPIO_Port, ROW0_Pin, GPIO_PIN_SET)
#define ROW1_OFF HAL_GPIO_WritePin(ROW1_GPIO_Port, ROW1_Pin, GPIO_PIN_SET)
#define ROW2_OFF HAL_GPIO_WritePin(ROW2_GPIO_Port, ROW2_Pin, GPIO_PIN_SET)
#define ROW3_OFF HAL_GPIO_WritePin(ROW3_GPIO_Port, ROW3_Pin, GPIO_PIN_SET)
#define ROW4_OFF HAL_GPIO_WritePin(ROW4_GPIO_Port, ROW4_Pin, GPIO_PIN_SET)
#define ROW5_OFF HAL_GPIO_WritePin(ROW5_GPIO_Port, ROW5_Pin, GPIO_PIN_SET)
#define ROW6_OFF HAL_GPIO_WritePin(ROW6_GPIO_Port, ROW6_Pin, GPIO_PIN_SET)
#define ROW7_OFF HAL_GPIO_WritePin(ROW7_GPIO_Port, ROW7_Pin, GPIO_PIN_SET)

static GPIO_TypeDef *PORT_OF_ROW[8] = {
    ROW0_GPIO_Port,
    ROW1_GPIO_Port,
    ROW2_GPIO_Port,
    ROW3_GPIO_Port,
    ROW4_GPIO_Port,
    ROW5_GPIO_Port,
    ROW6_GPIO_Port,
    ROW7_GPIO_Port
};

static uint16_t PIN_OF_ROW[8] = {
    ROW0_Pin,
    ROW1_Pin,
    ROW2_Pin,
    ROW3_Pin,
    ROW4_Pin,
    ROW5_Pin,
    ROW6_Pin,
    ROW7_Pin
};

static GPIO_TypeDef *PORT_OF_COL[8] = {
    ENM0_GPIO_Port,
    ENM1_GPIO_Port,
    ENM2_GPIO_Port,
    ENM3_GPIO_Port,
    ENM4_GPIO_Port,
    ENM5_GPIO_Port,
    ENM6_GPIO_Port,
    ENM7_GPIO_Port,
};

static uint16_t PIN_OF_COL[8] = {
    ENM0_Pin,
    ENM1_Pin,
    ENM2_Pin,
    ENM3_Pin,
    ENM4_Pin,
    ENM5_Pin,
    ENM6_Pin,
    ENM7_Pin
};

const int MAX_LED_MATRIX = 8;
int index_led_matrix = 0;
static int main_loop_flag = 0;

// Letter 'A' pattern (active-low columns, rows active-low enable)
uint8_t matrix_buffer[8] = {
    0b00011000,
    0b00111100,
    0b01100110,
    0b01100110,
    0b01111110,
    0b01111110,
    0b01100110,
    0b01100110
};

void exercise9_init()
{
    // Turn all rows off initially
    ROW0_OFF; ROW1_OFF; ROW2_OFF; ROW3_OFF;
    ROW4_OFF; ROW5_OFF; ROW6_OFF; ROW7_OFF;

    // Turn all columns off
    for (int i = 0; i < 8; i++) {
        HAL_GPIO_WritePin(PORT_OF_COL[i], PIN_OF_COL[i], UNABLE_LED);
    }

    setTimer(TIMER_MATRIX, TIME_MATRIX);
    setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
}

void exercise9_run()
{
    if (isFlag(TIMER_MAIN_LOOP)) {
        main_loop_flag = 1;
        setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
    }
}

void exercise9_main_loop()
{
    if (main_loop_flag == 0) return;
    main_loop_flag = 0;

    if (isFlag(TIMER_MATRIX))
    {
        updateLEDMatrix(index_led_matrix);
        index_led_matrix++;
        if (index_led_matrix >= MAX_LED_MATRIX) index_led_matrix = 0;
        setTimer(TIMER_MATRIX, TIME_MATRIX);
    }
}

void updateLEDMatrix(int idx)
{
    // turn all rows off first
    ROW0_OFF; ROW1_OFF; ROW2_OFF; ROW3_OFF;
    ROW4_OFF; ROW5_OFF; ROW6_OFF; ROW7_OFF;

    // write columns for current row
    displayRow(matrix_buffer[idx]);

    // enable current row (active-low)
    enableRow(idx);
}

void displayRow(uint8_t buffer_data)
{
    for (int i = 0; i < 8; ++i)
    {
        uint8_t bit = (buffer_data & 0x80) ? 1 : 0;
        HAL_GPIO_WritePin(PORT_OF_COL[i], PIN_OF_COL[i], bit ? ENABLE_LED : UNABLE_LED);
        buffer_data <<= 1;
    }
}

void enableRow(int idx)
{
    // ensure only one row is enabled at a time
    for (int i = 0; i < 8; i++) {
        HAL_GPIO_WritePin(PORT_OF_ROW[i], PIN_OF_ROW[i], GPIO_PIN_SET);
    }
    HAL_GPIO_WritePin(PORT_OF_ROW[idx], PIN_OF_ROW[idx], GPIO_PIN_RESET);
}


