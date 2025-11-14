#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (BPK_ENABLE == 1)

#include "mhscpu.h"
#include "mhscpu_sensor.h"
#include "mhscpu_bpk.h"
#include "user.h"
#include "mhscpu.h"
#include "mhscpu_it.h"
#include "mhscpu_exti.h"
#include "bpk.h"

void clearBPK(void);
void setBPK(void);
void printBPK(void);

void SENSOR_DisableAll(void)
{
	SENSOR_EXTCmd(DISABLE);
	while (RESET != SENSOR_EXTIsRuning());		
//	SENSOR_ClearITPendingBit();
	
	SENSOR_ANACmd(SENSOR_ANA_VOL_HIGH | SENSOR_ANA_VOL_LOW | SENSOR_ANA_TEMPER_HIGH | SENSOR_ANA_TEMPER_LOW
	              | SENSOR_ANA_XTAL32K | SENSOR_ANA_MESH | SENSOR_ANA_VOLGLITCH, DISABLE);
}  


void BPK_ReadLockFun(void)
{
	printf("%s\n", __func__);
    BPK_KeyReadLock(BPK_KEY_REGION_0 | BPK_KEY_REGION_1, ENABLE);
}

void BPK_ReadUnlockFun(void)
{
	printf("%s\n", __func__);
    BPK_KeyReadLock(BPK_KEY_REGION_0 | BPK_KEY_REGION_1, DISABLE);
}

void BPK_WriteLockFun(void)
{
	printf("%s\n", __func__);
	BPK_KeyWriteLock(BPK_KEY_REGION_0 | BPK_KEY_REGION_1, ENABLE);
}

void BPK_WriteUnlockFun(void)
{
	printf("%s\n", __func__);
	BPK_KeyWriteLock(BPK_KEY_REGION_0 | BPK_KEY_REGION_1, DISABLE);
}

void BPK_ReadLock_Test(void)
{
	printf("=======================%s=======================\n", __func__);
	printf("write and read lock disable\n");
	BPK_ReadUnlockFun();
	BPK_WriteUnlockFun();
	clearBPK();
       setBPK();
	printf("read lock enable\n");
	BPK_ReadLockFun();
	printBPK();
}

void BPK_WriteLock_Test(void)
{
	printf("=======================%s=======================\n", __func__);
	printf("write and read lock disable\n");
	BPK_ReadUnlockFun();
	BPK_WriteUnlockFun();
	clearBPK();
       setBPK();
	printf("write lock enable\n");
	BPK_WriteLockFun();
	clearBPK();
}

void BPK_KeyClean_Test(void)
{
	printf("=======================%s=======================\n", __func__);
	printf("write and read lock disable\n");
	BPK_ReadUnlockFun();
	BPK_WriteUnlockFun();
    setBPK();
	printf("clean region 0\n");	
    BPK_KeyClear(BPK_KEY_REGION_0);
    printBPK();
	printf("clean region 1\n");		
    BPK_KeyClear(BPK_KEY_REGION_1);
    printBPK();
}


