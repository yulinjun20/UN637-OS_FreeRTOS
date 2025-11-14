#include <stdio.h>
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


#if MUTEX
  extern SemaphoreHandle_t   LCDMutex;
  extern volatile uchar g_freertosRun_Flag;
#endif

static unsigned short gs_abyDisplayData[LCD_HIGH][LCD_WIDTH] = {0};
static unsigned short gs_abyCurrentData[LCD_HIGH][LCD_WIDTH] = {0};

extern uint8_t DispLogoFlag;

long g_LcdFontColor = DEFAULT_COLOR;
long g_LcdLineColor = LINE_COLOR;
long g_LcdBackgroundColor = BACKGROUND_COLOR;


uint16_t g_byStartX = 0;
uint16_t g_byStartY = 0;


void s_LcdFlush(void);

bool LcdBusy(void)
{
    return FALSE;
}

void LCD_Clear(uint16_t Color)
{
  uint32_t i;
  uint32_t t;
  Lcd_SetBox(0, 0, LCD_WIDTH, LCD_HIGH);
  t = LCD_WIDTH * LCD_HIGH;

  for (i = 0; i < t; i++)
  {
    LCD_WriteOneDot_2(Color);
  }
}

void s_LcdCls(unsigned short ClearDispcolor)
{
	int i, j;
	if(ClearDispcolor == NULL)
	{
		ClearDispcolor = 0xffff;
	}

	for (i = 0; i < LCD_WIDTH; i++)
	{
		for (j = 0; j < LCD_HIGH; j++)
		{
			gs_abyDisplayData[j][i] = ClearDispcolor;  //20 *320
		}
	}
	s_LcdFlush();
	g_byStartY = 0;
	g_byStartX = 0;
}

void s_LcdFlush(void)
{
	uint32_t i = 0, line = 0, byFlag = 0;

	//printf("s_LceFlush\r\n");
#if MUTEX
	if (g_freertosRun_Flag)
	{
		xSemaphoreTake(LCDMutex, portMAX_DELAY);
	}
#endif
	if(DispLogoFlag != 1)
	{
		for (line = 0;line < LCD_HIGH; line++)
		{
			for (i = 0;i < LCD_WIDTH; i++)                         
			{
				if (gs_abyDisplayData[line][i] != gs_abyCurrentData[line][i])
				{
					if (0 == byFlag)
					{
						Lcd_Setxy(i, line);
						LCD_A0_PIN_HIGH; 
						LCD_SPI_CS_PIN_LOW;
					}

					LCD_WriteOneDot(gs_abyDisplayData[line][i]);
					gs_abyCurrentData[line][i] = gs_abyDisplayData[line][i];
					if (0 == byFlag)
					{
						LCD_SPI_CS_PIN_HIGH;
					}
					byFlag = 1;
				}
				else
				{
					byFlag = 0;
				}
			}
			byFlag = 0;
		}	
	}
	else
	{
		Lcd_SetBox(0, 0, LCD_WIDTH, LCD_HIGH);

		LCD_A0_PIN_HIGH;
		LCD_SPI_CS_PIN_LOW;

		for (line = 0; line < LCD_HIGH; line++)
		{
			for (i = 0; i < LCD_WIDTH; i++)
			{
				LCD_WriteOneDot(gs_abyDisplayData[line][i]);
				gs_abyCurrentData[line][i] = gs_abyDisplayData[line][i];
			}
		}
		LCD_SPI_CS_PIN_HIGH;//LCD_CS_High();
	}
		
#if MUTEX

	if (g_freertosRun_Flag)
	{
		xSemaphoreGive( LCDMutex );
	}

#endif
//	LcdNoFlushFlag = 0;
}

