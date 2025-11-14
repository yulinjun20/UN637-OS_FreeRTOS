#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD
#include "mhscpu_wdt.h"

#include "wdt.h"

#if (WDT_ENABLE == 1)
extern volatile int keydown_nums;
extern volatile int g_PowerKey_Isr_Flag;
extern volatile int g_PowerKeyPressedCount;

extern volatile unsigned char g_AppRun_Flag;

void WDT_Configuration(void)
{
	WDT_SetReload(SYSCTRL->PCLK_1MS_VAL * 3000);
	WDT_ModeConfig(WDT_Mode_Interrupt);
	WDT_Enable();
}


void NMI_Handler(void)
{
 //   static uint32_t app_running_status_back = 0;
  //  static uint8_t app_retry = 0;
 
#if (POWER_KEY_ENABLE == 1)
    if (FALSE != WDT_GetITStatus())
    {
        /*	喂狗操作和清中断均可以清除看门狗中断
        1、喂狗操作：同时完成清中断和重置看门狗计数器
        2、清中断操作：只清除看门狗中断，计数器由系统自动重载
        */
        /*	注释掉喂狗操作可测试看门狗系统复位功能 */

        /* 喂狗 */
        //		WDT_ReloadCounter();    //清中断相当于喂狗，故该语句可省略	
   //     printf("NMI Handler, keydown_nums=%d\r\n", keydown_nums);
        if(g_AppRun_Flag)
        {
            WDT_ClearITPendingBit();	
            
        
                if(keydown_nums == 0)
                {
                    if( Get_PWR_STATE_Status() == 0 )
                    {
                            g_PowerKeyPressedCount++;
                       //     printf("g_PowerKeyPressedCount=%d\r\n", g_PowerKeyPressedCount);
                            if(g_PowerKeyPressedCount >= 2)
                            {
                                   // Lib_LcdDraw_Power_Off();
                                    // Lib_Beep();
                                   // Lib_Beef(6, 200);

                                 
                                    
                                    delay_ms(200);
                              //      printf("shut down3\r\n");
//                                    s_LcdCls();
                                    ShutDown();

                                    
                                //-------------------------------------
                                    
                                //--------------------------------------
                                  
                                   while(1);
                            }
                    }
                    else
                    {
                          g_PowerKeyPressedCount = 0;
                    }
                }
                else
                {
                        g_PowerKeyPressedCount = 0;
                        if(Get_PWR_STATE_Status())
                        {
                              keydown_nums = 0;
                        }
                }
        }
        else
        {
           //              	printf("shut down4\r\n");
           ShutDown();
        }
        //	printf("WDT Interrupt But Not Reset\n");
    }
    else
    {
        //               	printf("shut down5\r\n");
       ShutDown();
    }
#else
    if (FALSE != WDT_GetITStatus())
    {
        if(g_AppRun_Flag)
        {
            WDT_ClearITPendingBit();    
        }
    }
#endif
}

#endif



#endif

