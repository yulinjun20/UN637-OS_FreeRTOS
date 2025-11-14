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

#include "touch.h"

#include "lvgl.h"

TouchStatus_t  g_TouchStatus;

void TouchScreen_Init(void)
{
	lv_init();  
  
	lv_port_disp_init();
	lv_port_indev_init();
}

uint8_t g_ButtonStatus = 0;

void SetButtonPressStatus(uint8_t s)
{
     g_ButtonStatus = s;
}

uint8_t GetButtonPressStatus(void)
{
    return g_ButtonStatus;
}


void SetTouchPressedXY(uint8_t IsPressed, uint16_t x, uint16_t y)
{
	if(IsPressed)
	{
		SetButtonPressStatus(1);
		g_TouchStatus.x = x;
		g_TouchStatus.y = y;
	}
	else
	{
		SetButtonPressStatus(0);
	}
}

bool TouchIsPressed(void)
{
    if(GetButtonPressStatus())
    {
        return TRUE;
	}
    return 0;
}

//uint16_t 
unsigned short Touch_GetX(void)
{
    //return 0;
    return g_TouchStatus.x;
}

//uint16_t 
unsigned short Touch_GetY(void)
{
    //return 0;
    return g_TouchStatus.y;
}

