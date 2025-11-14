#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (SENSOR_ENABLE == 1)


#include <string.h>
#include <stdio.h>
#include "mhscpu.h"
#include "mhscpu_sensor.h"
#include "mhscpu_bpk.h"
#if (FLASH_ENABLE == 1)
#include "flash.h"
#endif
#include "sensor.h"
#include "user.h"


//#define    printf


volatile unsigned char g_TriggerFlag = 0;

void NVIC_Configuration(void);
void UART_Configuration(void);
void SENSOR_Configuration(void);

static void clearBPK(void);
static void setBPK(void);
static void printBPK(void);
//void SENSOR_NVIC(unsigned char flag);
void SENSOR_NVIC_Disenable(void);
void SENSOR_NVIC_Enable(void);

static void ByteToDword(BYTE *pbyIn, uint32_t iLen, DWORD *pdwOut)
{
    uint32_t i;
    for (i=0; i<iLen; i+=4)
    {
        pdwOut[i/4] = (pbyIn[i]*256+pbyIn[i+1])*65536
            +pbyIn[i+2]*256+pbyIn[i+3];
    }
}

static void DwordToBytes(DWORD *pdwIn, uint32_t iLen, BYTE *pbyOut)
{
    uint32_t i;

    for (i=0; i<iLen; i++)
    {
        pbyOut[i*4  ] = (BYTE)(pdwIn[i]>>24);
        pbyOut[i*4+1] = (BYTE)(pdwIn[i]>>16);
        pbyOut[i*4+2] = (BYTE)(pdwIn[i]>>8);
        pbyOut[i*4+3] = (BYTE)pdwIn[i];
    }
}

void SENSOR_Configuration(void)
{
    SENSOR_EXTInitTypeDef SENSOR_EXTInitStruct;
    uint32_t SENSOR_ANA;
#ifdef SENSOR_MODE_DYNAMIC
    uint32_t port_dynamic;
#endif
    
#ifdef SENSOR_MODE_STATIC
    uint32_t port_static;
#endif

    uint32_t port_pull;
    
    
#ifdef SENSOR_NOTIFY_PIN_ON
    SensorNotify_Pin_ConfigOutput();
#ifdef SENSOR_NOTIFY_PIN__ACTIVE_LOW
    SensorNotify_Pin_High();
#else
    SensorNotify_Pin_Low();
#endif
#endif

    SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_BPU,ENABLE);

#ifdef SENSOR_MODE_DYNAMIC
    port_dynamic = 0;
    port_pull = 0;
    #ifdef SENSOR_DYNAMIC_PORT_S01_ENABLE
    port_dynamic |=SENSOR_Port_S01;
    port_pull |= SENSOR_Port_S1;
    #endif
    #ifdef SENSOR_DYNAMIC_PORT_S23_ENABLE
    port_dynamic |=SENSOR_Port_S23;
    port_pull |= SENSOR_Port_S3;
    #endif
    #ifdef SENSOR_DYNAMIC_PORT_S45_ENABLE
    port_dynamic |=SENSOR_Port_S45;
    port_pull |= SENSOR_Port_S5;
    #endif
    #ifdef SENSOR_DYNAMIC_PORT_S67_ENABLE
    port_dynamic |=SENSOR_Port_S67;
    port_pull |= SENSOR_Port_S7;
    #endif
#endif

#ifdef SENSOR_MODE_STATIC
    port_static = 0;
    #ifdef SENSOR_STATIC_PORT_S0_ENABLE
    port_static |= SENSOR_Port_S0;
    port_pull |= SENSOR_Port_S0;
    #endif
    #ifdef SENSOR_STATIC_PORT_S1_ENABLE
    port_static |= SENSOR_Port_S1;
    port_pull |= SENSOR_Port_S1;
    #endif
    #ifdef SENSOR_STATIC_PORT_S2_ENABLE
    port_static |= SENSOR_Port_S2;
    port_pull |= SENSOR_Port_S2;
    #endif
    #ifdef SENSOR_STATIC_PORT_S3_ENABLE
    port_static |= SENSOR_Port_S3;
    port_pull |= SENSOR_Port_S3;
    #endif
    #ifdef SENSOR_STATIC_PORT_S4_ENABLE
    port_static |= SENSOR_Port_S4;
    port_pull |= SENSOR_Port_S4;
    #endif
    #ifdef SENSOR_STATIC_PORT_S5_ENABLE
    port_static |= SENSOR_Port_S5;
    port_pull |= SENSOR_Port_S5;
    #endif
    #ifdef SENSOR_STATIC_PORT_S6_ENABLE
    port_static |= SENSOR_Port_S6;
    port_pull |= SENSOR_Port_S6;
    #endif
    #ifdef SENSOR_STATIC_PORT_S7_ENABLE
    port_static |= SENSOR_Port_S7;
    port_pull |= SENSOR_Port_S7;
    #endif
