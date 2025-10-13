
 #include "exercise7.h"
 #include "exercise3.h"   // update7SEG()
 #include "exercise2.h"   // exercise2_init()
 #include "button.h"      // getButton()
 
 //================ TIMER DEFINE =================//
 #define TIMER_7SEG        5
 #define TIME_7SEG         200    // quét led
 #define TIMER_DOT         6
 #define TIME_DOT          1000   // dot chớp mỗi giây
 #define TIMER_LED_BLINKY  7
 #define TIME_LED_NORMAL   1000
 #define TIME_LED_FAST     500
 #define TIMER_CLOCK       8
 #define TIME_CLOCK        1000   // 1s cập nhật thời gian
 #define TIMER_DISPLAY_SWAP 9
 #define TIME_DISPLAY_SWAP 500    // 0.5s đổi hiển thị HH:MM <-> MM:SS
 #define TIMER_MAIN_LOOP   10
 #define TIME_MAIN_LOOP    10     // 10ms main loop
 
 //================ EXTERN VAR =================//
 extern const int MAX_LED;
 extern int index_led;
 extern int led_buffer[4];
 
 //================ LOCAL VAR =================//
static int hour = 23;
static int minute = 59;
static int second = 50;

static int mode = 0;  // 0: normal, 1: set hour, 2: set min, 3: set sec
static int display_state = 0; // 0: hiển thị HH:MM, 1: hiển thị MM:SS
static int main_loop_flag = 0;  // flag for main loop processing
 
 //================ PROTOTYPE =================//
static void updateClockBuffer(void);
static void changeMode(void);
static void increaseTime(void);
static void resetTime(void);
void exercise7_main_loop(void);
 
 //================ INIT =================//
 void exercise7_init() {
     exercise2_init();
 
     updateClockBuffer();
 
     setTimer(TIMER_7SEG, TIME_7SEG);
     setTimer(TIMER_DOT, TIME_DOT);
     setTimer(TIMER_LED_BLINKY, TIME_LED_NORMAL);
     setTimer(TIMER_CLOCK, TIME_CLOCK);
     setTimer(TIMER_DISPLAY_SWAP, TIME_DISPLAY_SWAP);
     setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
 }
 
 //================ RUN =================//
 void exercise7_run() {
     //--- Chỉ set flag cho main loop processing ---//
     if (isFlag(TIMER_MAIN_LOOP)) {
         main_loop_flag = 1;
         setTimer(TIMER_MAIN_LOOP, TIME_MAIN_LOOP);
     }
 }

 //================ MAIN LOOP PROCESSING =================//
 void exercise7_main_loop(void) {
     if (main_loop_flag == 0) return;  // Chỉ xử lý khi có flag
     main_loop_flag = 0;               // Reset flag
     
     //----- QUÉT LED -----//
     if (isFlag(TIMER_7SEG)) {
         update7SEG(index_led++);
         if (index_led >= MAX_LED) index_led = 0;
         setTimer(TIMER_7SEG, TIME_7SEG);
     }

     //----- BUTTON HANDLER -----//
     if (getButton(0) == 1) changeMode();
     if (getButton(1) == 1) increaseTime();
     if (getButton(2) == 1) resetTime();

     //----- CẬP NHẬT ĐỒNG HỒ -----//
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

     //----- ĐỔI HIỂN THỊ GIỮA HH:MM ↔ MM:SS -----//
     if (isFlag(TIMER_DISPLAY_SWAP)) {
         display_state = 1 - display_state; // toggle
         updateClockBuffer();
         setTimer(TIMER_DISPLAY_SWAP, TIME_DISPLAY_SWAP);
     }

     //----- DOT CHỚP -----//
     if (isFlag(TIMER_DOT)) {
         HAL_GPIO_TogglePin(DOT_GPIO_Port, DOT_Pin);
         setTimer(TIMER_DOT, TIME_DOT);
     }

     //----- LED ĐỎ CHỚP -----//
     if (isFlag(TIMER_LED_BLINKY)) {
         HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
         if (mode == 0)
             setTimer(TIMER_LED_BLINKY, TIME_LED_NORMAL);
         else
             setTimer(TIMER_LED_BLINKY, TIME_LED_FAST);
     }
 }

 //================ CẬP NHẬT LED BUFFER =================//
 void updateClockBuffer() {
     if (display_state == 0) { // hiển thị HH:MM
         led_buffer[0] = hour / 10;
         led_buffer[1] = hour % 10;
         led_buffer[2] = minute / 10;
         led_buffer[3] = minute % 10;
     } else { // hiển thị MM:SS
         led_buffer[0] = minute / 10;
         led_buffer[1] = minute % 10;
         led_buffer[2] = second / 10;
         led_buffer[3] = second % 10;
     }
 }
 
 //================ NÚT CHUYỂN MODE =================//
 void changeMode() {
     mode++;
     if (mode > 3) mode = 0;
 }
 
 //================ NÚT TĂNG GIÁ TRỊ =================//
 void increaseTime() {
     if (mode == 1) { // chỉnh giờ
         hour++;
         if (hour >= 24) hour = 0;
     }
     else if (mode == 2) { // chỉnh phút
         minute++;
         if (minute >= 60) minute = 0;
     }
     else if (mode == 3) { // chỉnh giây
         second++;
         if (second >= 60) second = 0;
     }
     updateClockBuffer();
 }
 
 //================ NÚT RESET =================//
 void resetTime() {
     hour = 0;
     minute = 0;
     second = 0;
     updateClockBuffer();
 }
 