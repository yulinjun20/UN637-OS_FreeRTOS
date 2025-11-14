#ifndef _SYSTEM_H_
#define _SYSTEM_H_
#include "mhscpu.h"
//#include "keypad.h"


#define SN_LenErr -940
#define SN_Exist   -950
#define SN_NotExist   -960

void delay_us(unsigned int us);
void delay_ms(unsigned int ms);
void Lib_DelayMs(unsigned int ms);

/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
/* Exported macro ------------------------------------------------------------*/
/* Exported functions ------------------------------------------------------- */

void NMI_Handler(void);
void HardFault_Handler(void);
void MemManage_Handler(void);
void BusFault_Handler(void);
void UsageFault_Handler(void);
void SVC_Handler(void);
void DebugMon_Handler(void);
void PendSV_Handler(void);
void SysTick_Handler(void);
void UART0_IRQHandler(void);


#endif