#endif

    memset(&SENSOR_EXTInitStruct, 0, sizeof(SENSOR_EXTInitStruct));
#ifdef SENSOR_MODE_STATIC
    SENSOR_EXTInitStruct.SENSOR_Port_Static = port_static;
#endif
#ifdef SENSOR_MODE_DYNAMIC
    SENSOR_EXTInitStruct.SENSOR_Port_Dynamic = port_dynamic;   
#endif
    SENSOR_EXTInitStruct.SENSOR_Port_Pull = port_pull;
    SENSOR_EXTInitStruct.SENSOR_DynamicFrequency = SENSOR_DynamicFrequency_1s;
    SENSOR_EXTInitStruct.SENSOR_GlitchEnable = ENABLE;
    SENSOR_EXTInitStruct.SENSOR_Dynamic_Sample = SENSOR_DYNAMIC_SAMPLE_2;
    SENSOR_EXTInitStruct.SENSOR_Port_Enable = ENABLE;	

    SENSOR_ClearITPendingBit();
    printf("SENSOR_ClearITPendingBit is ok \r\n");
    //ANAƒ⁄≤ø¥•∑¢
    SENSOR_ANA = SENSOR_ANA_VOL_HIGH|
    SENSOR_ANA_VOL_LOW|
    SENSOR_ANA_TEMPER_HIGH|
    SENSOR_ANA_TEMPER_LOW|
    SENSOR_ANA_MESH |
    SENSOR_ANA_XTAL32K |
    SENSOR_ANA_VOLGLITCH;

    SENSOR_EXTCmd(DISABLE);
    //»Ìπ•ª˜ πƒ‹
    SENSOR_Soft_Enable();
    //ø™∆ÙµÁ—π√´¥ÃºÏ≤‚:
    //0£∫ø™∆ÙµÁ—π√´¥ÃºÏ≤‚µƒ√´¥Ã¬À≥˝π¶ƒ‹; 
    //1£∫πÿ±’µÁ—π√´¥ÃºÏ≤‚µƒ√´¥Ã¬À≥˝π¶ƒ‹£¨>5nsµƒ√´¥ÃæÕª·±®π•ª˜
    SENSOR->SEN_VG_DETECT &= ~0X04;

    while(SET == SENSOR_EXTIsRuning());
    printf("SENSOR_EXTIsRuning is ok \r\n");
    SENSOR_EXTInit(&SENSOR_EXTInitStruct);
    SENSOR_AttackRespMode(SENSOR_Interrupt);

    NVIC_ClearPendingIRQ(SENSOR_IRQn);
    SENSOR_EXTCmd(ENABLE);

    SENSOR_ANACmd(SENSOR_ANA, ENABLE);
}

void SENSOR_Close(void)
{
     SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_BPU, ENABLE);
}



static void clearBPK(void)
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

static void setBPK(void)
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

static void printBPK(void)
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


int Is_TriggerDetected(void)
{
    return g_TriggerFlag;
}


int s_WriteTriggerFlag(unsigned int value)
{
    uint8_t flag[10];
    int ret;	
    memset(flag,0,sizeof(flag));
    flag[0] = 0x55;
    flag[1] = 0xaa;
    DwordToBytes(&value, 1, flag+2);
#if (FLASH_ENABLE == 1)
    //	eraseFlashPage(TRIGGER_FLAG_ADDR);
    //	flash_write(TRIGGER_FLAG_ADDR, flag, 10);
    ret = flash_write_witherase( TRIGGER_FLAG_ADDR, flag, 10);

    memset(flag,0,sizeof(flag));	
    flash_read(flag, TRIGGER_FLAG_ADDR, 10);
    //   printf("flag:%02x %02x %02x %02x %02x %02x \r\n", flag[0], flag[1], flag[2], flag[3],flag[4],flag[5]);
#endif
    return ret;
}

