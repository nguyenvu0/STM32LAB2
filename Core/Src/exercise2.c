
 #include "exercise2.h"
 #include "exercise1.h" // dùng display7SEG() và enable_seg()
 
//================= DEFINE =================//
#define TIMER_7SEG         1
#define TIME_7SEG          500     // 500ms switching time
#define TIMER_DOT          2
#define TIME_DOT           1000    // 1 second for DOT blinking
#define TIMER_LED_BLINKY   3
#define TIME_LED_BLINKY    1000

//================= STATE MACHINE =================//
typedef enum {
    INIT,
    LED3,  // Display "3" on third seven-segment
    LED4   // Display "0" on fourth seven-segment
} Exercise2_State;
 
 Exercise2_State ex2_state = INIT;
 
 //================= FUNCTION =================//
void exercise2_init() {
    // Disable all seven-segment displays initially
    HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_SET);

    // Initialize timers
    setTimer(TIMER_7SEG, TIME_7SEG);
    setTimer(TIMER_DOT, TIME_DOT);
    setTimer(TIMER_LED_BLINKY, TIME_LED_BLINKY);

    ex2_state = LED3;
}
 
 //================================================//
void exercise2_run() {
    switch (ex2_state) {
    case LED3:
        display7SEG(3);  // Display "3" on third seven-segment
        enable_seg(2);   // Enable EN2
        if (isFlag(TIMER_7SEG)) {
            ex2_state = LED4;
            setTimer(TIMER_7SEG, TIME_7SEG);
        }
        break;

    case LED4:
        display7SEG(0);  // Display "0" on fourth seven-segment
        enable_seg(3);   // Enable EN3
        if (isFlag(TIMER_7SEG)) {
            ex2_state = LED3;
            setTimer(TIMER_7SEG, TIME_7SEG);
        }
        break;

    default:
        ex2_state = LED3;
        setTimer(TIMER_7SEG, TIME_7SEG);
        break;
    }
 
    // Blink DOT LEDs (two LEDs connected to PA4)
    if (isFlag(TIMER_DOT)) {
        HAL_GPIO_TogglePin(DOT_GPIO_Port, DOT_Pin);  // Toggle both DOT LEDs
        setTimer(TIMER_DOT, TIME_DOT);
    }
 
     // LED đỏ nhấp nháy 1s
     if (isFlag(TIMER_LED_BLINKY)) {
         HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
         setTimer(TIMER_LED_BLINKY, TIME_LED_BLINKY);
     }
 }
 