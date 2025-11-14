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

void Lcd_Write_Cmd(uint8_t cmd)
{
  LCD_A0_Low();
  LCD_CS_Low();
  LCD_spi_write_byte(cmd);
  LCD_CS_High();
}

void Lcd_Write_Data(uint16_t data)
{
  LCD_A0_PIN_HIGH; // LCD_A0_High();
  LCD_SPI_CS_PIN_LOW;//LCD_CS_Low();
  LCD_spi_write_byte(data);
  LCD_SPI_CS_PIN_HIGH;//LCD_CS_High();
}

void Lcd_SetBox(uint16_t xStart, uint16_t yStart, uint16_t xlong, uint16_t ylong)
{
  uint16_t xEnd = 0, yEnd = 0;
  xEnd = xStart + xlong - 1;
  yEnd = yStart + ylong - 1;

  Lcd_Write_Cmd(0x2a);
  Lcd_Write_Data(xStart >> 8);
  Lcd_Write_Data(xStart);
  Lcd_Write_Data(xEnd >> 8);
  Lcd_Write_Data(xEnd);
	
  Lcd_Write_Cmd(0x2b);
  Lcd_Write_Data(yStart >> 8);
  Lcd_Write_Data(yStart);
  Lcd_Write_Data(yEnd >> 8);
  Lcd_Write_Data(yEnd);

  Lcd_Write_Cmd(0x2c);

}


void Lcd_Reset(void)
{
  LCD_RST_High();
  delay_ms(1);
  LCD_RST_Low();
  delay_ms(10);
  LCD_RST_High();
  delay_ms(120);
}

void s_LCD_Init(void)
{
	LCD_CS_ConfigOutput();
	LCD_RST_ConfigOutput();
	LCD_A0_ConfigOutput();
	LCD_spi_config();
	LCD_BL_ConfigOutput();
	LCD_BL_High();
	//LCD_BL_Low();

	//-----------------------------------ST7789V reset sequence------------------------------------//
	//Lcd_Reset();
	//---------------------------------------------------------------------------------------------------//
	Lcd_Write_Cmd(0x11);
	delay_ms(120);    //Delay 120ms
	//--------------------------------ST7789V Frame rate setting----------------------------------//
	Lcd_Write_Cmd(0xb2);
	Lcd_Write_Data(0x0c);
	Lcd_Write_Data(0x0c);
	Lcd_Write_Data(0x00);
	Lcd_Write_Data(0x33);
	Lcd_Write_Data(0x33);
	Lcd_Write_Cmd(0xb7);
	Lcd_Write_Data(0x35);

	Lcd_Write_Cmd(0x3A);
	Lcd_Write_Data(0x05);

	Lcd_Write_Cmd(0x36);
	Lcd_Write_Data(0x60); //a0��������00:������60����������
	//---------------------------------ST7789V Power setting--------------------------------------//
	Lcd_Write_Cmd(0xbb);
	Lcd_Write_Data(0x2b);
	Lcd_Write_Cmd(0xc0);
	Lcd_Write_Data(0x2c);
	Lcd_Write_Cmd(0xc2);
	Lcd_Write_Data(0x01);
	Lcd_Write_Cmd(0xc3);
	Lcd_Write_Data(0x17);
	Lcd_Write_Cmd(0xc4);
	Lcd_Write_Data(0x20);
	Lcd_Write_Cmd(0xc6);
	Lcd_Write_Data(0x0f);
	Lcd_Write_Cmd(0xca);
	Lcd_Write_Data(0x0f);
	Lcd_Write_Cmd(0xc8);
	Lcd_Write_Data(0x08);
	Lcd_Write_Cmd(0x55);
	Lcd_Write_Data(0x90);
	Lcd_Write_Cmd(0xd0);
	Lcd_Write_Data(0xa4);
	Lcd_Write_Data(0xa1);
	//--------------------------------ST7789V gamma setting---------------------------------------//
	Lcd_Write_Cmd(0xe0);
	Lcd_Write_Data(0xf0);
	Lcd_Write_Data(0x00);
	Lcd_Write_Data(0x0a);
	Lcd_Write_Data(0x10);
	Lcd_Write_Data(0x12);
	Lcd_Write_Data(0x1b);
	Lcd_Write_Data(0x39);
	Lcd_Write_Data(0x44);
	Lcd_Write_Data(0x47);
	Lcd_Write_Data(0x28);
	Lcd_Write_Data(0x12);
	Lcd_Write_Data(0x10);
	Lcd_Write_Data(0x16);
	Lcd_Write_Data(0x1b);
	Lcd_Write_Cmd(0xe1);
	Lcd_Write_Data(0xf0);
	Lcd_Write_Data(0x00);
	Lcd_Write_Data(0x0a);
	Lcd_Write_Data(0x10);
	Lcd_Write_Data(0x11);
	Lcd_Write_Data(0x1a);
	Lcd_Write_Data(0x3b);
	Lcd_Write_Data(0x34);
	Lcd_Write_Data(0x4e);
	Lcd_Write_Data(0x3a);
	Lcd_Write_Data(0x17);
	Lcd_Write_Data(0x16);
	Lcd_Write_Data(0x21);
	Lcd_Write_Data(0x22);
	Lcd_Write_Cmd(0x29);
}



void Lcd_Setxy(uint16_t xStart, uint16_t yStart)
{
  Lcd_Write_Cmd(0x2a);
  Lcd_Write_Data(xStart >> 8);
  Lcd_Write_Data(xStart);

  Lcd_Write_Cmd(0x2b);
  Lcd_Write_Data(yStart >> 8);
  Lcd_Write_Data(yStart);

  Lcd_Write_Cmd(0x2c);
}



void LCD_WriteOneDot(uint16_t color)
{
	Lcd_Write_Data(color >> 8);
	Lcd_Write_Data(color);
}

void LCD_WriteOneDot_2(uint16_t color)
{
	Lcd_Write_Data(color >> 8);
	Lcd_Write_Data(color);
}

void LcdDrawDot(uint16_t xStart, uint16_t yStart, uint16_t color)
{
	Lcd_Write_Cmd(0x2a);
	Lcd_Write_Data(xStart >> 8);
	Lcd_Write_Data(xStart);
	Lcd_Write_Data(xStart >> 8);
	Lcd_Write_Data(xStart & 0xff);

	Lcd_Write_Cmd(0x2b);
	Lcd_Write_Data(yStart >> 8);
	Lcd_Write_Data(yStart);
	Lcd_Write_Data(yStart >> 8);
	Lcd_Write_Data(yStart & 0xff);

	Lcd_Write_Cmd(0x2c);

	LCD_WriteOneDot_2(color);
}

void LcdDispFlush(uint16_t xStart, uint16_t yStart, uint16_t xEnd, uint16_t yEnd, uint16_t *color)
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


