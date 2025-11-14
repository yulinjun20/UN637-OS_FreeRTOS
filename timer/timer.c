#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD
#include "mhscpu_timer.h"

#include "timer.h"
#include "hardware.h"


typedef struct
{
    uint32_t PWM_HZ;
    uint32_t DutyCycleHighPluse;
    uint32_t DutyCycleLowPluse;
    SYSCTRL_ClocksTypeDef clocks;
    TIM_PWMInitTypeDef TIM_PWMSetStruct;
}timer_pwm_set;

timer_pwm_set timerPWMSet;

void TimerPWMSetStructInit(unsigned int hz)
{
	timerPWMSet.PWM_HZ = hz;
	timerPWMSet.DutyCycleHighPluse = 1;
	timerPWMSet.DutyCycleLowPluse = 1;

	SYSCTRL_GetClocksFreq(&timerPWMSet.clocks);
}

void TimerPWM_Configuration(unsigned char PWMx)
{
	uint32_t Period = 0;
	uint32_t DutyCyclePeriod = 0;
	
	Period = timerPWMSet.clocks.PCLK_Frequency / timerPWMSet.PWM_HZ;
	
	DutyCyclePeriod = Period / (timerPWMSet.DutyCycleLowPluse + timerPWMSet.DutyCycleHighPluse);
	
	timerPWMSet.TIM_PWMSetStruct.TIM_LowLevelPeriod = DutyCyclePeriod * timerPWMSet.DutyCycleLowPluse;
	timerPWMSet.TIM_PWMSetStruct.TIM_HighLevelPeriod = DutyCyclePeriod * timerPWMSet.DutyCycleHighPluse;

   
    switch(PWMx)
    {
        case 0:
        {
            timerPWMSet.TIM_PWMSetStruct.TIMx = TIM_0;
            TIM_PWMInit(TIMM0, &timerPWMSet.TIM_PWMSetStruct);
        }
        break;
        case 1:
        {
            timerPWMSet.TIM_PWMSetStruct.TIMx = TIM_1;
            TIM_PWMInit(TIMM0, &timerPWMSet.TIM_PWMSetStruct);
        }
        break;
        case 2:
        {
            timerPWMSet.TIM_PWMSetStruct.TIMx = TIM_2;
            TIM_PWMInit(TIMM0, &timerPWMSet.TIM_PWMSetStruct);
        }
        break;
        case 3:
        {
            timerPWMSet.TIM_PWMSetStruct.TIMx = TIM_3;
            TIM_PWMInit(TIMM0, &timerPWMSet.TIM_PWMSetStruct);
        }
        break;
        case 4:
        {
            timerPWMSet.TIM_PWMSetStruct.TIMx = TIM_4;
            TIM_PWMInit(TIMM0, &timerPWMSet.TIM_PWMSetStruct);
        }
        break;
        case 5:
        {
            timerPWMSet.TIM_PWMSetStruct.TIMx = TIM_5;
            TIM_PWMInit(TIMM0, &timerPWMSet.TIM_PWMSetStruct);
        }
        break;
	case 6:
        {
            timerPWMSet.TIM_PWMSetStruct.TIMx = TIM_6;
            TIM_PWMInit(TIMM0, &timerPWMSet.TIM_PWMSetStruct);
        }
        break;
	case 7:
        {
            timerPWMSet.TIM_PWMSetStruct.TIMx = TIM_7;
            TIM_PWMInit(TIMM0, &timerPWMSet.TIM_PWMSetStruct);
        }
        break;
        default:
            break;
    }
}

void PortA_PWMx_Init(unsigned char PWMx, unsigned int hz)
{
     TimerPWMSetStructInit(hz);
     TimerPWM_Configuration(PWMx);
     switch(PWMx)
     {
        case 0:
        {
            GPIO_PinRemapConfig(GPIOA, GPIO_Pin_0, GPIO_Remap_2);
        }
        break;
        case 1:
        {
            GPIO_PinRemapConfig(GPIOA, GPIO_Pin_1, GPIO_Remap_2);
        }
        break;
        case 2:
        {
            GPIO_PinRemapConfig(GPIOA, GPIO_Pin_2, GPIO_Remap_2);
        }
        break;
        case 3:
        {
            GPIO_PinRemapConfig(GPIOA, GPIO_Pin_3, GPIO_Remap_2);
        }
        break;
        case 4:
        {
            GPIO_PinRemapConfig(GPIOA, GPIO_Pin_4, GPIO_Remap_2);
        }
        break;
        case 5:
        {
            GPIO_PinRemapConfig(GPIOA, GPIO_Pin_5, GPIO_Remap_2);
        }
        break;
        default:
            break;
     }
}

