#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (RTC_ENABLE == 1)

#include <string.h>
#include <stdio.h>
#include <time.h>

#include "mhscpu.h"
#include "mhscpu_rtc.h"

#include "rtc.h"

//#define printf

void RTC_Configuration(void)
{
	uint32_t i = 0xffff;
	while(i--);
	RTC_ResetCounter();		//rtc stop counting and counter cleared to 0
	RTC_SetRefRegister(20);
	printf("\nGET RTC RefRegister value: %d\n", RTC_GetRefRegister());
	RTC_SetAlarm(1);
	RTC_ITConfig(ENABLE);
	RTC_ClearITPendingBit();
}


void RTC_NVIC_Configuration(void)
{
	NVIC_InitTypeDef NVIC_InitStructure;
	
	//NVIC_SetVectorTable(NVIC_VectTab_RAM,0);
	NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);
	
	NVIC_InitStructure.NVIC_IRQChannel = RTC_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 7;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
}

int s_RtcInit()
{
	Dll_SysSetTime((unsigned char *)"\x22\x05\x16\x16\x13\x30");
	return 0;

}
void rtc_init(void)
{
    uint32_t i = 0xffff;
	while(i--);
	RTC_ResetCounter();		//rtc stop counting and counter cleared to 0
	RTC_SetRefRegister(20);
	printf("\r\nGET RTC RefRegister value: %d\r\n", RTC_GetRefRegister());
//	RTC_SetAlarm(1);
//	RTC_ITConfig(ENABLE);
//	RTC_ClearITPendingBit();
}


void RTC_IRQHandler(void)
{
	RTC_ResetCounter();
	printf("RTC_IRQHandler In\r\n");
	RTC_ClearITPendingBit();
	NVIC_ClearPendingIRQ(RTC_IRQn);
//	alarmFlag = 1;
}

int CheckBCD(unsigned char str)
{
    unsigned char ch;
    ch=str & 0x0f;
    if(ch>=0x0a) return TIME_FORMAT_ERR;
    ch=str & 0xf0;
    if(ch>=0xa0) return TIME_FORMAT_ERR;
    return 0;
}

int CheckTime(unsigned char *str)
{
    int ret=0;

    if(CheckBCD(str[0])) return TIME_YEAR_ERR;        
    if(CheckBCD(str[1])) return TIME_MONTH_ERR;        
    if(CheckBCD(str[2])) return TIME_DAY_ERR;          
    if(CheckBCD(str[3])) return TIME_HOUR_ERR;         
    if(CheckBCD(str[4])) return TIME_MINUTE_ERR;       
    if(CheckBCD(str[5])) return TIME_SECOND_ERR;       

    if(str[1]==0 || str[1]>0x12) return TIME_MONTH_ERR; 
    if(str[2]==0 || str[2]>0x31) return TIME_DAY_ERR;  
    if(str[3]>0x23) return TIME_HOUR_ERR;              
    if(str[4]>0x59) return TIME_MINUTE_ERR;           
    if(str[5]>0x59) return TIME_SECOND_ERR;           

    return ret;
}

time_t read_seconds(void)
{
    uint32_t ref;
	uint32_t sec;
    ref = RTC_GetRefRegister();
//    printf("ref:%d ",ref);
    sec = RTC_GetCounter();
//    printf("sec:%d  ",sec);
//    printf("ref+sec:%d\r\n",ref+sec);
    return (ref+sec);
}

int write_seconds(time_t seconds)
{
    uint32_t i = 0xffff;
	while(i--);
	RTC_ResetCounter();		//rtc stop counting and counter cleared to 0
	RTC_SetRefRegister((uint32_t)seconds);
	printf("GET RTC RefRegister value: %d\r\n", RTC_GetRefRegister());
       return 0;
}

int rtc_readRTCseconds()
{
	return read_seconds();
}


int Dll_SysSetTime(unsigned char *time)
{
	struct tm local;
	int year;
    int iRet,i;
	
	time_t rtc_count;
	int timedifference = 0;
	int timediff = 0;
	 

     iRet=CheckTime(time);
     if(iRet) return iRet;


	
	year=(time[0] >>4)*10+(time[0] & 0x0f);
	
	if(year<50) year+=2000;
   	 else year+=1900;
	
	local.tm_year = year - 1900;
	

    local.tm_mon=(time[1] >>4)*10+(time[1] & 0x0f)-1;
    local.tm_mday=(time[2] >>4)*10+(time[2] & 0x0f);
    local.tm_hour=(time[3] >>4)*10+(time[3] & 0x0f);
    local.tm_min=(time[4] >>4)*10+(time[4] & 0x0f);
    local.tm_sec=(time[5] >>4)*10+(time[5] & 0x0f);

	rtc_count = mktime(&local);
#if 0	
/*record the time difference between current time and the new time to be set*/
	timedifference = rtc_count-read_seconds();
	
	if(storage_readtimedifference(0) == 0xbb) timedifference += (storage_readtimedifference(4)*256+storage_readtimedifference(3))*65536 + storage_readtimedifference(2)*256 + storage_readtimedifference(1);
	if(storage_readtimedifference(0) == 0xee) timedifference -= (storage_readtimedifference(4)*256+storage_readtimedifference(3))*65536 + storage_readtimedifference(2)*256 + storage_readtimedifference(1);

	if(timedifference >= 0)  {storage_writetimedifference(0,0xbb);}
	else {storage_writetimedifference(0,0xee);}
	

	storage_writetimedifference(1,(unsigned char)ABS(timedifference)); 
	storage_writetimedifference(2,(unsigned char)(ABS(timedifference)>>8)); 
	storage_writetimedifference(3,(unsigned char)(ABS(timedifference)>>16)); 
	storage_writetimedifference(4,(unsigned char)(ABS(timedifference)>>24)); 
#endif	
	return write_seconds(rtc_count);
	
}
unsigned char AsciiToBcd(unsigned char ch)
{
	return ch/10*16+ch%10;
}