void BPK_Lock_Test(void)
{
	printf("=======================%s=======================\n", __func__);
	printf("--------Lock WriteLock ReadLock Test-------\n");
	BPK_ReadLockFun();
	BPK_WriteLockFun();
	printf("BPK_LRA = %08X\n", BPK->BPK_LRA);
	printf("BPK_LWA = %08X\n", BPK->BPK_LWA);
	
	printf("\nLock WriteLock ReadLock\n\n");
	BPK_Lock(BPK_LR_LOCK_KEYWRITE | BPK_LR_LOCK_KEYREAD, ENABLE);
	BPK_ReadUnlockFun();
	BPK_WriteUnlockFun();
	printf("BPK_LRA = %08X\n", BPK->BPK_LRA);
	printf("BPK_LWA = %08X\n", BPK->BPK_LWA);
	
	printf("\nUnlock WriteLock ReadLock\n\n");
	BPK_Lock(BPK_LR_LOCK_KEYWRITE | BPK_LR_LOCK_KEYREAD, DISABLE);
	BPK_ReadUnlockFun();
	BPK_WriteUnlockFun();
	printf("BPK_LRA = %08X\n", BPK->BPK_LRA);
	printf("BPK_LWA = %08X\n", BPK->BPK_LWA);
	
	printf("\n-----------Lock KeyClear Test-------------\n");
	printf("\nLock KeyClear\n\n");
	BPK_Lock(BPK_LR_LOCK_KEYCLEAR, ENABLE);
	BPK_KeyClean_Test();
	
	printf("\nUnlock KeyClear\n\n");
	BPK_Lock(BPK_LR_LOCK_KEYCLEAR, DISABLE);
	BPK_KeyClean_Test();
	
	printf("\n--------------Lock Reset Test-------------\n");
	setBPK();
    BPK_KeyReadLock(BPK_KEY_REGION_0, ENABLE);
    BPK_KeyReadLock(BPK_KEY_REGION_1, ENABLE);
    BPK_KeyWriteLock(BPK_KEY_REGION_0, ENABLE);
    BPK_KeyWriteLock(BPK_KEY_REGION_1, ENABLE);
	printf("BPK_LRA = %08X\n", BPK->BPK_LRA);
	printf("BPK_LWA = %08X\n", BPK->BPK_LWA);
	printf("SEN_EXTS_START = %08X\n", SENSOR->SEN_EXTS_START);
	
	SENSOR_DisableAll();
}

void BPK_LockLock_Test(void)
{
	printf("=======================%s=======================\n", __func__);
	printf("lock disable\n");
	BPK_Lock(BPK_LR_LOCK_KEYWRITE | BPK_LR_LOCK_KEYREAD |
			 BPK_LR_LOCK_RESET | BPK_LR_LOCK_KEYCLEAR, DISABLE);
	printf("BPK->BPK_LR = %08X\n", BPK->BPK_LR);
	
	printf("lock enable\n");
	BPK_Lock(BPK_LR_LOCK_KEYWRITE | BPK_LR_LOCK_KEYREAD |
			 BPK_LR_LOCK_RESET | BPK_LR_LOCK_KEYCLEAR, ENABLE);
	printf("BPK->BPK_LR = %08X\n", BPK->BPK_LR);
	
	printf("\nBPK_LockSelf Exe\n\n");
	BPK_LockSelf();
	printf("BPK->BPK_LR = %08X\n", BPK->BPK_LR);
	printf("lock disable\n");
	BPK_Lock(BPK_LR_LOCK_KEYWRITE | BPK_LR_LOCK_KEYREAD |
			 BPK_LR_LOCK_RESET | BPK_LR_LOCK_KEYCLEAR, DISABLE);
	printf("BPK->BPK_LR = %08X\n", BPK->BPK_LR);
	
	printf("\n\n*****************************************************\n");
	printf("After Lock BPK_LR, you need repower the battery!!!");
	printf("\n*****************************************************\n");	
}


void clearBPK(void)
{
	uint32_t buf[BPK_KEY_NUM];
	uint32_t index = 0;
	
	while (BPK_IsReady() == RESET);
	
	//clear buf
	memset(buf, 0, sizeof(buf));

	/*printf("bufValue:\r\n");
	for (index = 0; index < sizeof(buf)/sizeof(buf[0]); index++)
	{
		printf("%08X ", buf[index]);
		if (3 == index % 4)
		{
			printf("\n");
		}
	}
	printf("\r\n");*/
	BPK_WriteKey(buf,sizeof(buf)/sizeof(buf[0]),0);
}