void PortB_PWMx_Init(unsigned char PWMx, unsigned int hz)
{
     TimerPWMSetStructInit(hz);
     TimerPWM_Configuration(PWMx);
     switch(PWMx)
     {
        case 0:
        {
            GPIO_PinRemapConfig(GPIOB, GPIO_Pin_0, GPIO_Remap_2);
        }
        break;
        case 1:
        {
            GPIO_PinRemapConfig(GPIOB, GPIO_Pin_1, GPIO_Remap_2);
        }
        break;
        case 2:
        {
            GPIO_PinRemapConfig(GPIOB, GPIO_Pin_2, GPIO_Remap_2);
        }
        break;
        case 3:
        {
            GPIO_PinRemapConfig(GPIOB, GPIO_Pin_3, GPIO_Remap_2);
        }
        break;
        case 4:
        {
            GPIO_PinRemapConfig(GPIOB, GPIO_Pin_4, GPIO_Remap_2);
        }
        break;
        case 5:
        {
            GPIO_PinRemapConfig(GPIOB, GPIO_Pin_5, GPIO_Remap_2);
        }
        break;
        default:
            break;
     }
     
}

void PortF_PWMx_Init(unsigned char PWMx, unsigned int hz)
{
     TimerPWMSetStructInit(hz);
     TimerPWM_Configuration(PWMx);
     switch(PWMx)
     {
        case 0:
        {
            GPIO_PinRemapConfig(GPIOF, GPIO_Pin_13, GPIO_Remap_0);
        }
        break;
        case 1:
        {
            GPIO_PinRemapConfig(GPIOF, GPIO_Pin_14, GPIO_Remap_0);
        }
        break;
        case 2:
        {
            GPIO_PinRemapConfig(GPIOF, GPIO_Pin_15, GPIO_Remap_0);
        }
        break;
        default:
            break;
     } 
}

void PortG_PWMx_Init(unsigned char PWMx, unsigned int hz)
{
     TimerPWMSetStructInit(hz);
     TimerPWM_Configuration(PWMx);
     switch(PWMx)
     {
        case 3:
        {
            GPIO_PinRemapConfig(GPIOG, GPIO_Pin_0, GPIO_Remap_0);
        }
        break;
        case 4:
        {
            GPIO_PinRemapConfig(GPIOG, GPIO_Pin_1, GPIO_Remap_0);
        }
        break;
        case 5:
        {
            GPIO_PinRemapConfig(GPIOG, GPIO_Pin_2, GPIO_Remap_0);
        }
        break;
				case 6:
        {
            GPIO_PinRemapConfig(GPIOG, GPIO_Pin_3, GPIO_Remap_0);
        }
        break;
				case 7:
        {
            GPIO_PinRemapConfig(GPIOG, GPIO_Pin_4, GPIO_Remap_0);
        }
        break;
        default:
            break;
     } 
}

void PortA_PWM_On(unsigned char PWMx)
{
     switch(PWMx)
     {
        case 0:
        {
            TIM_Cmd(TIMM0, TIM_0, ENABLE);
        }
        break;
        case 1:
        {
            TIM_Cmd(TIMM0, TIM_1, ENABLE);
        }
        break;
        case 2:
        {
            TIM_Cmd(TIMM0, TIM_2, ENABLE);
        }
        break;
        case 3:
        {
            TIM_Cmd(TIMM0, TIM_3, ENABLE);
        }
        break;
        case 4:
        {
            TIM_Cmd(TIMM0, TIM_4, ENABLE);
        }
        break;
        case 5:
        {
            TIM_Cmd(TIMM0, TIM_5, ENABLE);
        }
        break;
        default:
            break;
     }
}