int s_ReadTriggerFlag()
{
    uint8_t flag[10];

    memset(flag,0,sizeof(flag));	
#if (FLASH_ENABLE == 1)
    flash_read(flag, TRIGGER_FLAG_ADDR, 10);
#endif
    //	printf("flag:%02x,%02x\r\n",flag[0],flag[1]);
    printf("flag:%02x %02x %02x %02x %02x %02x \r\n", flag[0], flag[1], flag[2], flag[3],flag[4],flag[5]);
    if(memcmp(flag,"\x55\xaa",2)==0) return 1;
    else return 0;
}

int s_ReadTriggerRecord(uint32_t *status)
{
      uint8_t flag[10];
		
	memset(flag,0,sizeof(flag));	
//    SENSOR_NVIC_Disenable();
//    s_IccSaveIntr();
#if (FLASH_ENABLE == 1)
	flash_read(flag, TRIGGER_FLAG_ADDR, 10);
#endif
//    SENSOR_NVIC_Enable();
//       s_IccRestoreIntr();

       ByteToDword(&flag[2], 4, status);
       if(memcmp(flag,"\x55\xaa",2)==0)
        {
             return 0;
        }
       return 1;
}

int s_ClearTriggerFlag()
{
    	uint8_t flag[10];
       int ret;
	memset(flag,0,sizeof(flag));
#if (FLASH_ENABLE == 1)
//	eraseFlashPage(TRIGGER_FLAG_ADDR);
//	flash_write(TRIGGER_FLAG, flag, 10);
       ret = flash_write_witherase( TRIGGER_FLAG_ADDR, flag, 10);
#endif
	return 0;
}

void Trigger_ReadStaus(uint32_t *status)
{
	uint32_t tmpreg;

	*status = 0;
	tmpreg = SENSOR_GetITStatusReg();
	printf("Trigger_ReadStaus tmpreg is %08x\r\n",tmpreg);

      // printf("SENSOR->SEN_LOCK: %08x\r\n", SENSOR->SEN_LOCK);
#ifdef SENSOR_MODE_DYNAMIC
	if(tmpreg & SENSOR_IT_EXTS)
	{
	#ifdef SENSOR_DYNAMIC_PORT_S01_ENABLE
		if(tmpreg & SENSOR_Port_S01) {*status |= 0x00000002; printf("ext dynamic 1 tampered\r\n");}
       #endif

       #ifdef SENSOR_DYNAMIC_PORT_S23_ENABLE
		if(tmpreg & SENSOR_Port_S23) {*status |= 0x00000008; printf("ext dynamic 3 tampered\r\n");}
       #endif

       #ifdef SENSOR_DYNAMIC_PORT_S45_ENABLE
		if(tmpreg & SENSOR_Port_S45) {*status |= 0x00000020; printf("ext dynamic 5 tampered\r\n");}
       #endif

       #ifdef SENSOR_DYNAMIC_PORT_S67_ENABLE
		if(tmpreg & SENSOR_Port_S67) {*status |= 0x00000080; printf("ext dynamic 7 tampered\r\n");}
	#endif
	}
#endif

#ifdef SENSOR_MODE_STATIC
    #ifdef SENSOR_STATIC_PORT_S0_ENABLE
        if(tmpreg & SENSOR_Port_S0) {*status |= 0x00000001; printf("ext static 0 tampered\r\n");}
    #endif
    #ifdef SENSOR_STATIC_PORT_S1_ENABLE
        if(tmpreg & SENSOR_Port_S1) {*status |= 0x00000002; printf("ext static 1 tampered\r\n");}
    #endif
    #ifdef SENSOR_STATIC_PORT_S2_ENABLE
        if(tmpreg & SENSOR_Port_S2) {*status |= 0x00000004; printf("ext static 2 tampered\r\n");}
    #endif
    #ifdef SENSOR_STATIC_PORT_S3_ENABLE
        if(tmpreg & SENSOR_Port_S3) {*status |= 0x00000008; printf("ext static 3 tampered\r\n");}
    #endif
    #ifdef SENSOR_STATIC_PORT_S4_ENABLE
        if(tmpreg & SENSOR_Port_S4) {*status |= 0x00000010; printf("ext static 4 tampered\r\n");}
    #endif
    #ifdef SENSOR_STATIC_PORT_S5_ENABLE
        if(tmpreg & SENSOR_Port_S5) {*status |= 0x00000020; printf("ext static 5 tampered\r\n");}
    #endif
    #ifdef SENSOR_STATIC_PORT_S6_ENABLE
        if(tmpreg & SENSOR_Port_S6) {*status |= 0x00000040; printf("ext static 6 tampered\r\n");}
    #endif
    #ifdef SENSOR_STATIC_PORT_S7_ENABLE
        if(tmpreg & SENSOR_Port_S7) {*status |= 0x00000080; printf("ext static 7 tampered\r\n");}
    #endif
#endif

	if(tmpreg & SENSOR_IT_VOL_HIGH)
	{
		*status |= 0x00001000;	
		printf("High voltage tampered\r\n");
	}
	if(tmpreg & SENSOR_IT_VOL_LOW)
	{
		*status |= 0x00002000;	
		printf("Low voltage tampered\r\n");
	}
	if(tmpreg & SENSOR_IT_TEMPER_HIGH)
	{
		*status |= 0x00004000;				
		printf("High temperature tampered\r\n");
	}
	if(tmpreg & SENSOR_IT_TEMPER_LOW)
	{
		*status |= 0x00008000;	
		printf("Low temperature tampered\r\n");
	}
	if(tmpreg & SENSOR_IT_GLITCH)
	{
		*status |= 0x00010000;
		printf("Glitch tampered\r\n");
	}
	if(tmpreg & SENSOR_IT_XTAL32K)
	{
		*status |= 0x00020000;
		printf("XTAL32K tampered\r\n");
	}
	if(tmpreg & SENSOR_IT_MESH)
	{
		*status |= 0x00040000;
		printf("Mesh tampered\r\n");
	}
	if(tmpreg & SENSOR_IT_SSC)
	{
		*status |= 0x00100000;
		printf("SSC tampered\r\n");
	}
}