void setBPK(void)
{
	uint32_t buf[BPK_KEY_NUM];
	uint32_t index = 0;
	
	while (BPK_IsReady() == RESET);
	
	//set buf 0~X
	for (index = 0; index < sizeof(buf)/sizeof(buf[0]); index++)
	{
		buf[index] = index;
	}

	/*printf("bufValue:\r\n");
	for (index = 0; index < sizeof(buf)/sizeof(buf[0]); index++)
	{
		printf("%08X ", buf[index]);
		if (3 == index % 4)
		{
			printf("\n");
		}
	}
	printf("\r\n");*/
	BPK_WriteKey(buf,sizeof(buf)/sizeof(buf[0]),0);
}

void printBPK(void)
{
	uint32_t key[BPK_KEY_NUM];
	uint32_t index = 0;
	
//	while (BPK_IsReady() == RESET){printf("222\r\n");
//	Delay_Ms(300);}
	while (BPK_IsReady() == RESET);

	printf("readKey:\r\n");
	memset(key, 0, sizeof(key));
	BPK_ReadKey(key,sizeof(key)/sizeof(key[0]),0);
	for (index = 0; index < sizeof(key)/sizeof(key[0]); index++)
	{
		printf("%08X ", key[index]);
		if (3 == index % 4)
		{
			printf("\n");
		}
	}
	printf("\r\n");
	memset(key, 0, sizeof(key));
}


void BPK_Init(void)
{
         SENSOR_DisableAll();
         BPK_ReadUnlockFun();
	  BPK_WriteUnlockFun();
}


int  Dll_BpkWrite(uint32_t Key[], uint32_t key_Len, uint32_t Key_Offset)
{
	int iret;
	uint32_t index = 0;
	if(BPK_IsReady() == RESET)
	{
		return ERROR;
	}
	printf("bufValue:\r\n");
	for (index = 0; index < key_Len; index++)
	{
		printf("%02X ", Key[index]);
		if (3 == index % 4)
		{
			printf("\n");
		}
	}
	printf("\r\n");
	for (index = 0; index < key_Len; index++)
	{
		BPK->KEY[Key_Offset + index] = Key[index];
	}
	return SUCCESS;
}


int  Dll_BpkRead(uint32_t *Buf, uint32_t Key_Len, uint32_t Key_Offset)
{
  uint32_t index = 0;
	int ret;
	if(BPK_IsReady() == RESET)
	{
		return ERROR;
	}
	printf("readKey:\r\n");
	memset(Buf, 0, sizeof(Buf));
  for (index = 0; index < Key_Len; index++)
	{
		Buf[index] = BPK->KEY[Key_Offset + index];
	}
	for (index = 0; index < Key_Len; index++)
	{
		printf("%02X ", Buf[index]);
		if (3 == index % 4)
		{
			printf("\n");
		}
	}
	printf("\r\n");
	return SUCCESS;
}

void  Dll_BpkClear(uint16_t BPK_KEY_Region)
{
	BPK_KeyClear(BPK_KEY_Region);
}

int  Dll_BpkInit(void)
{
   BPK_Init();
	 return 0;
}

void Dll_BpkOpen(void)
{
		Dll_BpkInit();
}
	
void Dll_BpkClose(void)
{
	BPK_ReadLockFun();
	BPK_WriteLockFun();
}

void testBpk(void)
{
     uint32_t key[4] = {2, 3, 4, 5};
     uint32_t buf[4] = {0, 0, 0, 0};
     uint32_t key_len;
     uint32_t key_offset = 0;
     int iret = 0;

     Dll_BpkInit();
     key_len = sizeof(key) / sizeof(key[0]);
     iret = Dll_BpkWrite(key, key_len, key_offset);
     printf("Dll_BpkWrite %d\r\n", iret);

     key_len = sizeof(buf) / sizeof(buf[0]);
     iret = Dll_BpkRead(buf, key_len, key_offset);
     printf("Dll_BpkRead %d\r\n", iret);
     printf("Data %08d%08d%08d%08d\r\n", buf[0], buf[1], buf[2], buf[3]);
}

#endif

#endif

