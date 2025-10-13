
 #include "exercise3.h"
 #include "exercise1.h"  // dùng display7SEG() & enable_seg()
 
//=================== DEFINE ===================//
const int MAX_LED = 4;
#define TIMER_SCAN_SEG   3
#define TIME_SCAN_SEG    20      // 20ms quét 1 led
#define TIMER_DOT        4
#define TIME_DOT         1000    // 1s blink dot
#define TIMER_LED_RED    5
#define TIME_LED_RED     1000    // 1s blink led red

//=================== GLOBAL VAR ===================//
int index_led = 0;
int led_buffer[4] = {1, 2, 3, 4};  // hiển thị 1-2-3-4 theo yêu cầu
 
 //=================== INIT ===================//
 void exercise3_init() {
	 // Khởi tạo ban đầu: tắt hết các EN
	 HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_SET);
	 HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_SET);
	 HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_SET);
	 HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_SET);
 
	 // Cài timer
	 setTimer(TIMER_SCAN_SEG, TIME_SCAN_SEG);
	 setTimer(TIMER_DOT, TIME_DOT);
	 setTimer(TIMER_LED_RED, TIME_LED_RED);
 }
 
//=================== RUN ===================//
void exercise3_run() {
	 // Quét LED 7 đoạn - gọi update7SEG(index_led++) như yêu cầu
	 if (isFlag(TIMER_SCAN_SEG)) {
		 update7SEG(index_led++);
		 index_led = index_led % MAX_LED; // đảm bảo index trong range 0-3
		 setTimer(TIMER_SCAN_SEG, TIME_SCAN_SEG);
	 }
 
	 // Nhấp nháy DOT
	 if (isFlag(TIMER_DOT)) {
		 HAL_GPIO_TogglePin(DOT_GPIO_Port, DOT_Pin);
		 setTimer(TIMER_DOT, TIME_DOT);
	 }
 
	 // Nhấp nháy LED đỏ
	 if (isFlag(TIMER_LED_RED)) {
		 HAL_GPIO_TogglePin(LED_RED_GPIO_Port, LED_RED_Pin);
		 setTimer(TIMER_LED_RED, TIME_LED_RED);
	 }
 }
 
 //=================== DISPLAY FUNCTION ===================//
 void update7SEG(int index) {
	 switch (index) {
		 case 0:
			 display7SEG(led_buffer[0]);
			 enable_seg(0); // EN0 on
			 break;
		 case 1:
			 display7SEG(led_buffer[1]);
			 enable_seg(1); // EN1 on
			 break;
		 case 2:
			 display7SEG(led_buffer[2]);
			 enable_seg(2); // EN2 on
			 break;
		 case 3:
			 display7SEG(led_buffer[3]);
			 enable_seg(3); // EN3 on
			 break;
		 default:
			 break;
	 }
 }
 