#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include "mhscpu.h"

#include "MyCustomConfig.h"

#include "mhscpu_timer.h"
#include "mhscpu_trng.h"

#include "mhscpu_rtc.h"
#include "mhscpu_wdt.h"
#include "user.h"
#include "string.h"

#include "hardware.h"
#include "lcd_driver.h"
#include "lcd.h"
#include "user.h"

#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"
#include "Semphr.h"

#include "lcd_print_fixed_width_font.h"

extern uint16_t g_byStartX;
extern uint16_t g_byStartY;

extern long g_LcdBackgroundColor;

void s_LcdDrawLogo(unsigned char *pDataBuffer, uint16_t color)
{
    uint16_t i, j, byHigh, byWidth, lineOffset, bitOffset, line, bit, byTemp;
	uint16_t backgroundcolor;


    backgroundcolor = g_LcdBackgroundColor;
    byWidth = pDataBuffer[0];
    byHigh = pDataBuffer[1];
    for (j=0; j<byHigh; j++)
    {
        if ((g_byStartY+j) > LCD_WIDTH_END)
        {
            return ;  
        }
        
       #if 1
       
  //     #else
        lineOffset = j/8;
        bitOffset = j%8;
        line = (g_byStartY+j)/8;
        bit = (g_byStartY+j)%8;
        for (i=0; i<byWidth; i++)
        {
            if ((g_byStartX+i) > LCD_WIDTH_END)
            {
                break;  
            }
            
            byTemp = pDataBuffer[2+lineOffset*byWidth+i]&(1<<bitOffset);

            if(0==byTemp)
            {
                   LcdDrawDot(g_byStartX+i, g_byStartY+j, backgroundcolor);
            }
            else
            {
                   LcdDrawDot(g_byStartX+i, g_byStartY+j, color);
            }            
        }
        #endif
    }
}

void s_InitDisplayBuffer(unsigned char *pbyBuff, unsigned char byCharSet, unsigned char byHeight)
{
    int i;
    if (0 == byCharSet)
    {
        switch (byHeight)
        {
        case 8:  // 6X8
            for (i=0; i<6; i+=2)
            {
                pbyBuff[i] = 0xaa;
            }
            for (i=1; i<6; i+=2)
            {
                pbyBuff[i] = 0x55;
            }
            return ;
        case 12:   // 6X12
            for (i=0; i<6; i+=2)
            {
                pbyBuff[i] = 0xaa;
                pbyBuff[i+6] = 0xaa;
            }
            for (i=1; i<6; i+=2)
            {
                pbyBuff[i] = 0x55;
                pbyBuff[i+6] = 0x55;
            }
            return;
        default:  // 8X16
            for (i=0; i<8; i+=2)
            {
                pbyBuff[i] = 0xaa;
                pbyBuff[i+8] = 0xaa;
            }
            for (i=1; i<8; i+=2)
            {
                pbyBuff[i] = 0x55;
                pbyBuff[i+8] = 0x55;
            }
            return;
        }
    }
    else
    {
        switch (byHeight)
        {
        case 12:  // 12X12
            for (i=0; i<12; i+=2)
            {
                pbyBuff[i] = 0xaa;
                pbyBuff[i+12] = 0xaa;
            }
            for (i=1; i<12; i+=2)
            {
                pbyBuff[i] = 0x55;
                pbyBuff[i+12] = 0x55;
            }
            break;
        default:  // 16X16
            for (i=0; i<16; i+=2)
            {
                pbyBuff[i] = 0xaa;
                pbyBuff[i+16] = 0xaa;
            }
            for (i=1; i<16; i+=2)
            {
                pbyBuff[i] = 0x55;
                pbyBuff[i+16] = 0x55;
            }
            break;
        }
    }
}