void PortA_PWM_Off(unsigned char PWMx)
{
     switch(PWMx)
     {
        case 0:
        {
            TIM_Cmd(TIMM0, TIM_0, DISABLE);
        }
        break;
        case 1:
        {
            TIM_Cmd(TIMM0, TIM_1, DISABLE);
        }
        break;
        case 2:
        {
            TIM_Cmd(TIMM0, TIM_2, DISABLE);
        }
        break;
        case 3:
        {
            TIM_Cmd(TIMM0, TIM_3, DISABLE);
        }
        break;
        case 4:
        {
            TIM_Cmd(TIMM0, TIM_4, DISABLE);
        }
        break;
        case 5:
        {
            TIM_Cmd(TIMM0, TIM_5, DISABLE);
        }
        break;
        default:
            break;
     }
}

void PortB_PWM_On(unsigned char PWMx)
{
     switch(PWMx)
     {
        case 0:
        {
            TIM_Cmd(TIMM0, TIM_0, ENABLE);
        }
        break;
        case 1:
        {
            TIM_Cmd(TIMM0, TIM_1, ENABLE);
        }
        break;
        case 2:
        {
            TIM_Cmd(TIMM0, TIM_2, ENABLE);
        }
        break;
        case 3:
        {
            TIM_Cmd(TIMM0, TIM_3, ENABLE);
        }
        break;
        case 4:
        {
            TIM_Cmd(TIMM0, TIM_4, ENABLE);
        }
        break;
        case 5:
        {
            TIM_Cmd(TIMM0, TIM_5, ENABLE);
        }
        break;
        default:
            break;
     }
}

void PortB_PWM_Off(unsigned char PWMx)
{
     switch(PWMx)
     {
        case 0:
        {
            TIM_Cmd(TIMM0, TIM_0, DISABLE);
        }
        break;
        case 1:
        {
            TIM_Cmd(TIMM0, TIM_1, DISABLE);
        }
        break;
        case 2:
        {
            TIM_Cmd(TIMM0, TIM_2, DISABLE);
        }
        break;
        case 3:
        {
            TIM_Cmd(TIMM0, TIM_3, DISABLE);
        }
        break;
        case 4:
        {
            TIM_Cmd(TIMM0, TIM_4, DISABLE);
        }
        break;
        case 5:
        {
            TIM_Cmd(TIMM0, TIM_5, DISABLE);
        }
        break;
        default:
            break;
     }
}

void PortF_PWM_On(unsigned char PWMx)
{
     switch(PWMx)
     {
        case 0:
        {
            TIM_Cmd(TIMM0, TIM_0, ENABLE);
        }
        break;
        case 1:
        {
            TIM_Cmd(TIMM0, TIM_1, ENABLE);
        }
        break;
        case 2:
        {
            TIM_Cmd(TIMM0, TIM_2, ENABLE);
        }
        break;       
        default:
            break;
     }
}

void PortF_PWM_Off(unsigned char PWMx)
{
     switch(PWMx)
     {
        case 0:
        {
            TIM_Cmd(TIMM0, TIM_0, DISABLE);
        }
        break;
        case 1:
        {
            TIM_Cmd(TIMM0, TIM_1, DISABLE);
        }
        break;
        case 2:
        {
            TIM_Cmd(TIMM0, TIM_2, DISABLE);
        }
        break;
        default:
            break;
     }
}

void PortG_PWM_On(unsigned char PWMx)
{
     switch(PWMx)
     {
        case 3:
        {
            TIM_Cmd(TIMM0, TIM_3, ENABLE);
        }
        break;
        case 4:
        {
            TIM_Cmd(TIMM0, TIM_4, ENABLE);
        }
        break;
        case 5:
        {
            TIM_Cmd(TIMM0, TIM_5, ENABLE);
        }
        break;
	case 6:
        {
            TIM_Cmd(TIMM0, TIM_6, ENABLE);
        }
        break;
	case 7:
        {
            TIM_Cmd(TIMM0, TIM_7, ENABLE);
        }
        break;
        default:
            break;
     }
}

void PortG_PWM_Off(unsigned char PWMx)
{
     switch(PWMx)
     {
        case 3:
        {
            TIM_Cmd(TIMM0, TIM_3, DISABLE);
        }
        break;
        case 4:
        {
            TIM_Cmd(TIMM0, TIM_4, DISABLE);
        }
        break;
        case 5:
        {
            TIM_Cmd(TIMM0, TIM_5, DISABLE);
        }
        break;
	case 6:
        {
            TIM_Cmd(TIMM0, TIM_6, DISABLE);
        }
        break;
	case 7:
        {
            TIM_Cmd(TIMM0, TIM_7, DISABLE);
        }
        break;
        default:
            break;
     }
}


