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

#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "Semphr.h"

	
#if (WDT_ENABLE == 1)
volatile unsigned char g_AppRun_Flag = 0;
#endif

volatile unsigned char g_freertosRun_Flag = 0;

SemaphoreHandle_t BinarySemaphore;


#if MUTEX
  SemaphoreHandle_t  WifiMutex;
  SemaphoreHandle_t  LCDMutex;
  SemaphoreHandle_t  GPRSMutex;
  SemaphoreHandle_t  PrinterMutex;
  SemaphoreHandle_t  FontMutex;
  SemaphoreHandle_t  g_flashMutex;
#endif

void lvgl_tick(void)
{
	lv_tick_inc(1);
}

void DLL_DelayMs(uint ms)
{
  if (g_freertosRun_Flag)
  {
    vTaskDelay(ms);
  }
  else
  {
    delay_ms(ms);
  }
}


void Multi_function_download(unsigned char mode)
{

}

int s_SystemInit(void)
{
    CHARGE_EN_ConfigOutput();
	CHARGE_EN_Enable();
	
	//DES_Init();
	Adc_Init();
//	Usb_Init();
#if (BPK_ENABLE == 1)
    BPK_Init();
#endif

    s_LCD_Init();

#if (POWER_KEY_ENABLE == 1)
    PowerInit();
  //  SYS_PWR_ConfigOutput(); 
	//SYS_PWR_Enable();
#else
    #if (WDT_ENABLE == 1)
        WDT_Configuration();
    #endif
#endif

#if (POWER_KEY_ENABLE == 1)
    PowerDownInit();
#endif

#if (ICC_ENABLE == 1)
    s_IccInit();
#endif

#if (MSR_ENABLE == 1)
    s_McrInit();
#endif

#if (KEYBOARD_ENABLE == 1)
   s_KbInit();
#endif

#if (RF_MODULE_ENABLE == 1)
   s_PiccInit();
#endif

	s_LCD_Init();
	Pwm_BGOn(4);

	g_AppRun_Flag = 1;     
	WDT_SetReload(SYSCTRL->PCLK_1MS_VAL * 1500);
	WDT_ReloadCounter();
	LCD_Clear(WHITE);

	TouchScreen_Init();
	ConfigLVGLTickTimer(lvgl_tick, 1);
	LVGLTickTimerEnable();
//=====================================

    return 0;
}



