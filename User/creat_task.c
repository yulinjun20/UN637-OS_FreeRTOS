#include <stdio.h>
#include <string.h>

#include "mhscpu.h"

#include "MyCustomConfig.h"

#include "mhscpu_timer.h"
#include "mhscpu_trng.h"

#include "mhscpu_rtc.h"
#include "mhscpu_wdt.h"

#include "FreeRTOS.h"
#include "task.h"
#include "Semphr.h"
#include "timers.h"

#include "event_groups.h"

#include "cmsis_os.h"

#include "user_msg.h"

#include "gui_guider.h"           // Gui Guider 生成的界面和控件的声明
#include "events_init.h"          // Gui Guider 生成的初始化事件、回调函数
lv_ui  guider_ui;                     // 声明 界面对象


#define WHITE	0xFFFF

osThreadId_t g_MainTaskHandle;
osThreadId_t g_DisplayTaskHandle;

osTimerId_t g_measurementTimer;


void MainTask(void *argument);
void DisplayTask(void *argument);

static void MeasurementTimerFunc(void *argument);



void CreateMainTask(void)
{
    const osThreadAttr_t testtTask_attributes = {
        .name = "MainTask",
        .stack_size = 1024 * 10,
        .priority = (osPriority_t) osPriorityNormal,
    };
    printf("CreateMainTask...\r\n");
    g_MainTaskHandle = osThreadNew(MainTask, NULL, &testtTask_attributes);
}

void MainTask(void *argument)
{
	int ret;
	unsigned char ch;
	g_measurementTimer = osTimerNew(MeasurementTimerFunc, osTimerPeriodic, NULL, NULL);
	osTimerStart(g_measurementTimer, 2000);

	printf("MainTask...\r\n");

	//lv_timer_test_demo();
	//lv_obj_test_demo();
	//lv_obj_flex_layout_test_demo();
	LCD_Clear(WHITE);
	//	lv_obj_t * scr = lv_scr_act(); 


	
	setup_ui(&guider_ui);           // 初始化 UI
	events_init(&guider_ui);       // 初始化 事件

  //  LCD_Clear(WHITE);

	
//	lv_example_display_rgb565_image();
//	lv_example_anim_demo();
	while(1)
	{
	  //  osDelay(1000);
	//	printf("main task\r\n");
	}
}

void CreateDisplayTask(void)
{
    const osThreadAttr_t testtTask_attributes = {
        .name = "DisplayTask",
        .stack_size = 1024 * 5,
        .priority = (osPriority_t) osPriorityHigh,
    };
    printf("CreateDisplayTask...\r\n");
    g_DisplayTaskHandle = osThreadNew(DisplayTask, NULL, &testtTask_attributes);
}

void DisplayTask(void *argument)
{
	  int ret;
	unsigned char ch;
    printf("DisplayTask...\r\n");
	while(1)
	{
	    lv_timer_handler();
		osDelay(5);
	}
}


static void MeasurementTimerFunc(void *argument)
{
    //PubValueMsg(TEST_MSG_MEASUREMENT, 0);
}