void Trigger_ClearStaus(void)
{
    SENSOR_ClearITPendingBit();
    NVIC_ClearPendingIRQ(SENSOR_IRQn);
}


//0:first  1:other
unsigned char Trigger_ReadIsFirstConfig(void)
{
    uint32_t tmp_reg;

    tmp_reg = SENSOR->SEN_EXT_CFG;
    if(tmp_reg == 0x00A5A000) 
    {
        return 0;
    }
    else
    {
        return 1;
    }  
}

int TriggerMode_Read(unsigned int *value)
{
    uint8_t flag[10];

    memset(flag,0,sizeof(flag));	
 
#if (FLASH_ENABLE == 1)
    flash_read(flag, TRIGGER_MODE, 10);
#endif
    ByteToDword(&flag[2], 4, value);
    if(memcmp(flag,"\x55\xaa",2)==0)
    {
        return 0;
    }
    return 1;
}

int TriggerMode_Write(unsigned int value)
{
      uint8_t flag[10];
	int ret;	
	memset(flag,0,sizeof(flag));
	flag[0] = 0x55;
	flag[1] = 0xaa;
	DwordToBytes(&value, 1, flag+2);
#if (FLASH_ENABLE == 1)
//	eraseFlashPage(TRIGGER_FLAG_ADDR);
//	flash_write(TRIGGER_FLAG_ADDR, flag, 10);
       ret = flash_write_witherase( TRIGGER_MODE, flag, 10);
#endif
	return ret;
}



int CheckTriggerStatus(void)
{
    uint32_t tmpreg;
    unsigned char tmpflag;
    int i;
#ifdef SENSOR_NOTIFY_PIN__ACTIVE_LOW	
    SensorNotify_Pin_High();
#else
    SensorNotify_Pin_Low();
#endif
    tmpflag = Trigger_ReadIsFirstConfig();
    printf("tmpflag is %d\r\n",tmpflag);
    //≈–∂œ≈¶ø€µÁ≥ÿ «∑ÒµÙµÁ
    if(tmpflag == 0)
    {//first
        s_WriteTriggerFlag(0);
#ifdef SENSOR_NOTIFY_PIN__ACTIVE_LOW	
        SensorNotify_Pin_Low();
#else
        SensorNotify_Pin_High();
#endif
        g_TriggerFlag =  1;
        return 0;
    }

    for(i=0;i<1000;i++);

    //∂¡»°¥•∑¢◊¥Ã¨
    Trigger_ReadStaus(&tmpreg);
    printf("tmpreg is %08x\r\n",tmpreg);
    if(tmpreg & 0x0017F0FF)
    {
        printf("---tamper detected\r\n");
        s_WriteTriggerFlag(tmpreg);
    }
	
    if(s_ReadTriggerFlag()==1)
    {
#ifdef SENSOR_NOTIFY_PIN__ACTIVE_LOW	
        SensorNotify_Pin_Low();
#else
        SensorNotify_Pin_High();
#endif
        g_TriggerFlag = 1;
        return 1;
    }
    g_TriggerFlag = 0;
    return 0;
}


