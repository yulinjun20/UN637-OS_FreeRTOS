#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if  (BEEP_ENABLE == 1)

#include "hardware.h"
#include "Beep.h"


void BEEP_Init(void)
{
	GPIO_InitTypeDef  GPIO_InitStruct;
	GPIO_InitStruct.GPIO_Pin = BEEP_CONTROL_GPIO_PIN;
	GPIO_InitStruct.GPIO_Mode = GPIO_Mode_Out_PP;
	GPIO_InitStruct.GPIO_Remap = GPIO_Remap_1;
	GPIO_Init(BEEP_CONTROL_GPIO, &GPIO_InitStruct);
	
	BEEP_CONTROL_PIN_LOW;
}

void Lib_Beef(unsigned long int tone ,unsigned long int mdelay)
{
	static unsigned long int feq[16] = { 800, 750, 700, 650, 600, 550, 500, 480, 
		450, 420, 400, 380, 350, 330, 300, 280 };

	unsigned long int i;
	unsigned long int udelay;

  	BEEP_Init();

	udelay = mdelay * 1000;
	i =  udelay/((feq[tone%16])*2);
	i++;
	
	while (i--)
	{
		BEEP_CONTROL_PIN_HIGH;//GPIO_SetBits(BEEP_GPIO,BEEP_GOIO_PIN);
		delay_us(feq[tone % 16]);
		BEEP_CONTROL_PIN_LOW;//GPIO_ResetBits(BEEP_GPIO, BEEP_GOIO_PIN);
		delay_us(feq[tone % 16]);
	}
}

#if (BEEP_PWM_ENABLE == 1)
int Pwm_BeepOff(void)
{
    BEEP_PWM_PortOff();
    BEEP_Init();
}

int Pwm_BeepOn(int tone)
{
    BEEP_PWM_PortInit(tone*300);
    BEEP_PWM_PortOn();
}

int Pwm_Beep()
{
       BEEP_PWM_PortInit(1000);
       BEEP_PWM_PortOn();
	
	s_SetBeepTimerEvent(Pwm_BeepOff,7000*10);
	return 0;
}

void Pwm_Beef(unsigned long int tone ,unsigned long int mdelay)
{	
	Pwm_BeepOn(tone+1);
	s_SetBeepTimerEvent(Pwm_BeepOff,mdelay*1000);
}
#endif

void Lib_Beep(void)
{
#if (BEEP_PWM_ENABLE == 1)
	Pwm_Beef(5,200);
#else
	Lib_Beef(6, 70);
#endif
}

void Dll_SysBeef(unsigned long int tone ,unsigned long int mdelay)
{
#if (BEEP_PWM_ENABLE == 1)
        Pwm_Beef(tone, mdelay);
#else
        Lib_Beef(tone, mdelay);
#endif

}


void Beep_Test()
{
    int i  =  0 ;
    while (i < 8)
    {
        Lib_Beef(2 * i, 100);
        delay_ms(50);
        i++;
    }
}

int TestBeep(void)
{ 
    int i;
    Lib_Beep();
    delay_ms(500);
    Lib_Beep();
    delay_ms(500);
    Lib_Beep();
    printf("Test Beef()\r\n");
    for(i=0;i<8;i++)
	{ 
	    printf("Test Beef(%d)\r\n",i);
        Lib_Beef((uint8_t)i,100); 
	} 

    delay_ms(1000);
    Lib_Beep();
    delay_ms(500);
    Lib_Beep();
    delay_ms(500);
    Lib_Beep();
    printf("Test Beef()\r\n");
    for(i=0;i<15;i++)
	{ 
	    printf("Test Beef(%d)\r\n",i);
//        Pwm_Beef((uint8_t)i,100); 
        delay_ms(300);
	} 
    return 0;
}

#endif
#endif

