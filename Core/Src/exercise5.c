

 #include "exercise5.h"
 #include "exercise3.h"   // dùng update7SEG()
 #include "exercise2.h"   // dùng exercise2_init()
 
 //=================== TIMER DEFINE ===================//
 #define TIMER_7SEG        5
 #define TIME_7SEG         250     // quét 4 led (4 x 250ms = 1s)
 #define TIMER_DOT         6
 #define TIME_DOT          1000    // 1s chớp chấm
 #define TIMER_LED_BLINKY  7
 #define TIME_LED_BLINKY   1000    // 1s chớp led đỏ
 
 //=================== EXTERN VAR ===================//
 extern const int MAX_LED;
 extern int index_led;
 extern int led_buffer[4];
 
 //=================== LOCAL VAR ===================//
 int hour = 15;
 int minute = 58;
 int second = 50;
 
 //=================== FUNCTION PROTOTYPE ===================//
 void updateClockBuffer(void);
 
 //=================== INIT ===================//
 void exercise5_init() {
	 exercise2_init(); // setup GPIO, timer software
 
	 updateClockBuffer();
 
	 setTimer(TIMER_7SEG, TIME_7SEG);
	 setTimer(TIMER_DOT, TIME_DOT);
	 setTimer(TIMER_LED_BLINKY, TIME_LED_BLINKY);
 }
 
 //=================== RUN ===================//
 void exercise5_run() {
 
	 //=== Quét 4 LED 7 đoạn ===//
	 if (isFlag(TIMER_7SEG)) {
		 update7SEG(index_led++);
		 index_led = index_led % MAX_LED; // đảm bảo index trong range 0-3
		 setTimer(TIMER_7SEG, TIME_7SEG);
	 }
 
	 //=== Cập nhật đồng hồ mỗi 1s ===//
	 if (isFlag(TIMER_DOT)) {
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
		 HAL_GPIO_TogglePin(DOT_GPIO_Port, DOT_Pin); // chấm chớp
		 setTimer(TIMER_DOT, TIME_DOT);
	 }
 
	 //=== LED đỏ chớp 1Hz ===//
	 if (isFlag(TIMER_LED_BLINKY)) {
		 HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
		 setTimer(TIMER_LED_BLINKY, TIME_LED_BLINKY);
	 }
 }
 
 //=================== CẬP NHẬT GIÁ TRỊ LED ===================//
 void updateClockBuffer(void) {
	 led_buffer[0] = hour / 10;     // hàng chục giờ
	 led_buffer[1] = hour % 10;     // hàng đơn vị giờ
	 led_buffer[2] = minute / 10;   // hàng chục phút
	 led_buffer[3] = minute % 10;   // hàng đơn vị phút
 }
 