#if (EXTEND_TIMER_ENABLE == 1)
/*扩展定时器*/
#define MAX_TIMER   10
volatile unsigned int TimerCount[MAX_TIMER]={0};

void EXTEND_TIMER_IRQHandler(void)
{
    int i;
    int j=0;
    TIM_ClearITPendingBit(TIMM0, EXTEND_TIMER);

    for(i=0;i<MAX_TIMER;i++)
    {
        if(TimerCount[i]!=0) 
        {
            TimerCount[i]--;
            j=1;
        }
    }
    if(!j) 
        TIM_Cmd(TIMM0, EXTEND_TIMER, DISABLE);
}

void s_SetTimer(unsigned char TimerNo, unsigned long count)
{
    TIM_InitTypeDef TIM_InitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;

    TimerCount[TimerNo] = count;

    TIM_InitStruct.TIM_Period = EXTEND_TIMER_UINT;
    TIM_InitStruct.TIMx = EXTEND_TIMER;
    TIM_Init(TIMM0, &TIM_InitStruct);
    TIM_ITConfig(TIMM0, TIM_InitStruct.TIMx, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = EXTEND_TIMER_IRQ_CHANNEL;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = EXTEND_TIMER_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = EXTEND_TIMER_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    TIM_Cmd(TIMM0, EXTEND_TIMER, ENABLE);
}

unsigned long s_CheckTimer(unsigned char TimerNo)
{
    return TimerCount[TimerNo];
}
#endif

#if (POWER_KEY_ENABLE == 1)
/*按键扫描定时器*/
static int (* timer_pwrkey_isr_handler)(void);
void PWR_KEY_TIMER_IRQHandler(void)
{
    TIM_ClearITPendingBit(TIMM0, PWR_KEY_TIMER);
    TIM_Cmd(TIMM0, PWR_KEY_TIMER, DISABLE);
    timer_pwrkey_isr_handler();
}

//定时器用于按键扫描
void s_SetPwrKbTimerEvent(void(*handler)(void),unsigned int timeMs)
{
    TIM_InitTypeDef TIM_InitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;

    TIM_InitStruct.TIM_Period = PWR_KEY_TIMER_UINT*timeMs;
    TIM_InitStruct.TIMx = PWR_KEY_TIMER;
    TIM_Init(TIMM0, &TIM_InitStruct);
    TIM_ITConfig(TIMM0, TIM_InitStruct.TIMx, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = PWR_KEY_TIMER_IRQ_CHANNEL;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = PWR_KEY_TIMER_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = PWR_KEY_TIMER_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    timer_pwrkey_isr_handler = handler;
    TIM_Cmd(TIMM0, PWR_KEY_TIMER, ENABLE);
}
#endif

#if (BEEP_PWM_ENABLE == 1)
/*BEEP on timeout*/
static int (* timer_beep_isr_handler)(void);
void BEEP_TIMEOUT_IRQHandler(void)
{
    TIM_ClearITPendingBit(TIMM0, BEEP_TIMEOUT_TIMER);
    TIM_Cmd(TIMM0, BEEP_TIMEOUT_TIMER, DISABLE);
    timer_beep_isr_handler();
}

void s_SetBeepTimerEvent(void(*handler)(void),unsigned int timeus)
{
    TIM_InitTypeDef TIM_InitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;

    TIM_InitStruct.TIM_Period = BEEP_TIMER_UINT*timeus;
    TIM_InitStruct.TIMx = BEEP_TIMEOUT_TIMER;
    TIM_Init(TIMM0, &TIM_InitStruct);
    TIM_ITConfig(TIMM0, TIM_InitStruct.TIMx, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = BEEP_TIMEOUT_IRQ_CHANNEL;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = BEEP_TIMEOUT_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = BEEP_TIMEOUT_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    timer_beep_isr_handler = handler;
    TIM_Cmd(TIMM0, BEEP_TIMEOUT_TIMER, ENABLE);
}
#endif

#if (LVGL_TICK_ENABLE == 1)
static int (* lvgl_timer_tick_isr_handler)(void);
void LVGL_TICK_TIMER_IRQHandler(void)
{
    TIM_ClearITPendingBit(TIMM0, LVGL_TICK_TIMER);
    lvgl_timer_tick_isr_handler();
}

void ConfigLVGLTickTimer(void(*handler)(void),unsigned int timems)
{
	TIM_InitTypeDef TIM_InitStruct;
	NVIC_InitTypeDef NVIC_InitStructure;

	TIM_InitStruct.TIM_Period = LVGL_TICK_TIMER_UINT*timems;
	TIM_InitStruct.TIMx = LVGL_TICK_TIMER;
	TIM_Init(TIMM0, &TIM_InitStruct);
	TIM_ITConfig(TIMM0, TIM_InitStruct.TIMx, ENABLE);

	NVIC_InitStructure.NVIC_IRQChannel = LVGL_TICK_TIMER_IRQ_CHANNEL;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = LVGL_TICK_TIMER_PREEMPTION_PRIORITY;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = LVGL_TICK_TIMER_SUB_PRIORITY;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	lvgl_timer_tick_isr_handler = handler;
	//TIM_Cmd(TIMM0, LVGL_TICK_TIMER, ENABLE);
}

void LVGLTickTimerEnable(void)
{
	TIM_Cmd(TIMM0, LVGL_TICK_TIMER, ENABLE);
}

void LVGLTickTimerDisable(void)
{
	TIM_Cmd(TIMM0, LVGL_TICK_TIMER, DISABLE);
}


#endif

#if (KEYBOARD_ENABLE == 1)
#if (KCU_ENABLE == 0)

/*kb timer*/
static int (* timer_kb_isr_handler)(void);

void s_SetKbTimerEvent(void(*handler)(void), uint32_t timeout_ms)
{
  TIM_InitTypeDef TIM_InitStruct;
  NVIC_InitTypeDef NVIC_InitStructure;

  TIM_InitStruct.TIM_Period = KB_KEY_TIMER_UINT * timeout_ms;
  TIM_InitStruct.TIMx = KB_TIMER;
  TIM_Init(TIMM0, &TIM_InitStruct);
  TIM_ITConfig(TIMM0, TIM_InitStruct.TIMx, ENABLE);

  NVIC_InitStructure.NVIC_IRQChannel = KB_TIMER_IRQ_CHANNEL;
  NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = KB_TIMER_PREEMPTION_PRIORITY;
  NVIC_InitStructure.NVIC_IRQChannelSubPriority = KB_TIMER_SUB_PRIORITY;
  NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
  NVIC_Init(&NVIC_InitStructure);
  timer_kb_isr_handler = handler;
  TIM_Cmd(TIMM0, KB_TIMER, ENABLE);
}

void Kb_TimerStop(void)
{
  TIM_ClearITPendingBit(TIMM0, KB_TIMER);
  TIM_Cmd(TIMM0, KB_TIMER, DISABLE);
}

void Kb_TimerStart(void)
{
  TIM_Cmd(TIMM0, KB_TIMER, ENABLE);
}

void KB_TIMER_IRQHandler(void)
{
   TIM_ClearITPendingBit(TIMM0, KB_TIMER);
   TIM_Cmd(TIMM0, KB_TIMER, DISABLE);
  timer_kb_isr_handler();
}

#endif

#endif

void BG_Init(uint32_t hz, uint32_t Hiperiod)
{

  timer_pwm_set bg_timerPWMSet;
  uint32_t Period = 0;
  uint32_t DutyCyclePeriod = 0;


  timerPWMSet.PWM_HZ = hz;
  timerPWMSet.DutyCycleHighPluse = Hiperiod;
  timerPWMSet.DutyCycleLowPluse = 1000;

  SYSCTRL_GetClocksFreq(&timerPWMSet.clocks);


  Period = timerPWMSet.clocks.PCLK_Frequency / timerPWMSet.PWM_HZ;

  DutyCyclePeriod = Period / (timerPWMSet.DutyCycleLowPluse + timerPWMSet.DutyCycleHighPluse);

  timerPWMSet.TIM_PWMSetStruct.TIM_LowLevelPeriod = DutyCyclePeriod * timerPWMSet.DutyCycleLowPluse;
  timerPWMSet.TIM_PWMSetStruct.TIM_HighLevelPeriod = DutyCyclePeriod * timerPWMSet.DutyCycleHighPluse;

  timerPWMSet.TIM_PWMSetStruct.TIMx = TIM_6;
  TIM_PWMInit(TIMM0, &timerPWMSet.TIM_PWMSetStruct);

  GPIO_PinRemapConfig(GPIOG, GPIO_Pin_3, GPIO_Remap_0);
}


#endif