int s_GetBackupDotMatrix(const unsigned char *str, unsigned char byFontHeight, unsigned char *pbyCharDotMatrix)
{
	int i;
    switch (byFontHeight)
    {
    case 8:
        if ((str[0]<0x20) || (str[0]>=0x80))
        {
            memset(pbyCharDotMatrix, 0, 6);
        }
        else
        {
            for(i = 0; i < 6; i++)
            {
                pbyCharDotMatrix[i] =  Ch8ModAddr[(str[0]-0x20)*6+i];
            }
            //memcpy(pbyCharDotMatrix, &Ch8ModAddr[(str[0]-0x20)*6], 6);
        }
        return 0;
    case 16:
        if ((str[0]<0x20) || (str[0]>=0x80))
        {
            memset(pbyCharDotMatrix, 0, 16);
        }
        else
        {
            memcpy(pbyCharDotMatrix, &Ch16ModAddr[(str[0]-0x20)*16], 16);
        }
        return 0;
    case 24:
        if ((str[0]<0x20) || (str[0]>=0x80))
        {
            memset(pbyCharDotMatrix, 0, 36);
        }
        else
        {
            memcpy(pbyCharDotMatrix, &Fnt_asc12x24[(str[0]-0x20)*36], 36);
        }
        return 0;
    default:
        return 1;
    }
}

int GetCharDotMatrix(const unsigned char *str,unsigned char byCharSet, unsigned char byFontHeight,
					 unsigned char *pbyCharDotMatrix)
{
    if (0 == byCharSet)
    {
            return s_GetBackupDotMatrix(str, byFontHeight, pbyCharDotMatrix);
    }
    else
    {
      //     printf("str[0]:0x%02x 0x%02x\r\n", str[0], str[1]);
       //    return s_GetGB2312DotMatrix(str, byFontHeight, pbyCharDotMatrix);
    }

    return 1;
}

void s_LcdWrStr(unsigned char *str, unsigned char strLen, uint16_t color)
{
    unsigned char byFontHeight = 8;
    int i;
    int iRet;
    unsigned char strBuffer[40];
    unsigned char buffer[20];

    for (i=0; i<strLen; i++)
    {
        if (str[i] >= 0x80)
        {
            byFontHeight = 16;  
            break;
        }
    }

    i = 0;
    while (i < strLen)
    {
        if ((g_byStartX+6) > LCD_WIDTH)
        {
            g_byStartX = 0;
            g_byStartY += byFontHeight;
        }
        if ((g_byStartY+byFontHeight) > LCD_HIGH)
        {
            g_byStartX = 0;
            g_byStartY = 0;
        }
        if ((0x0a==str[i]) || (0x0d==str[i]))
        {
            g_byStartX = 0;
            g_byStartY += byFontHeight;
            i++;
            continue;
        }
        if ((str[i]<0x20) || (0x80==str[i]) || (0xff==str[i]))
        {
            memset(strBuffer, 0, sizeof(strBuffer));
            strBuffer[0] = 6;
            strBuffer[1] = byFontHeight;
            s_LcdDrawLogo(strBuffer, color);
            g_byStartX += 6;
            i++;
            continue;
        }
        memset(strBuffer, 0, sizeof(strBuffer));
        if (str[i] < 0x80)
        {
            if (16 == byFontHeight)
            {
                strBuffer[0] = 6;
                strBuffer[1] = 16;
                iRet = GetCharDotMatrix(&str[i], 0, 16, &strBuffer[8]);
            }
            else
            {
                strBuffer[0] = 6;
                strBuffer[1] = 8;
                iRet = GetCharDotMatrix(&str[i], 0, 8, &strBuffer[2]);
            }
            s_LcdDrawLogo(strBuffer, color);
            g_byStartX += 6;
            i++;
            continue;
        }
        else  // str[i]>0x80  && str[i]<0xff
        {
            if ((g_byStartX+16) > LCD_WIDTH)
            {
                g_byStartX = 0;
                g_byStartY += 16;
            }
            if ((g_byStartY+16) > LCD_HIGH)
            {
                g_byStartY = 0;
            }
            strBuffer[0] = 16;
            strBuffer[1] = 16;
            if ((str[i+1]<0x40) || (0x7f==str[i+1]) || (0xff==str[i+1]))
            {
                s_InitDisplayBuffer(&strBuffer[2], 1, 16);
                s_LcdDrawLogo(strBuffer, color);
                g_byStartX += 16;
                i += 2;
                continue;
            }

            //iRet = GetCharDotMatrix(&str[i], 1, 16, &strBuffer[2]);
            if (0 != iRet)
            {
                s_InitDisplayBuffer(&strBuffer[2], 1, 16);
            }
            s_LcdDrawLogo(strBuffer, color);
            g_byStartX += 16;
            i += 2;
            continue;
        }
    }
}


