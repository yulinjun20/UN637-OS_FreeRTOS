#include <stdio.h>
#include <string.h>
#include "mhscpu.h"
#include "mhscpu_timer.h"
#include "mhscpu_trng.h"


#include "mhscpu_rtc.h"


#include "mhscpu_wdt.h"
#include "user.h"
#include "PCI.h"
#include "app_api.h"

//-----------------sys-------------------
int DLL_SysInit(void)
{
    return  s_SystemInit();
}

int DLL_SysBeep(void)
{
      Pwm_Beef(5,200);
}

int DLL_SysBeef(uint8_t mode,uint8_t dlyTimeMs)
{
     Pwm_Beef(mode, dlyTimeMs);
}

int DLL_SysSetDateTime(uint8_t *str)
{
   return SetTime(str);
}

int DLL_SysGetDateTime(uint8_t * str)
{
    return GetTime(str);
}

int DLL_SysReadSN (uint8_t * sn)
{
    int out_len;
    return Lib_ReadSN(sn, &out_len);
}

void DLL_SysSetTimer (uint8_t TimerID, uint16_t Cnt100ms)
{
     s_SetTimer( TimerID, Cnt100ms);
}

uint32_t DLL_SysCheckTimer(uint8_t TimerID)
{
      return s_CheckTimer(TimerID);
}

int DLL_SysGetVersion (uint8_t * version)
{
     return Lib_GetVersion(version);
}

int DLL_LoadApplicationFile (char *strFileName, uint8_t byFileType)
{
    return 0;
}

/*int DLL_DownLoad(unsigned char cType, unsigned short Index, unsigned char *dataBuf, unsigned long dataLen)
{
    return Dll_DownLoad(cType, Index, dataBuf, dataLen);
}*/


int DLL_SysReadTamperRecord(uint32_t *record)
{
    return s_ReadTriggerRecord(record);
}

void DLL_SysTriggerStatusClr(void)
{
    ClrSensorStatus();
}

int DLL_SysOpenSensor(void)
{
    OpenSensor();
    return 0;
}

void DLL_SysCloseSensor(void)
{
    CloseSensor();
}

void DLL_SysEnterSleep (void)
{
    
}


void DLL_SysSoftReset(void)
{
     SYSCTRL_SoftReset();
}

//====================pci======================

int  DLL_PciWriteDukptKey(BYTE keyType, BYTE keyNo, BYTE bdkLen, BYTE * bdk, BYTE ksnLen, BYTE * ksn)
{
    uint8_t BdkKsn[256];
    if(keyType != DUKPT_TYPE)
    {
          return PCI_KeyType_Err;
    }
    
    memcpy(BdkKsn, bdk, bdkLen);
    memcpy(BdkKsn + bdkLen, ksn, ksnLen);
    return Dll_PciWriteDukptKey(0,keyNo, bdkLen, ksnLen,  BdkKsn);
}





