#include <stdio.h>
#include <string.h>
#include "mhscpu.h"
#include "mhscpu_timer.h"
#include "mhscpu_trng.h"

#include "mhscpu_rtc.h"

#include "mhscpu_wdt.h"
#include "user.h"

#define UARTPRINF_DEBUG

extern unsigned char gucDownLoadType;

unsigned char s_getkey(int port)
{
#ifdef UARTPRINF_DEBUG
    int iret;
    unsigned char ch;
    if((port == 0) || (port == 1))
    {
        while(1)
        {
            iret=PortRecv(port,&ch, 10);
            if(!iret)
            {
               // printf("------------\r\n");
                return ch;
            }
        }
    }
    else
    {
        while(1)
        {
//            iret=UsbPortRecv(&ch, 10);
            if(!iret)
            {
                return ch;
            }
        }
    }
#else
    return '0';
#endif
}

void WaitingFixedKeyPressed(uint8_t key)
{
    uint8_t ch;
	
    while(1)
    {
       ch = s_getkey(0);
	   if(ch == key)
	   {
	       printf("key %c pressed\r\n", ch);
           break;
	   }
	   else
	   {
           if(ch == 'R')
		   {
			   SYSCTRL_SoftReset();
		   }
	   }
	}
}



void TestAll(void)
{
    unsigned char ch;

    printf("VOS TEST ALL FUNCTION!\r\n");
    while(1)
    {
        printf("\r\n");
        printf("=====================================\r\n");
//        printf("   1-Test LCD         2-Test MCR     \r\n");
        printf("   3-Test File        4-Test BEEP    \r\n");
        printf("   5-Test timer       6-Test COM     \r\n");
        printf("   7-Test RTC         8-Test ICC     \r\n");
        printf("   9-Test KB          0-Test swi     \r\n");
        printf("   R-Test RSA         D-Test Rnd     \r\n");
        printf("   C-Test count       B-Test Battery \r\n");
        printf("   S-Test BASE        K-Test BPK     \r\n");
        printf("   P-Test Picc        Q-Test Printer \r\n");
        printf("   F-Test Internal Flash             \r\n");
        printf("   G-Test GPRS        U-Test USB     \r\n");
        printf("   T-Test DUKPT                      \r\n");
        printf("=====================================\r\n");
        ch=s_getkey(MY_DEBUG_COM);
        printf("TEST ALL ch = %02x\r\n", ch);
        switch(ch)
        {
            case '1':
//                lcd_test();
			//	TestFileAreaFlash();
            break;
            case '2':
//                test_mcr();
                break;
            case '3':
//                TestFile();
//                TestFilesystem();
                break;
            case '4':
//                TestBeep();
                break;
            case '8':
 //               TestIcc();
                break;
            case '9':
 //               KbTest();
                break;
            case 'Q':
            case 'q':
//                TestPrn();
                break;
            case 'd':
            case 'D':
              //  gucDownLoadType = 1;
//                DownloadApp(1, 0);
                break;
            case 'u':
            case 'U':
 //               Test_USB();
                break;
            case 'p':
            case 'P':
 //               TestPicc();
                break;
            case 's':
            case 'S':
               // BCRTest();
                break;
        }
    }
}

