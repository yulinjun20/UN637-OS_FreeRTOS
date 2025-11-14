#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD
#include "mhscpu_exti.h"
#include "PowerKey.h"
#include "hardware.h"

#include "lcd.h"
#include "user.h"
#include "display_chargelogo.h"

#include "lv_font.h"
#include "lvgl.h"

volatile int keydown_nums = 0;
volatile int g_PowerKey_Isr_Flag = 0;
volatile int g_PowerKeyPressedCount = 0;

#if (WDT_ENABLE == 1)
extern volatile unsigned char g_AppRun_Flag;
#endif

#if (POWER_KEY_ENABLE == 1)

void ShutDown(void);

void PowerKey_isr()
{
    if(Get_PWR_STATE_Status()==0)
    {
        keydown_nums++;
//        printf("--keydown_nums=%d\r\n", keydown_nums);
        if(keydown_nums>=PWR_KEY_OFF_MAX_COUNT) // 200
        {
            //		Lib_LcdDraw_Power_Off();
            Lib_Beef(6 ,200);
            delay_ms(200);
            //					s_LcdCls();
            keydown_nums = 0;
            g_PowerKey_Isr_Flag = 0;

     //       printf("pwr off\r\n");
            ShutDown();			

            while(1)
            {
                if(g_PowerKeyPressedCount > 0)
                {
                    g_PowerKeyPressedCount = 0;
                }
            }
        }
        s_SetPwrKbTimerEvent(PowerKey_isr,10);
    }
    else 
    {
        Clear_PWR_STATE_IRQ_Status(); //clear_irq_flag(PWR_STATE);
        PWR_STATE_IRQ_Enable();//gpio_enable_irq(PWR_STATE);
        g_PowerKey_Isr_Flag = 0;
        keydown_nums = 0;
    }
}

void PowerIrq()
{
    PWR_STATE_IRQ_Disable();
    Clear_PWR_STATE_IRQ_Status();
    s_SetPwrKbTimerEvent(PowerKey_isr,100);
}

void PWR_STATE_EXTI_IRQHandler(void)
{
    unsigned int status;
    status = EXTI_GetITLineStatus(PWR_STATE_EXTI_LINE);
    EXTI_ClearITPendingBit(PWR_STATE_EXTI_LINE);
    NVIC_ClearPendingIRQ(PWR_STATE_EXTI_IRQ);
    if(status & PWR_STATE_GPIO_PIN)
    {
   // printf("1111\r\n");
        if(g_PowerKey_Isr_Flag == 0)
        {
  //  printf("2222\r\n");
          //  PowerIrq();
//          disable_kb();
          g_PowerKey_Isr_Flag = 1;
         
          s_SetPwrKbTimerEvent(PowerKey_isr,100);
        }
    }

}

void PowerDownInit(void)
{
    PWR_STATE_ConfigInput();
    PWR_STATE_NVIC_Init();
    PWR_STATE_IRQ_Enable();

    keydown_nums = 0;
}

void ShutDown(void)
{
	//printf("ShutDown\r\n");

	SYS_PWR_ConfigOutput();//set_gpio_mode(SYS_PWR,0,1);
	SYS_PWR_Disable();//write_gpio_pin(SYS_PWR,0);
}

extern uint8_t DispLogoFlag;

void PowerOffChargeDisp(unsigned char mode)
{
#if 1
  static int i = 0, j = 0;
  int battary = 0;
  if(mode)
  {
     i = 0;
     j = 0;
  }

  battary = StatusBar_get_AdcSampling_Value();
 // DLL_LcdPrintxy(125, 160, 0x01, 0, DEFAULT_COLOR, BACKGROUND_COLOR, "BAT:%d              ", battary);
 // LcdPrintLogXY(110, 190, GREEN, &lv_font_montserrat_14, "BAT:%d              ", battary);
  MyLcdPrintfxy(110, 190, BLACK, 16,  "BAT:%d    ", battary);
  if (i % 50 == 0)
  {
    j++;
	
    if (j > 5)
    {
        //    printf("b:%d ", battary);

      if (battary <= 20)
      {
        j = 0;
      }
      else if (battary <= 40)
      {
        j = 1;
      }
      else if (battary <= 60)
      {
        j = 2;
      }
      else if (battary <= 80)
      {
        j = 3;
      }
      else if (battary <= 98)
      {
        j = 4;
      }
      else
      {
		CHARGE_EN_Disable();
		DLL_DelayMs(100);
		CHARGE_EN_Enable();
        j = 5;
        i++;
        return;
      }

      s_LcdDrawFullBoxColor((BYTE )(j) * 28 + 83, 53+25, (BYTE )112 + 106, 138+25, 0xffff);
    }
    else
    {
      s_LcdDrawFullBoxColor((BYTE )(j - 1) * 28 + 83, 53+25, (BYTE )(j - 1) * 28 + 83 + 23, 138+25, 0x7ECA);
    }

  }

  i++;
#endif
}

uint32_t EnterSleep_times = 0;
uint8_t DispLogoFlag;

void CheckPowerStatus()
{
    uint8_t pwr_key_flag = 0;
	DispLogoFlag = 1;
#if (WDT_ENABLE == 1)
    WDT_Configuration();
    g_AppRun_Flag = 1;
#endif   

	if (Get_Battery_Chrg_Pin_Status() == 0)
	{
		printf("Disp Charge Logo\r\n");
		Lcd_DispLogo(70, 30, gImage_logo1);
		Pwm_BGOn(4);
	}
	else
	{
		Pwm_BGOff();
	}
  
	while(1)
	{
		if(Get_PWR_STATE_Status() == 0)
		{
			keydown_nums++;
            printf("keydown_nums=%d\r\n", keydown_nums);	
			if(keydown_nums==5)
			{
				SYS_PWR_ConfigOutput(); 
				SYS_PWR_Enable();
				break;
			}
			if(keydown_nums==70)
			{
				Lib_Beep();
				delay_ms(200);
				
				ShutDown();	
				while(1);
			}
			delay_ms(10);
		}
		else
		{
			
			keydown_nums=0;
			if(Get_PWR_STATE_Status()!=0)
			{
				ShutDown();
			}
			else
			{
			    Multi_function_download(1);
				continue;
			}

			delay_ms(200);
			Lcd_DispLogo(70, 30, gImage_logo1);
			Pwm_BGOn(4);
			while(1)
			{
				PowerOffChargeDisp(0);
				delay_ms(20);//============
				WDT_ReloadCounter();
	            Multi_function_download(1);

				if(DispLogoFlag != 0)
				{
					s_LcdCls(WHITE);
					DispLogoFlag = 0;

					Lcd_DispLogo(70, 30, gImage_logo1);   
					PowerOffChargeDisp(1);
				}

				if (Get_PWR_STATE_Status() == 0 && pwr_key_flag == 0)
				{
					delay_ms(20);

					if (Get_PWR_STATE_Status() == 0)
					{
						EnterSleep_times = 0;
						break;
					}
				}

				if(Get_PWR_STATE_Status() == 1 && pwr_key_flag == 1)
				{
					pwr_key_flag = 0;
				}

				
				if(Get_PWR_STATE_Status()==0)
				{
					delay_ms(20);
					if(Get_PWR_STATE_Status()==0)
					{
						break;
					}
				}
			}
		}
	}
	EnterSleep_times = 0;
}

void PowerInit(void)
{
    PWR_STATE_IRQ_Disable();
    PWR_STATE_ConfigInput();

    keydown_nums = 0;

    CheckPowerStatus();
}

#endif

#endif