void s_LcdWrStrHeight16(unsigned char *str, unsigned char strLen, uint16_t color)
{
    int i;
    int iRet;
    uint8_t strBuffer[34];
    i = 0;
    while (i < strLen)
    {
        if ((g_byStartX+8) > LCD_WIDTH_END)
        {
            g_byStartX = 0;
            g_byStartY += 16;
        }
        if ((g_byStartY+16) > (LCD_HIGH_END - 16))
        {
            g_byStartX = 0;
            g_byStartY = 0;
        }
        if ((0x0a==str[i]) || (0x0d==str[i]))
        {
            g_byStartX = 0;
            g_byStartY += 16;
            i++;
            continue;
        }
        memset(strBuffer, 0, sizeof(strBuffer));
        if ((str[i]<0x20) || (0x80==str[i]) || (0xff==str[i]))
        {
            strBuffer[0] = 8;
            strBuffer[1] = 16;
            s_LcdDrawLogo(strBuffer, color);
            g_byStartX += 8;
            i++;
            continue;
        }
        if (str[i] < 0x80)
        {
            strBuffer[0] = 8;
            strBuffer[1] = 16;
            iRet = GetCharDotMatrix(&str[i], 0, 16, &strBuffer[2]);
            s_LcdDrawLogo(strBuffer, color);
            g_byStartX += 8;
            i++;
            continue;
        }
        else  // str[i]>0x80  && str[i]<0xff
        {
            if ((g_byStartX+16) > LCD_WIDTH_END)
            {
                g_byStartX = 0;
                g_byStartY += 16;
            }
            if ((g_byStartY+16) > (LCD_HIGH_END - 16))
            {
                g_byStartY = 0;
            }
            memset(strBuffer, 0, sizeof(strBuffer));
            strBuffer[0] = 16;
            strBuffer[1] = 16;
            if ((str[i+1]<0x40) || (0x7f==str[i+1]) || (0xff==str[i+1]))
            {
                s_InitDisplayBuffer(&strBuffer[2], 1, 16);
                s_LcdDrawLogo(strBuffer, color);
                g_byStartX += 16;
                i += 2;
                continue;
            }

            iRet = GetCharDotMatrix(&str[i], 1, 16, &strBuffer[2]);
            if (0 != iRet)
            {
                s_InitDisplayBuffer(&strBuffer[2], 1, 16);
            }
            s_LcdDrawLogo(strBuffer, color);
            g_byStartX += 16;
            i += 2;
            continue;
        }
    }
}

