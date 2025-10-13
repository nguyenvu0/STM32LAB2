

#include "exercise8.h"
#include "software_timer.h"
#include "exercise3.h" // dùng update7SEG()
#include "exercise2.h" // dùng exercise2_init()

// Safe write helpers for optional GREEN/YELLOW LEDs
#ifdef LED_GREEN_Pin
#define GREEN_WRITE(state) HAL_GPIO_WritePin(LED_GREEN_GPIO_Port, LED_GREEN_Pin, (state))
#else
#define GREEN_WRITE(state) do { (void)(state); } while(0)
#endif

#ifdef LED_YELLOW_Pin
#define YELLOW_WRITE(state) HAL_GPIO_WritePin(LED_YELLOW_GPIO_Port, LED_YELLOW_Pin, (state))
#else
#define YELLOW_WRITE(state) do { (void)(state); } while(0)
#endif

// Forward declaration
static void updateTrafficBuffer(int count);
 
 #define TIMER_TRAFFIC 1
 #define TIMER_7SEG 2
 #define TIMER_MAIN_LOOP 3

 #define TIME_RED    5000
 #define TIME_GREEN  3000
 #define TIME_YELLOW 2000
 #define TIME_7SEG   250
 #define TIME_MAIN_LOOP 10
 
 // LED state
 enum {
     RED,
     GREEN,
     YELLOW
 } traffic_state;
 
extern int led_buffer[4];
extern int index_led;
static int counter = 0;  // đếm giây còn lại
static int main_loop_flag = 0;  // flag for main loop processing
 
 void exercise8_init(void)
 {
     exercise2_init();
     traffic_state = RED;
     counter = TIME_RED / 1000;
 
    HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_SET);
    GREEN_WRITE(GPIO_PIN_RESET);
    YELLOW_WRITE(GPIO_PIN_RESET);
 
     updateTrafficBuffer(counter);
     setTimer(TIMER_TRAFFIC, 1000);
     setTimer(TIMER_7SEG, TIME_7SEG);
     setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
 }
 
 void exercise8_run(void)
 {
     //--- Chỉ set flag cho main loop processing ---//
     if (isFlag(TIMER_MAIN_LOOP)) {
         main_loop_flag = 1;
         setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
     }
 }

 //================ MAIN LOOP PROCESSING =================//
 void exercise8_main_loop(void) {
     if (main_loop_flag == 0) return;  // Chỉ xử lý khi có flag
     main_loop_flag = 0;               // Reset flag
     
     // Quét 7SEG
     if (isFlag(TIMER_7SEG))
     {
         update7SEG(index_led);
         index_led = (index_led + 1) % 4;
         setTimer(TIMER_7SEG, TIME_7SEG);
     }

     // Cập nhật thời gian đếm ngược
     if (isFlag(TIMER_TRAFFIC))
     {
         counter--;
         if (counter <= 0)
         {
             switch (traffic_state)
             {
            case RED:
                 traffic_state = GREEN;
                 counter = TIME_GREEN / 1000;
                 HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_RESET);
                GREEN_WRITE(GPIO_PIN_SET);
                YELLOW_WRITE(GPIO_PIN_RESET);
                 break;

             case GREEN:
                 traffic_state = YELLOW;
                 counter = TIME_YELLOW / 1000;
                 HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_RESET);
                GREEN_WRITE(GPIO_PIN_RESET);
                YELLOW_WRITE(GPIO_PIN_SET);
                 break;

             case YELLOW:
                 traffic_state = RED;
                 counter = TIME_RED / 1000;
                 HAL_GPIO_WritePin(LED_RED_GPIO_Port, LED_RED_Pin, GPIO_PIN_SET);
                GREEN_WRITE(GPIO_PIN_RESET);
                YELLOW_WRITE(GPIO_PIN_RESET);
                 break;
             }
         }

         updateTrafficBuffer(counter);
         setTimer(TIMER_TRAFFIC, 1000);
     }
 }

static void updateTrafficBuffer(int count)
 {
     led_buffer[0] = count / 10;
     led_buffer[1] = count % 10;
     led_buffer[2] = 0;
     led_buffer[3] = 0;
 }
 