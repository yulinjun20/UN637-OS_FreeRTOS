#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (SYSTEM_PRO_ENABLE == 1)


#include "mhscpu.h"
#include "system.h"
#include "user.h"
#include "mhscpu.h"
#include "mhscpu_it.h"
#include "mhscpu_exti.h"

#include <string.h>
#include <stdio.h>

#include "hardware.h"



#define MH1903_APP_MAXVER 0x01
#define MH1903_APP_MIDVER 0x00
#define MH1903_APP_MINVER 0x00



unsigned long asc_to_ulong(unsigned char *asc)
{
    char i, blen;
    unsigned long dwTmp;
    blen = strlen((char *)asc);
    if (blen > 8) blen = 8;
    dwTmp = 0;
    for (i = 0; i < blen; i++) {
        if ((asc[i] < '0') || (asc[i] > '9'))
            return -1;
        dwTmp = dwTmp * 10 + (asc[i] - '0');
    }
    return dwTmp;
}

int Dll_SysWriteSN(unsigned char *serialNo, int len)
{
	unsigned char snbuf[20]={0};
	unsigned char flag[2]={0};

	flash_read(flag,SERIAL_NO,1);
//	if(flag[0] == 0x55) return SN_Exist;

	snbuf[0] = 0x55;
	memcpy(snbuf+1,serialNo,len);
	flash_write_witherase(SERIAL_NO,snbuf,len+1);
	return 0;
}

int Dll_SysReadSN(unsigned char *serialNo)
{
	unsigned char snbuf[20]={0};
	
	flash_read(snbuf,SERIAL_NO,13);
	if(snbuf[0] != 0x55) return SN_NotExist;
	memcpy(serialNo,snbuf+1,12);
	return 0;
}


int Lib_GetVersion(unsigned char *version)
{
        flash_read(&version[0], BOOTVERSION_ADDR, 3);
        version[3] = MH1903_APP_MAXVER;
        version[4] = MH1903_APP_MIDVER;
        version[5] = MH1903_APP_MINVER;
	
        return 0;
}

int Dll_SysGetVersion(unsigned char *version)
{
	return Lib_GetVersion(version);
}

void GetUSN(unsigned char *usn)
{
//MH1903存放唯一序列号地址是:0x40008C04 ,一共16字节
   
 	memcpy(usn, (unsigned char*)0x40008C04 , 16);
}	

void Dll_GetUSN(unsigned char *usn)
{
	GetUSN(usn);
}

void GetDevKeyID(unsigned char *dev_keyid)
{
    unsigned char buf[13];
    unsigned char usn[16];
    memset(buf, 0, sizeof(buf));
    buf[0] = 'B';
    buf[1] = 'F';
    buf[2] = '2';
    GetUSN(usn);
    memcpy(&buf[3], &usn[6], 10);
    memcpy(dev_keyid, buf, 13);
}


void EnterCriticalSection(void)
{
      __disable_fault_irq();
    __disable_irq();
}

void ExitCriticalSection(void)
{
    __enable_fault_irq();
    __enable_irq();
}

/**
  * @brief  This function handles Hard Fault exception.
  * @param  None
  * @retval None
  */
void HardFault_Handler(void)
{
  /* Go to infinite loop when Hard Fault exception occurs */
  if(CoreDebug->DHCSR & 1)
  {
    __breakpoint(0);
  }
  while (1)
  {
  }
}

/**
  * @brief  This function handles Memory Manage exception.
  * @param  None
  * @retval None
  */
void MemManage_Handler(void)
{
  /* Go to infinite loop when Memory Manage exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Bus Fault exception.
  * @param  None
  * @retval None
  */
void BusFault_Handler(void)
{
  /* Go to infinite loop when Bus Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles Usage Fault exception.
  * @param  None
  * @retval None
  */
void UsageFault_Handler(void)
{
  /* Go to infinite loop when Usage Fault exception occurs */
  while (1)
  {
  }
}

/**
  * @brief  This function handles SVCall exception.
  * @param  None
  * @retval None
  */
/*void SVC_Handler(void)
{
}*/

/**
  * @brief  This function handles Debug Monitor exception.
  * @param  None
  * @retval None
  */
void DebugMon_Handler(void)
{
}

/**
  * @brief  This function handles PendSVC exception.
  * @param  None
  * @retval None
  */
/*void PendSV_Handler(void)
{
}*/

/**
  * @brief  This function handles SysTick Handler.
  * @param  None
  * @retval None
  */
/*void SysTick_Handler(void)
{
	printf("SysTick_Handler\r\n");
}*/

#endif

#endif