int main(void)
{
    int ret;
    unsigned char key_num,pbkey[256];
    char hw_message[8];
    int iRet;
    BYTE databuf[20];
    SYSCTRL_ClocksTypeDef clocks;

    __enable_fault_irq();
    __enable_irq();

	SysClk_Init(My_SysFrequency);
 
	
	SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_UART0 | SYSCTRL_APBPeriph_UART1 | SYSCTRL_APBPeriph_UART2 | SYSCTRL_APBPeriph_UART3, ENABLE);
	SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_UART0 | SYSCTRL_APBPeriph_UART1 | SYSCTRL_APBPeriph_UART2 | SYSCTRL_APBPeriph_UART3, ENABLE);

	SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_TIMM0 | SYSCTRL_APBPeriph_I2C0  | SYSCTRL_APBPeriph_SCI0 | SYSCTRL_APBPeriph_ADC | SYSCTRL_APBPeriph_ADC | SYSCTRL_APBPeriph_TRNG | SYSCTRL_APBPeriph_GPIO, ENABLE);
	SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_TIMM0 | SYSCTRL_APBPeriph_I2C0  | SYSCTRL_APBPeriph_SCI0 | SYSCTRL_APBPeriph_ADC | SYSCTRL_APBPeriph_ADC | SYSCTRL_APBPeriph_TRNG, ENABLE);

	SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_SPI0 | SYSCTRL_APBPeriph_SPI2 | SYSCTRL_APBPeriph_SPI3, ENABLE);
	SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_SPI0 | SYSCTRL_APBPeriph_SPI2 | SYSCTRL_APBPeriph_SPI3, ENABLE);

	SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_KBD, ENABLE);
	SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_KBD, ENABLE);


	SYSCTRL_AHBPeriphClockCmd(SYSCTRL_AHBPeriph_DMA, ENABLE);
	SYSCTRL_AHBPeriphResetCmd(SYSCTRL_AHBPeriph_DMA, ENABLE);

	SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_BPU, ENABLE);
	SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_BPU, ENABLE);
	SYSCTRL_AHBPeriphClockCmd(SYSCTRL_AHBPeriph_CRYPT, ENABLE);
	SYSCTRL_AHBPeriphResetCmd(SYSCTRL_AHBPeriph_CRYPT, ENABLE);


	SYSCTRL_AHBPeriphClockCmd(SYSCTRL_AHBPeriph_OTP, ENABLE);
	SYSCTRL_AHBPeriphResetCmd(SYSCTRL_AHBPeriph_OTP, ENABLE);
	SYSCTRL_AHBPeriphClockCmd(SYSCTRL_AHBPeriph_USB, ENABLE);
	SYSCTRL_AHBPeriphResetCmd(SYSCTRL_AHBPeriph_USB, ENABLE);
    
    RTC_CLKSourceSelect(SELECT_EXT32K);
    NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);

	My_UartInit(MY_DEBUG_COM, 115200);
	//	PortOpen(0,115200);//
      //     PortOpen(1,115200);
       //    PortOpen(2,115200);
     //      PortOpen(3,115200);
      /* get clock frequence */
	SYSCTRL_GetClocksFreq(&clocks);
	My_UartPrintf(MY_DEBUG_COM, " sysclock=%d,%d,%d\r\n",clocks.HCLK_Frequency, clocks.PCLK_Frequency, clocks.PLL_Frequency);   
	My_UartPrintf(MY_DEBUG_COM, "sys init\r\n");
 
    s_SystemInit();
    
#if (WDT_ENABLE == 1)
    g_AppRun_Flag = 1;     
    WDT_SetReload(SYSCTRL->PCLK_1MS_VAL * 1500);
    WDT_ReloadCounter();
#endif

#if (SENSOR_ENABLE == 1)
    flash_read(databuf, SENSOR_TRIGGER_ADDR, 16);
    if(memcmp(databuf, SENSOR_TRIGGER_ON, sizeof(SENSOR_TRIGGER_ON)) == 0)//¿ªÆôÌõ¼þ 
    {
        if(CheckTriggerStatus() == 0)
        {
            SENSOR_Configuration();
            SENSOR_NVIC_Enable();                               
        }
    }
#endif
		
#if (BEEP_ENABLE == 1)
  //  Lib_Beep();
#endif
    delay_ms(100);

//s_psamInit();


//while(1) TestPsam();


//	TestAll();
//	TestFileSystem_Menu();
//    TestMyFileSystemFunc();

//	TestFilesystem();

	PrintSystemInfo();
	osKernelInitialize();
	UserMsgInit();

	BinarySemaphore = xSemaphoreCreateBinary();
#if MUTEX
  WifiMutex = xSemaphoreCreateMutex();
  LCDMutex = xSemaphoreCreateMutex();
  GPRSMutex = xSemaphoreCreateMutex();
  PrinterMutex = xSemaphoreCreateMutex();
  FontMutex = xSemaphoreCreateMutex();
  g_flashMutex = xSemaphoreCreateMutex();
#endif

	CreateMainTask();
	CreateDisplayTask();
	osKernelStart();


	while(1)
	{
	/*	delay_ms(1);
		static uint8_t msLVGL = 0;
		if(msLVGL++ >= 10)
		{
			lv_timer_handler();
			msLVGL = 0;
		}*/
	}
	
  //  command_handler();
    while(1);
} 







#ifdef  USE_FULL_ASSERT

/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t* file, uint32_t line)
{ 
	/* User can add his own implementation to report the file name and line number,
	 ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */

	/* Infinite loop */
	while (1)
	{
	}
}
#endif
