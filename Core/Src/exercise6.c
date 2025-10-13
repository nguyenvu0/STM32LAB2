
 #include "exercise6.h"
 #include "exercise3.h"     // dùng update7SEG()
 #include "exercise2.h"     // dùng exercise2_init()
 
 //================ TIMER DEFINE ================//
 #define TIMER_7SEG        5
 #define TIME_7SEG         250
 
 #define TIMER_DOT         6
 #define TIME_DOT          1000
 
 #define TIMER_LED_BLINKY  7
 #define TIME_LED_BLINKY_NORMAL 1000
 #define TIME_LED_BLINKY_FAST   500
 
 #define TIMER_CLOCK       8
 #define TIME_CLOCK        1000  // 1s cập nhật đồng hồ
 #define TIMER_MAIN_LOOP   9
 #define TIME_MAIN_LOOP    10    // 10ms main loop
 
 //================ EXTERN VAR =================//
 extern const int MAX_LED;
 extern int index_led;
 extern int led_buffer[4];
 
 //================ LOCAL VAR =================//
static int hour = 15;
static int minute = 58;
static int second = 50;

static int mode = 0;   // 0: NORMAL, 1: SET_HOUR, 2: SET_MINUTE
static int main_loop_flag = 0;  // flag for main loop processing
 
 //================ PROTOTYPE =================//
static void updateClockBuffer(void);
static void changeMode(void);
static void increaseTime(void);
static void resetTime(void);
 void exercise6_main_loop(void);
 
 //================ INIT =================//
 void exercise6_init() {
     exercise2_init();   // khởi tạo IO, timer, button
 
     updateClockBuffer();
 
     setTimer(TIMER_7SEG, TIME_7SEG);
     setTimer(TIMER_DOT, TIME_DOT);
     setTimer(TIMER_LED_BLINKY, TIME_LED_BLINKY_NORMAL);
     setTimer(TIMER_CLOCK, TIME_CLOCK);
     setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
 }
 
 //================ RUN =================//
 void exercise6_run() {
     //--- Chỉ set flag cho main loop processing ---//
     if (isFlag(TIMER_MAIN_LOOP)) {
         main_loop_flag = 1;
         setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
     }
 }
 
 //================ MAIN LOOP PROCESSING =================//
 void exercise6_main_loop(void) {
     if (main_loop_flag == 0) return;  // Chỉ xử lý khi có flag
     main_loop_flag = 0;               // Reset flag
     
     //--- Quét LED 7 đoạn ---//
     if (isFlag(TIMER_7SEG)) {
         update7SEG(index_led);
         index_led++;
         if (index_led >= MAX_LED) index_led = 0;
         setTimer(TIMER_7SEG, TIME_7SEG);
     }
 
     //--- Nút nhấn ---//
     if (getButton(0) == 1) changeMode();
     if (getButton(1) == 1) increaseTime();
     if (getButton(2) == 1) resetTime();
 
     //--- Cập nhật đồng hồ mỗi giây (chỉ khi NORMAL mode) ---//
     if (isFlag(TIMER_CLOCK)) {
         if (mode == 0) {
             second++;
             if (second >= 60) {
                 second = 0;
                 minute++;
             }
             if (minute >= 60) {
                 minute = 0;
                 hour++;
             }
             if (hour >= 24) {
                 hour = 0;
             }
             updateClockBuffer();
         }
         setTimer(TIMER_CLOCK, TIME_CLOCK);
     }
 
     //--- Chớp DOT ---//
     if (isFlag(TIMER_DOT)) {
         HAL_GPIO_TogglePin(DOT_GPIO_Port, DOT_Pin);
         setTimer(TIMER_DOT, TIME_DOT);
     }
 
     //--- LED đỏ chớp ---//
     if (isFlag(TIMER_LED_BLINKY)) {
         HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
         // Chớp nhanh khi ở chế độ chỉnh
         if (mode == 0)
             setTimer(TIMER_LED_BLINKY, TIME_LED_BLINKY_NORMAL);
         else
             setTimer(TIMER_LED_BLINKY, TIME_LED_BLINKY_FAST);
     }
 }

 //================ CẬP NHẬT GIÁ TRỊ LED =================//
 void updateClockBuffer(void) {
     led_buffer[0] = hour / 10;
     led_buffer[1] = hour % 10;
     led_buffer[2] = minute / 10;
     led_buffer[3] = minute % 10;
 }
 
 //================ CHUYỂN CHẾ ĐỘ =================//
 void changeMode(void) {
     mode++;
     if (mode > 2) mode = 0;
 }
 
 //================ TĂNG GIỜ/PHÚT =================//
 void increaseTime(void) {
     if (mode == 1) { // chỉnh giờ
         hour++;
         if (hour >= 24) hour = 0;
     } else if (mode == 2) { // chỉnh phút
         minute++;
         if (minute >= 60) minute = 0;
     }
     updateClockBuffer();
 }
 
 //================ RESET VỀ 00:00 =================//
 void resetTime(void) {
     hour = 0;
     minute = 0;
     second = 0;
     updateClockBuffer();
 }
 