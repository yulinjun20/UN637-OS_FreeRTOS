#include <stdio.h>
#include <string.h>

#include "mhscpu.h"

#include "MyCustomConfig.h"

#include "mhscpu_timer.h"
#include "mhscpu_trng.h"

#include "mhscpu_rtc.h"
#include "mhscpu_wdt.h"

#include "lvgl.h"                  
#include "lv_port_disp.h"         // lvgl display
#include "lv_port_indev.h"        // lvgl touch

#include "user.h"

#include "string.h"
#include "lcd.h"

#include "lv_timer_test.h"


// 1. 定时器回调函数
void my_timer_cb(lv_timer_t * timer) {
    // 在这里执行您的任务逻辑，例如更新UI、读取传感器等
   // LV_LOG_USER("Timer task executed!");
	    printf("Timer task executed!");

    // 如果需要，可以在这里获取创建时传递的用户数据
    // void * user_data = timer->user_data;
}

// 2. 创建定时器
void setup_timer() {
    // 创建一个每 1000 毫秒（1秒）运行一次的定时器
    // 最后一个参数是用户数据，如果不需要可以设为 NULL
    lv_timer_t * timer = lv_timer_create(my_timer_cb, 1000, NULL);

    // 可以在这里设置其他属性，例如：
   //  lv_timer_set_repeat_count(timer, 10); // 只运行10次
   //  lv_timer_set_paused(timer, true);    // 暂停定时器
}


void print_lv_timer_test_menu(void)
{
	printf("\r\n");
	printf("=====================================\r\n");
	printf("   1-Set timer 		  2-Disable timer	   \r\n");
	printf("   3-Enable timer	  4-Only run 10 times	 \r\n");
	printf("   5-Reset timer 	  6-Get idle	 \r\n");
	printf("   7-Del timer		  8-Timer pause\r\n");
	printf("   9-Timer resume		  \r\n");
	printf("=====================================\r\n");
}

void lv_timer_test_demo(void)
{
	uint8_t ch;
	lv_timer_t * timer;

	while(1)
	{
	  print_lv_timer_test_menu();
		ch=s_getkey(MY_DEBUG_COM);
		printf("ch = %02x\r\n", ch);
		switch(ch)
		{
			case '1':
			{
				timer = lv_timer_create(my_timer_cb, 1000, NULL);
			}
			break;
			case '2':
			{
				lv_timer_enable(0);
			}
			break;
			case '3':
			{
				lv_timer_enable(1);
			}
			break;
			case '4':
			{
                lv_timer_set_repeat_count(timer, 10);
			}
			break;
			case '5':
			{
                lv_timer_reset(timer);
			}
			break;
			case '6':
			{
                ch = lv_timer_get_idle();
				printf("%d%%\r\n", ch);
				
				//My_UartPrintf(MY_DEBUG_COM, "%d%%\r\n", ch);
			}
			break;
			case '7':
			{
                lv_timer_del(timer);
			}
			break;
			case '8':
			{
                lv_timer_pause(timer);
			}
			break;
			case '9':
			{
                lv_timer_resume(timer);
			}
			break;
			default:break;
		}
	}
}

