
#include "MyCustomConfig.h"
#include "Delay.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#pragma O0


//#pragma optimize ("g",off)


 /*180Mhz时钟时，当ulCount为1时，函数耗时3个时钟，延时=3*1/180us=1/60us*/
  /*
  SystemCoreClock=180000000
  us级延时,延时n微秒
  SysCtlDelay(n*(SystemCoreClock/3000000));
  ms级延时,延时n毫秒
  SysCtlDelay(n*(SystemCoreClock/3000));
  m级延时,延时n秒
  SysCtlDelay(n*(SystemCoreClock/3));
 */
 
#if defined   (__CC_ARM) /*!< ARM Compiler */
__asm void SysCtlDelay(unsigned long ulCount)
{
      subs r0, #1;
      bne    SysCtlDelay;
      bx      lr;
}
#elif defined ( __ICCARM__ ) /*!< IAR Compiler */
 void SysCtlDelay(unsigned long ulCount)
{
     __asm("    subs    r0, #1\n"
        "    bne   SysCtlDelay\n"
        "    bx      lr");
}
#endif

void SysCtl_DelayUs(unsigned int us)
{
   volatile unsigned long time_us;
   
    time_us = (My_SysFrequency / 3) * us;
    if(time_us > 20)
    {
          time_us -= 20;
    }
    SysCtlDelay(time_us);
}

void delay_us(unsigned int us) 
{
    volatile unsigned int i;

    for(i = 0; i < us*2; i++)
    {
#if  (My_SysFrequency >= SYS_FREQUENCY_108MHZ)

        __nop();__nop();__nop();__nop();__nop();
        __nop();__nop();__nop();__nop();__nop();
        __nop();__nop();__nop();__nop();__nop();
        __nop();__nop();__nop();__nop();__nop();
        __nop();__nop();__nop();__nop();__nop();
        __nop();__nop();__nop();__nop();__nop();
        __nop();__nop();__nop();__nop();__nop();
        __nop();__nop();__nop();__nop();__nop();
        __nop();__nop();__nop();__nop();__nop();

        __nop();__nop();__nop();__nop();__nop();
#endif

#if  (My_SysFrequency >= SYS_FREQUENCY_120MHZ)
        __nop();__nop();__nop();__nop();__nop();
        __nop();
#endif

#if  (My_SysFrequency >= SYS_FREQUENCY_132MHZ)
                __nop();__nop();__nop();__nop();__nop();
                __nop();
#endif

#if  (My_SysFrequency >= SYS_FREQUENCY_144MHZ)
                __nop();__nop();__nop();__nop();__nop();
                __nop();
#endif

#if  (My_SysFrequency >= SYS_FREQUENCY_156MHZ)
                __nop();__nop();__nop();__nop();__nop();
                __nop();
#endif

#if  (My_SysFrequency >= SYS_FREQUENCY_168MHZ)
                __nop();__nop();__nop();__nop();__nop();
                __nop();
#endif

#if  (My_SysFrequency >= SYS_FREQUENCY_180MHZ)
                __nop();__nop();__nop();__nop();__nop();
                __nop();
#endif

#if  (My_SysFrequency >= SYS_FREQUENCY_192MHZ)
                __nop();__nop();__nop();__nop();__nop();
                __nop();
#endif

#if  (My_SysFrequency >= SYS_FREQUENCY_204MHZ)
                __nop();__nop();__nop();__nop();__nop();
                __nop();
#endif
    }
}

void delay_ms(unsigned int ms)
{    
        volatile int i;
        for(i = 0; i < ms; i++)
        {
             delay_us(1000);
       }
}

void Delay_Ms(uint32_t ms)
{
    delay_ms(ms);
}


//#pragma optimize ("g",on)


#endif

