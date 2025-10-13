
#include "main.h"   // Include main.h first for GPIO definitions
#include "exercise1.h"
#include "software_timer.h"

#define LED_ON   GPIO_PIN_RESET   // vì LED dùng loại common anode
#define LED_OFF  GPIO_PIN_SET

#define ENABLE_SEG  GPIO_PIN_RESET
#define DISABLE_SEG GPIO_PIN_SET

#define TIMER_7SEG 0
#define TIME_7SEG 500

#define TIMER_LED_BLINKY 1
#define TIME_LED_BLINKY 1000

typedef enum
{
	INIT,
	LED1,
	LED2
} Exercise1_State;

Exercise1_State ex1_state = INIT;

/**
  * @brief Use for testing all GPIOs necessary
  */
void exercise1_init()
{
	// Initialize all seven-segment displays to OFF state
	HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, DISABLE_SEG);
	HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, DISABLE_SEG);
	HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, DISABLE_SEG);
	HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, DISABLE_SEG);
	
	// Initialize all segments to OFF
	HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_OFF);
	HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_OFF);
	HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_OFF);
	HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_OFF);
	HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_OFF);
	HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_OFF);
	HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_OFF);

	// Initialize timers
	setTimer(TIMER_7SEG, TIME_7SEG);
	setTimer(TIMER_LED_BLINKY, TIME_LED_BLINKY);
	
	// Ensure all seven-segments are initially disabled
	HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, DISABLE_SEG);
	HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, DISABLE_SEG);
	HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, DISABLE_SEG);
	HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, DISABLE_SEG);
}

/**
  * @brief Main FSM
  */
void exercise1_run()
{
	// Handle seven-segment display switching logic
	switch (ex1_state) {
		case INIT:
			ex1_state = LED1;
			setTimer(TIMER_7SEG, TIME_7SEG);  // Initialize timer
			break;

		case LED1:
			display7SEG(1);  // Display number "1"
			enable_seg(0);   // Enable first seven-segment

			if (isFlag(TIMER_7SEG)) {
				ex1_state = LED2;
				setTimer(TIMER_7SEG, TIME_7SEG);  // Reset timer for next state
			}
			break;

		case LED2:
			display7SEG(2);  // Display number "2"
			enable_seg(1);   // Enable second seven-segment

			if (isFlag(TIMER_7SEG)) {
				ex1_state = LED1;
				setTimer(TIMER_7SEG, TIME_7SEG);  // Reset timer for next state
			}
			break;

		default:
			break;
	}

	// Handle LED blinking
	if (isFlag(TIMER_LED_BLINKY)) {
		HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
		setTimer(TIMER_LED_BLINKY, TIME_LED_BLINKY);  // Reset timer for continuous blinking
	}
}

/**
  * @brief Display a number (0–9) on 7SEG
  */
void display7SEG(int num)
{
	switch (num) {
		case 0:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_OFF);
			break;
		case 1:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_OFF);
			break;
		case 2:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_ON);
			break;
		case 3:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_ON);
			break;
		case 4:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_ON);
			break;
		case 5:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_ON);
			break;
		case 6:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_ON);
			break;
		case 7:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_OFF);
			break;
		case 8:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_ON);
			break;
		case 9:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_ON);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_ON);
			break;
		default:
			HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, LED_OFF);
			HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, LED_OFF);
			break;
	}
}

/**
  * @brief Enable the specific 7SEG display
  */
void enable_seg(int num)
{
	switch (num) {
		case 0:
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, ENABLE_SEG);
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, DISABLE_SEG);
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, DISABLE_SEG);
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, DISABLE_SEG);
			break;
		case 1:
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, DISABLE_SEG);
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, ENABLE_SEG);
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, DISABLE_SEG);
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, DISABLE_SEG);
			break;
		case 2:
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, DISABLE_SEG);
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, DISABLE_SEG);
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, ENABLE_SEG);
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, DISABLE_SEG);
			break;
		case 3:
			HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, DISABLE_SEG);
			HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, DISABLE_SEG);
			HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, DISABLE_SEG);
			HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, ENABLE_SEG);
			break;
		default:
			break;
	}
}