void SENSOR_IRQHandler(void)
{
    int i, ret;
    uint32_t temp;
 //   printf("SENSOR_IRQHandler in %08X\r\n",SENSOR->SEN_STATE);//0
    //SENSOR->SEN_STATE = 0;
#ifdef SENSOR_NOTIFY_PIN__ACTIVE_LOW	
    SensorNotify_Pin_Low();
#else
    SensorNotify_Pin_High();
#endif

    NVIC_ClearPendingIRQ(SENSOR_IRQn);
    s_WriteTriggerFlag(SENSOR->SEN_STATE);

    clearBPK();
#if (FLASH_ENABLE == 1)
#ifdef KEY_START_ADDR
    #if (KEY_START_ADDR > KEY_START_ADDR)
        for(i = 0 ; i < 5; i++)
        {
            eraseFlashPage(KEY_START_ADDR+i*FLASH_PAGE_SIZE);
        }
    #endif
#endif

#ifdef DUKPT_ADDR
    #if (DUKPT_ADDR > KEY_START_ADDR)
        eraseFlashPage(DUKPT_ADDR);
    #endif
#endif

#endif
    g_TriggerFlag = 1;
    SENSOR_NVIC_Disenable();
}




void NVIC_Configuration(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;

	NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);
	
	NVIC_InitStructure.NVIC_IRQChannel = SENSOR_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}


//void SENSOR_NVIC(unsigned char flag)
//{
//	NVIC_InitTypeDef NVIC_InitStructure;

//	
//	switch(flag)
//	{
//		case 0:
//				NVIC_InitStructure.NVIC_IRQChannel = SENSOR_IRQn;
//				NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);
//				NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
//				NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
//				NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
//	
//		break;
//		case 1:
//				NVIC_InitStructure.NVIC_IRQChannel = SENSOR_IRQn;
//				NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);
//				NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
//				NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
//				NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;

//		break;
//	}

//	NVIC_Init(&NVIC_InitStructure);

//}


void SENSOR_NVIC_Enable(void)
{
		printf("SENSOR_NVIC_Enable is ok \r\n");
	NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);	
	NVIC_InitStructure.NVIC_IRQChannel = SENSOR_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	
}

void SENSOR_NVIC_Disenable(void)
{
       NVIC_InitTypeDef NVIC_InitStructure;
	NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);	
	NVIC_InitStructure.NVIC_IRQChannel = SENSOR_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_Init(&NVIC_InitStructure);	
}

//Retarget Printf
//int SER_PutChar (int ch)
//{
//	while(!UART_IsTXEmpty(UART0));
//	UART_SendData(UART0, (uint8_t) ch);
//	
//	return ch;
//}


#if 0
void OpenSensor(void)
{
    flash_write_witherase(SENSOR_TRIGGER_ADDR, SENSOR_TRIGGER_ON, sizeof(SENSOR_TRIGGER_ON));
    if(CheckTriggerStatus() == 0)
    {
        SENSOR_Configuration();
        SENSOR_NVIC_Enable();
    }
}

void CloseSensor(void)
{
    eraseFlashPage(SENSOR_TRIGGER_ADDR);
    SENSOR_Close();
}

void ClrSensorStatus(void)
{
    Trigger_ClearStaus();
    s_ClearTriggerFlag();
}

unsigned char s_getkey(int port)
{
    int iret;
    unsigned char ch;
    
        while(1)
        {
            iret=PortRecv(port,&ch, 10);
           // printf("iret = %d\r\n", iret);
            if(!iret)
            {
               // printf("------------\r\n");
                return ch;
            }
        }
}


void test_sensor(void)
{
    unsigned char ch;
    uint32_t status;
    int ret;

    while(1)
    {
        printf("1-open sensor          2-close sensor\r\n");
        printf("3-clear sensor status    4-get sensor status\r\n");
        ch=s_getkey(DEBUG_COM);
        printf("ch=%c\r\n", ch);
        switch(ch)
        {
             case '1':
                OpenSensor();
                printf("open sensor OK\r\n");
                break;
             case '2':
                CloseSensor();
                printf("close sensor OK\r\n");
                break;
              case '3':
                ClrSensorStatus();
                printf("clear sensor status\r\n");
                break;
              case '4':
                ret = s_ReadTriggerRecord(&status);
                if(ret == 0)
                {
                    printf("get sensor status:0x%08x\r\n", status);
                }
                else
                {
                    printf("No Sensor Detected\r\n");
                }
                break;
        }
    }
}

#endif

#endif

#endif