void s_LcdFlushWithHighWidth(int x, int y, int width, int high)
{
	uint32_t i, line,byFlag = 0;

#if MUTEX

	if (g_freertosRun_Flag)
	{
	    xSemaphoreTake(LCDMutex, portMAX_DELAY);
	}

#endif
	if(DispLogoFlag != 1)
	{
	    Lcd_SetBox(x, y, x + width, y + high);//=========
		for (line = 0;line < high; line++)
		{
			for (i = 0;i < width; i++)                         
			{
				if (gs_abyDisplayData[line + y][i + x] != gs_abyCurrentData[line + y][i + x])
				{
					if (0 == byFlag)
					{
						Lcd_Setxy(i + x, line + y);	
						//Lcd_SetBox(x, y, x + width, y + high);
						LCD_A0_PIN_HIGH;
						LCD_SPI_CS_PIN_LOW;
					}
					LCD_WriteOneDot(gs_abyDisplayData[line + y][i + x]);
					gs_abyCurrentData[line + y][i + x] = gs_abyDisplayData[line + y][i + x];
					if (0 == byFlag)
					{
						LCD_SPI_CS_PIN_HIGH;
					}
					byFlag = 1;
				}
				else
				{
				byFlag = 0;
				}
			}
			byFlag = 0;
		}	
	}
	else
	{
		Lcd_SetBox(x, y, width, high);

		LCD_A0_PIN_HIGH;
		LCD_SPI_CS_PIN_LOW;


		for (line = 0; line < high; line++)
		{
			for (i = 0; i < width; i++)
			{
				LCD_WriteOneDot(gs_abyDisplayData[line + y][i + x]);
				gs_abyCurrentData[line + y][i + x] = gs_abyDisplayData[line + y][i + x];
			}
		}
		LCD_SPI_CS_PIN_HIGH;
	}
	
#if MUTEX

	if (g_freertosRun_Flag)
	{
		xSemaphoreGive( LCDMutex );
	}

#endif
	//LcdNoFlushFlag = 0;
}

void Lcd_DispLogo(uint16_t x, uint16_t y, unsigned  char* color)
{
	uint32_t i, j,line;
	uint16_t temp;

	uint16_t width;
	uint16_t height;
	uint16_t* p;

	p = (uint16_t*)(color + 0);
	width = *(p + 1); //color[3] * 256 + color[2];
	height = *(p + 2); //color[5] * 256 + color[4];
//	printf("width=%d, height=%d\r\n", width, height);
	
	j = width * height;

	if((width > 310) && (width < 320) && (height > 90) && (height < 110))
	{
		x = 0;
		y = 50;
	}
#if MUTEX

	if (g_freertosRun_Flag)
	{
		xSemaphoreTake(LCDMutex, portMAX_DELAY);
	}

#endif
	Lcd_SetBox(x, y, width, height);
//printf("x=%d, y=%d, w=%d, h=%d\r\n", x, y, width, height);
	p = (uint16_t *)(color + 8);
//printf("0000\r\n");

	for (line = 0; line < height; line++)
	{
		for (i = 0; i < width; i++)
		{
			//temp = color[8 + i * 2] << 8 & 0xFF00;
			//temp += color[8 + i * 2 + 1];
			temp = *p++;
			LCD_WriteOneDot_2(temp);	
		}
	}
	
#if MUTEX

	if (g_freertosRun_Flag)
	{
		xSemaphoreGive( LCDMutex );
	}

#endif
}

void LcdDraw(uint16_t xStart, uint16_t yStart, uint16_t xEnd, uint16_t yEnd, uint16_t *color)
{
	int i,j;
	uint16_t *pData;

	if(color == NULL)
	{
		return;
	}

	Lcd_Write_Cmd(0x2a);
	Lcd_Write_Data(xStart >> 8);
	Lcd_Write_Data(xStart);
	Lcd_Write_Data(xEnd >> 8);
	Lcd_Write_Data(xEnd & 0xff);

	Lcd_Write_Cmd(0x2b);
	Lcd_Write_Data(yStart >> 8);
	Lcd_Write_Data(yStart);
	Lcd_Write_Data(yEnd >> 8);
	Lcd_Write_Data(yEnd & 0xff);

	Lcd_Write_Cmd(0x2c);

	pData = color;

	for(j = yStart; j <= yEnd; j++)
	{
		for(i = xStart; i <= xEnd; i++)
		{
			LCD_WriteOneDot_2(*pData);
			pData++;
		}
	}
}

void s_LcdDrawFullBoxColor(int x1, int y1, int x2, int y2, ushort color)
{
	int i, j, end;

	end = x2;

	if (x2 >= LCD_WIDTH_END)
	{
		end = LCD_WIDTH_END;
	}

	for (j = y1; j < y2; j++)
	{
		for (i = x1; i <= end; i++)
		{
			if (0 == color)
			{
				gs_abyDisplayData[j][i] = g_LcdLineColor;
			}
			else
			{
				gs_abyDisplayData[j][i] = color;
			}
		}
	}

	s_LcdFlushWithHighWidth(x1, y1, x2 - x1, y2 - y1);
}