void s_LcdWrStrHeight24(unsigned char *str, unsigned char strLen, uint16_t color)
{
    int i;
    int iRet;
    uint8_t strBuffer[100];
    i = 0;
    while (i < strLen)
    {
        if ((g_byStartX+12) > LCD_WIDTH_END)
        {
            g_byStartX = 0;
            g_byStartY += 24;
        }
        if ((g_byStartY+24) > LCD_HIGH_END)
        {
            g_byStartX = 0;
            g_byStartY = 0;
        }
        if ((0x0a==str[i]) || (0x0d==str[i]))
        {
            g_byStartX = 0;
            g_byStartY += 24;
            i++;
            continue;
        }
        memset(strBuffer, 0, sizeof(strBuffer));
        if ((str[i]<0x20) || (0x80==str[i]) || (0xff==str[i]))
        {
            strBuffer[0] = 12;
            strBuffer[1] = 24;
            s_LcdDrawLogo(strBuffer, color);
            g_byStartX += 12;
            i++;
            continue;
        }
        if (str[i] < 0x80)
        {
            strBuffer[0] = 12;
            strBuffer[1] = 24;
            iRet = GetCharDotMatrix(&str[i], 0, 24, &strBuffer[2]);
            s_LcdDrawLogo(strBuffer, color);
            g_byStartX += 12;
            i++;
            continue;
        }
        else  // str[i]>0x80  && str[i]<0xff
        {
            if ((g_byStartX+12) > LCD_WIDTH_END)
            {
                g_byStartX = 0;
                g_byStartY += 24;
            }
            if ((g_byStartY+24) > LCD_HIGH_END)
            {
                g_byStartY = 0;
            }
            memset(strBuffer, 0, sizeof(strBuffer));
            strBuffer[0] = 24;//12;
            strBuffer[1] = 24;
            if ((str[i+1]<0x40) || (0x7f==str[i+1]) || (0xff==str[i+1]))
            {
                s_InitDisplayBuffer(&strBuffer[2], 1, 24);
                s_LcdDrawLogo(strBuffer, color);
                g_byStartX += 24;//12;
                i += 2;
                continue;
            }

            iRet = GetCharDotMatrix(&str[i], 1, 24, &strBuffer[2]);
            if (0 != iRet)
            {
                s_InitDisplayBuffer(&strBuffer[2], 1, 24);
            }
            s_LcdDrawLogo(strBuffer, color);
            g_byStartX += 24;//12;
            i += 2;
            continue;
        }
    }
}

void MyLcdPrintfxy(uint16_t x, uint16_t y, uint16_t color, uint8_t font_h,  char *fmt,...)
{
	uint16_t old_lcdX, old_lcdY;
	uint16_t charWidth, charHeight, xCursor;
	uint32_t len;// = strlen(string);
	va_list ap;
	int ret;
	char bufin[1024];
	char *string;
	va_start(ap, fmt);
	ret = myvsprintf(bufin,fmt, ap);
	va_end(ap);

	len = strlen(bufin);
	string = bufin;

	charHeight = font_h;//lv_font_get_line_height(font);

	old_lcdX = g_byStartX;
	old_lcdY = g_byStartY;

	g_byStartX = x;
	g_byStartY = y;

	if(charHeight == 8)
	{
		s_LcdWrStr(bufin, strlen((char*)bufin), color);
	}
	else if(charHeight == 16)
	{
		s_LcdWrStrHeight16(bufin, strlen((char*)bufin), color);
	}
	else
	{
		s_LcdWrStrHeight24(bufin, strlen((char*)bufin), color);
	}

	g_byStartX = old_lcdX;
	g_byStartY = old_lcdY;
}


void MyLcdPrintf( uint16_t color, uint8_t font_h,  char *fmt,...)
{
	int i;
	char bufin[1024];
	va_list varg;
	unsigned char byFontHeight;

	va_start(varg, fmt);
	myvsprintf(bufin,fmt, varg);
	va_end(varg);

	if(font_h == 16)
	{
		s_LcdWrStrHeight16(bufin, strlen((char*)bufin), color);
	}
	else
	{
		s_LcdWrStrHeight24(bufin, strlen((char*)bufin), color);
	}
}

void Lib_LcdGotoxy(uint16_t x, uint16_t y)
{
    if ((x > LCD_WIDTH_END) || (y > LCD_HIGH_END))
    {
        return;
    }
	
    g_byStartX = x;
    g_byStartY = y;
}

void MyLcdGetCurrentXY(uint16_t *x, uint16_t *y)
{
    if(x)
    {
        *x = g_byStartX;
    }

    if(y)
    {
        *y = g_byStartY;
    }
}


