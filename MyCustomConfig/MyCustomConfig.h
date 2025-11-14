#ifndef _MY_CUSTOM_CONFIG_H_
#define   _MY_CUSTOM_CONFIG_H_

#include "mhscpu.h"


#define SYS_FREQUENCY_108MHZ            108000000
#define SYS_FREQUENCY_120MHZ            120000000
#define SYS_FREQUENCY_132MHZ            132000000
#define SYS_FREQUENCY_144MHZ            144000000
#define SYS_FREQUENCY_156MHZ            156000000
#define SYS_FREQUENCY_168MHZ            168000000
#define SYS_FREQUENCY_180MHZ            180000000
#define SYS_FREQUENCY_192MHZ            192000000
#define SYS_FREQUENCY_204MHZ            204000000

/*Using this macro definition compiles the custom file*/
#define MH1903_MY_CUSTOM_BUILD

/*Select System frequency*/
//#define My_SysFrequency           SYS_FREQUENCY_192MHZ

#if (!((My_SysFrequency == SYS_FREQUENCY_108MHZ) ||\
         (My_SysFrequency == SYS_FREQUENCY_120MHZ) || \
         (My_SysFrequency == SYS_FREQUENCY_132MHZ) || \
         (My_SysFrequency == SYS_FREQUENCY_144MHZ) || \
         (My_SysFrequency == SYS_FREQUENCY_156MHZ) || \
         (My_SysFrequency == SYS_FREQUENCY_168MHZ) || \
         (My_SysFrequency == SYS_FREQUENCY_180MHZ) || \
         (My_SysFrequency == SYS_FREQUENCY_192MHZ) || \
         (My_SysFrequency == SYS_FREQUENCY_204MHZ)))

#define My_SysFrequency           SYS_FREQUENCY_180MHZ

#endif

/*Select extern or intern OSC. 0: intern; 1: extern.*/
#define MH1903_SELECT_EXT12MHZ_ENABLE    1

/**/
//#define MY_MH1903_CUSTOM_HARDWARE

#define MY_UARTPRINF_DEBUG_ENABLE         1
#define MY_DEBUG_COM                                  0

#define LVGL_TICK_ENABLE              1


/*WDT ON or OFF*/
#define WDT_ENABLE                    1

/*beep on or off. 0: disable; 1: enable*/
#define BEEP_ENABLE                   1

/*Power Key on or off. 0: disable; 1: enable*/
#define POWER_KEY_ENABLE        1

/*IC Smart Card Enable or Disable*/
#define ICC_ENABLE                      0// 0

/*MSR Enable or Disable*/
#define MSR_ENABLE                    0// 1

/*PICC Enable or Off*/
#define PICC_ENABLE                    0

/*RF_Module Enable or Disable*/
#define RF_MODULE_ENABLE       0


/*BPK Enable or Disable*/
#define BPK_ENABLE                     1

/*SENSOR Enable or Disable*/
#define SENSOR_ENABLE               0

/*keyboard Enable or Disable*/
#define KEYBOARD_ENABLE           1

/*LED Control On or Off*/
#define LED_CONTROL_ENABLE     0

#define RTC_ENABLE                       1

/*System_Pro On or Off*/
#define SYSTEM_PRO_ENABLE       1

/*FLASH Enable or Disable*/
#define FLASH_ENABLE                  1
#if (FLASH_ENABLE == 1)
#define SELECT_FLASH_INC_1MB       1
#define SELECT_FLASH_INC_512KB    2
#define SELECT_FLASH_EXT_8MB       3

#define USER_FLASH      SELECT_FLASH_EXT_8MB

#ifndef USER_FLASH
#define USER_FLASH      SELECT_FLASH_INC_1MB
#endif



#endif
//==========================Uart Device On/Off======================================
/*Uart Enable or Disable.  0: disable; 1: enable. */
#define UART0_DEV_ENABLE             1
#define UART1_DEV_ENABLE             1
#define UART2_DEV_ENABLE             0 // 1
#define UART3_DEV_ENABLE             0 // 1

#define UART_COMM_MAX                2
#define UART_RECV_BUF_SIZE_IN_BYTES     2048

/*Timer*/
#define TIMER_UINT_1_US   ((My_SysFrequency / 4) / 1000000)
#define TIMER_UINT_10_US   ((My_SysFrequency / 4) / 100000)
#define TIMER_UINT_100_US   ((My_SysFrequency / 4) / 10000)
#define TIMER_UINT_1_MS   ((My_SysFrequency / 4) / 1000)
#define TIMER_UINT_10_MS   ((My_SysFrequency / 4) / 100)
#define TIMER_UINT_100_MS   ((My_SysFrequency / 4) / 10)
#define TIMER_UINT_1_S   ((My_SysFrequency / 4) / 1)

/*Extend Timer enable*/
#define EXTEND_TIMER_ENABLE      1

#if (BEEP_ENABLE == 1)
    #define BEEP_PWM_ENABLE             1
#if (BEEP_PWM_ENABLE == 1)
    #define BEEP_TIMER_UINT       TIMER_UINT_1_US
#endif
#endif

#if (EXTEND_TIMER_ENABLE == 1)
    #define EXTEND_TIMER_UINT       TIMER_UINT_100_MS
#endif

#if (POWER_KEY_ENABLE == 1)
     #define PWR_KEY_TIMER_UINT      TIMER_UINT_1_MS
#endif

#if (KEYBOARD_ENABLE == 1)
#if (KCU_ENABLE == 0)
    #define KB_KEY_TIMER_UINT      TIMER_UINT_1_MS
#endif
#endif

#if (PICC_ENABLE == 1)
    #define RF_MODULE_ENABLE       1
#endif

#if (LVGL_TICK_ENABLE == 1)
    #define LVGL_TICK_TIMER_UINT      TIMER_UINT_1_MS
#endif

#endif

