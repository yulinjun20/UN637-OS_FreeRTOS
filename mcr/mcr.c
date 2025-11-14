#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (MSR_ENABLE == 1)

#include "mhscpu.h"
#include "user.h"
#include "mcr.h"

//#define printf  


#include "mhscpu_msr.h"
#include "stdlib.h"
#include "string.h"

int g_McrOpen = 0;
track_data tdata[MAX_TRACK_NUM];

static unsigned char gucSwipedCardFlag = 0;



int s_McrInit(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;	

    NVIC_InitStructure.NVIC_IRQChannel = MSR_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    set_wakeup_status(HARD_WAKEUP_WITHOUT_SLEEP);
    init_dpu();

    sc_sleep();
	msr_powerdown();
}

void MSR_Irq_Disable(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;

    NVIC_InitStructure.NVIC_IRQChannel = MSR_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;//1;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;//1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
    NVIC_Init(&NVIC_InitStructure);
    clear_dpu_int();	//清中断
}


int Dll_McrCheck()
{
    if(gucSwipedCardFlag == 1)
    {
         return 0;
    }
    else if(gucSwipedCardFlag == 2)
    {
         return 2;
    }

    return 1;
}

int Dll_McrOpen()
{
    msr_powerup();
    delay_ms(150);
    reset_adc();
    g_McrOpen = 1;
    return 0;
}

int Dll_McrClose()
{
    msr_powerdown();
    g_McrOpen = 0;
    gucSwipedCardFlag = 0;
    tdata[0].len = tdata[1].len = tdata[2].len = 0;
    memset(tdata[0].buf, 0, 128);
    memset(tdata[1].buf, 0, 128);
    memset(tdata[2].buf, 0, 128);
    return 0;
}

int Dll_McrReset()
{
    gucSwipedCardFlag = 0;
    tdata[0].len = tdata[1].len = tdata[2].len = 0;
    memset(tdata[0].buf, 0, 128);
    memset(tdata[1].buf, 0, 128);
    memset(tdata[2].buf, 0, 128);
    return 0;
}

int Dll_McrRead(unsigned char *track1,unsigned char *track2,unsigned char *track3)
{
    int iret;
    iret = 0;
    if((tdata[0].len > 2) && track1 != NULL)
    {
         memcpy(track1, &tdata[0].buf[0 + 1], tdata[0].len - 2);
		 iret |= 0x01;
	}

	if((tdata[1].len > 2) && track2 != NULL)
    {
         memcpy(track2, &tdata[1].buf[0 + 1], tdata[1].len - 2);
		 iret |= 0x02;
	}

	if((tdata[2].len > 2) && track3 != NULL)
    {
         memcpy(track3, &tdata[2].buf[0 + 1], tdata[2].len - 2);
		 iret |= 0x04;
	}
    gucSwipedCardFlag = 0;
	memset(&tdata[0], 0, sizeof(track_data));
	memset(&tdata[1], 0, sizeof(track_data));
	memset(&tdata[2], 0, sizeof(track_data));
	return iret;
}

int Dll_McrVersion(unsigned char *version,int *len)
{
    uint32_t ver;

    ver = msr_get_version();
    version[0] = (ver >> 24) & 0xff;
    version[1] = (ver >> 16) & 0xff;
    version[2] = (ver >> 8) & 0xff;
    version[3] = (ver >> 0) & 0xff;
    *len = 4;
    return 0;
}

int cnts = 0;

void test_mcr(void)
{
     printf("mcr open\r\n");
     Dll_McrOpen();
		printf("mcr open OK\r\n");
     while(1) 
     {
		//	track_data tdata[MAX_TRACK_NUM];
			int ret;
			int i, j;
			unsigned char track1[128];
			unsigned char track2[128];
			unsigned char track3[128];
			uint8_t cfmt, tflag;
		//  msr_powerup();
			// printf("Dll_McrCheck=%d\r\n",Dll_McrCheck());
		delay_ms(50);
			if(Dll_McrCheck())
			{
				//printf("gucSwipedCardFlag = %d\r\n", gucSwipedCardFlag);
			   continue;
			}

            printf("\r\nDetect swiping card,Times: %d \r\n", ++cnts);
			//MSR_IRQHandler();
			cfmt = tflag = 0;
			//ret = get_decode_data(tdata, TRACK_SELECT_1 | TRACK_SELECT_2 | TRACK_SELECT_3, &cfmt, &tflag);
			//printf("T1 = %d, T2 = %d, T3 = %d\ttflag = %02X\r\n", (int)tdata[0].len, (int)tdata[1].len, (int)tdata[2].len, (int)tflag);

			memset(track1, 0, sizeof(track1));
			memset(track2, 0, sizeof(track2));
			memset(track3, 0, sizeof(track3));
		  ret = Dll_McrRead(track1,track2,track3);
			if (ret & 0x01)		
			{
				printf("track1:%s\r\n",track1);
			}

			if (ret & 0x02)		
			{
				printf("track2:%s\r\n",track2);
			}

			if (ret & 0x04)		
			{
				printf("track3:%s\r\n",track3);
			}
			
            break;
		//	msr_powerdown();
	 }

	 Dll_McrClose();
}


void MSR_IRQHandler(void)
{
	
	int ret;
	int i, j;

	uint8_t cfmt, tflag;
//	printf("---\r\n");
	
	{
		switch (detect_swiping_card())
		{
		case DETECT_SWIPING_CARD:
			{
				//printf("\r\nDetect swiping card,Times: %d \n", ++cnts);
				cfmt = tflag = 0;
				ret = get_decode_data(tdata, TRACK_SELECT_1 | TRACK_SELECT_2 | TRACK_SELECT_3, &cfmt, &tflag);
				printf("T1 = %d, T2 = %d, T3 = %d\ttflag = %02X\n", (int)tdata[0].len, (int)tdata[1].len, (int)tdata[2].len, (int)tflag);
				 
				if (ret == SUCCESS)		
				{
				   gucSwipedCardFlag = 1;
					/*
					for (i = 0; i < MAX_TRACK_NUM; i++)
					{
						if (tdata[i].len)
						{
							printf("T%d decode data:\n", (int)(i+1));
							for (j = 0; j < tdata[i].len; j++)
							{
								putchar(tdata[i].buf[j]);
							}
							printf("\n");
						}
					}*/
					
				}
				else
				{
					gucSwipedCardFlag = 2;
				}
			}
			break;
			
		case DETECT_HARD_WAKEUP:
			clear_dpu_int();	//清中断
			sc_sleep();	
			break;
			
		case DETECT_NO_SWIPING_CARD:
		default:
			clear_dpu_int();
			break;
		}
	}
	
}


#endif

#endif