int Dll_SysGetTime(unsigned char *time)
{
	struct tm *local;
	time_t rtc_count;
	
	rtc_count = read_seconds();
     
	local = localtime(&rtc_count);
	
	if(local->tm_year<100)
		time[0] = AsciiToBcd(local->tm_year);
	else time[0]  = AsciiToBcd(local->tm_year-100);
	time[1] = AsciiToBcd(local->tm_mon+1);
	time[2] = AsciiToBcd(local->tm_mday);
	time[3] = AsciiToBcd(local->tm_hour);
	time[4] = AsciiToBcd(local->tm_min);
	time[5] = AsciiToBcd(local->tm_sec);
	if (local->tm_wday == 0) 
		time[6] = AsciiToBcd(7);
	else
		time[6] = AsciiToBcd(local->tm_wday);
	return 0;

}


int CaculateWeekDay(int y,int m, int d)
{
    int iWeek;
    int t1,t2,t3,t4,t5;
    
    if(m==1||m==2) 
    {
        m+=12;
        y--;
    }

    t1 = d+2*m;
    t2 = 3*(m+1)/5;
    t3 = y+y/4;
    t4 = y/100;
    t5 = y/400;
    
    iWeek = t1 + t2 + t3 - t4 + t5;
    iWeek = iWeek % 7;
    return iWeek;
 /*       
  // iWeek=(d+2*m+3*(m+1)/5+y+y/4-y/100+y/400)%7;
 
    switch(iWeek)
    {
        case 0:
        {
            printf("星期一\n"); 
        }
        break;

        case 1: 
        {
            printf("星期二\n"); 
        }
        break;

        case 2: 
        {
            printf("星期三\n"); 
        }
        break;

        case 3: 
        {
            printf("星期四\n"); 
        }
        break;

        case 4: 
        {
            printf("星期五\n"); 
        }
        break;

        case 5: 
        {
            printf("星期六\n");
        }
        break;

        case 6: 
        {
            printf("星期日\n"); 
        }
        break;
    }*/

}




void TestRtc()
{
	time_t time;
	struct tm *local;
    Dll_SysSetTime((unsigned char *)"\x22\x05\x13\x14\x56\x30");
    while(1)
    {
	time = read_seconds();

	printf("Time:%d\r\n",time);
	local = localtime(&time);

	
	printf("Local hour is: %d\r\n",local->tm_hour);
	printf("Local min is: %d\r\n",local->tm_min);
	printf("Local sec is: %d\r\n",local->tm_sec);
	printf("Local mon is: %d\r\n",local->tm_mon);
	printf("Local day is: %d\r\n",local->tm_mday);

	time = mktime(local);
	printf("Time:%d\r\n",time);
        delay_ms(1000);
    }
}

void test_rtc(void)
{
    uint32_t temp;
    mktime(NULL);
    while(1)
    {
        temp = RTC_GetCounter();
        printf("temp=%d\r\n",temp);
        delay_ms(1000);
    }
}


void Test_week(void)
{
    int year,mon,day;
    unsigned char ch;
    unsigned char cTime[7];

    year = 2000;
    mon = 1;
    day = 1;

   
    printf("week:%d\r\n", cTime[6]);
    while(1)
    {
        printf("year:%d mon:%d day:%d\r\n", year, mon, day);
        CaculateWeekDay(year, mon, day);

        while(PortCheck(0)) ;
        PortRecv( 0,&ch,10);
        PortReset(0);
        if(ch == 'y')
        {
             year--;
        }
        else if(ch == 'Y')
        {
              year++;
        }
        else if(ch == 'm')
        {
              if(mon > 1)
              {
                   mon--;
              }
        }
        else if(ch == 'M')
        {
              if(mon < 12)
              {
                   mon++;
              }
        }
        else if(ch == 'd')
        {
              if(day > 1)
              {
                   day--;
              }
        }
        else if(ch == 'D')
        {
              if(day < 31)
              {
                   day++;
              }
        }
    }
}

#endif

#endif

