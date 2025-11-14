#include <stdio.h>
#include <string.h>
#include "mhscpu.h"
#include "mhscpu_exti.h"
#include "mhscpu_timer.h"
#include "hardware.h"

#ifndef MY_MH1903_CUSTOM_HARDWARE
void GPIO_Config(GPIO_TypeDef *GPIOx, uint16_t pin, uint8_t mode, uint8_t remap)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Pin = pin;
    GPIO_InitStruct.GPIO_Mode = mode;
    GPIO_InitStruct.GPIO_Remap = remap;
    GPIO_Init(GPIOx,&GPIO_InitStruct);
}

void GPIO_Config_2(GPIO_TypeDef *GPIOx, uint16_t pin, uint8_t mode, uint8_t remap)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Pin = pin;
    GPIO_InitStruct.GPIO_Mode = mode;
    GPIO_InitStruct.GPIO_Remap = remap;
    GPIO_Init_2(GPIOx,&GPIO_InitStruct);
}

//==================POWER Control======================
/*void VCC_EN_ConfigOutput(void)
{
    GPIO_Config(VCC_EN_GPIO, VCC_EN_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void VCC_EN_Enable(void)
{
    VCC_EN_PIN_HIGH;
}

void VCC_EN_Disable(void)
{
    VCC_EN_PIN_LOW;
}
*/

#if (POWER_KEY_ENABLE == 1)

void CHARGE_EN_ConfigOutput(void)
{
    GPIO_Config(CHARGE_EN_GPIO, CHARGE_EN_GPIO_PIN, GPIO_Mode_Out_PP, CHARGE_EN_GPIO_RAMAP);
	
printf("%s[%d]:\r\n",__FUNCTION__,__LINE__);
}

void CHARGE_EN_Enable(void)
{
		CHARGE_EN_PIN_LOW;
	
//printf("%s[%d]:\r\n",__FUNCTION__,__LINE__);
}

void CHARGE_EN_Disable(void)
{
     CHARGE_EN_PIN_HIGH;

//printf("%s[%d]:\r\n",__FUNCTION__,__LINE__);
}


void PWR_STATE_ConfigInput(void)
{
     GPIO_Config(PWR_STATE_GPIO, PWR_STATE_GPIO_PIN, GPIO_Mode_IPU, GPIO_Remap_1);
}

void PWR_STATE_IRQ_Enable(void)
{
    EXTI_LineConfig(PWR_STATE_EXTI_LINE, PWR_STATE_GPIO_PIN, EXTI_Trigger_Falling);
}

void PWR_STATE_IRQ_Disable(void)
{
    EXTI_LineConfig(PWR_STATE_EXTI_LINE, PWR_STATE_GPIO_PIN, EXTI_Trigger_Off);
}

void PWR_STATE_NVIC_Init(void)
{
     NVIC_InitTypeDef NVIC_InitStructure;

  //  NVIC_SetPriorityGrouping(PWR_STATE_NVIC_PRIORITY_GROUP);
    NVIC_InitStructure.NVIC_IRQChannel = PWR_STATE_EXTI_IRQ;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = PWR_STATE_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = PWR_STATE_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

uint8_t Get_PWR_STATE_Status(void)
{
    return GPIO_ReadInputDataBit(PWR_STATE_GPIO, PWR_STATE_GPIO_PIN);
}

int Clear_PWR_STATE_IRQ_Status(void)
{
	EXTI_ClearITPendingBit(PWR_STATE_EXTI_LINE);
       NVIC_ClearPendingIRQ(PWR_STATE_EXTI_IRQ);
	
	return 0;
}


void SYS_PWR_ConfigOutput(void)
{
    GPIO_Config(SYS_PWR_GPIO, SYS_PWR_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void SYS_PWR_Enable(void)
{
    SYS_PWR_PIN_HIGH;
}

void SYS_PWR_Disable(void)
{
    SYS_PWR_PIN_LOW;
}
#endif
//=====================BEEP PWM======================
#if (BEEP_PWM_ENABLE == 1)
void BEEP_PWM_PortInit(uint32_t f)
{
      PortG_PWMx_Init(BEEP_PWM_TIMER, f);
}

void BEEP_PWM_PortOn(void)
{
       PortG_PWM_On(BEEP_PWM_TIMER);
}

void BEEP_PWM_PortOff(void)
{
       PortG_PWM_Off(BEEP_PWM_TIMER);
    //   BEEP_Init();
}
#endif
//=====================PSAM PWM======================
/*void PSAM_PWM_PortInit(uint32_t f)
{
      PortG_PWMx_Init(PSAM_CLK_TIMER, f);
}

void PSAM_PWM_PortOn(void)
{
       PortG_PWM_On(PSAM_CLK_TIMER);
}

void PSAM_PWM_PortOff(void)
{
       PortG_PWM_Off(PSAM_CLK_TIMER);
}
*/
//====================CM_XCK_PWM=============================
/*void CM_XCK_PWM_PortInit(uint32_t f)
{
      PortA_PWMx_Init(CM_XCK_TIMER, f);
}

void CM_XCK_PWM_PortOn(void)
{
       PortA_PWM_On(CM_XCK_TIMER);
}

void CM_XCK_PWM_PortOff(void)
{
       PortA_PWM_Off(CM_XCK_TIMER);
}
*/
//====================RFID==========================
#if (RF_MODULE_ENABLE == 1)

void RF_INT_ConfigInput(void)
{
     GPIO_Config(RF_INT_GPIO, RF_INT_GPIO_PIN, GPIO_Mode_IPU, GPIO_Remap_1);
}

void RF_INT_ConfigOutput(void)
{
     GPIO_Config(RF_INT_GPIO, RF_INT_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void RF_INT_High(void)
{
    RF_INT_PIN_HIGH;
}

void RF_INT_Low(void)
{
    RF_INT_PIN_LOW;
}

void RF_INT_IRQ_Enable(void)
{
    EXTI_LineConfig(RF_INT_EXTI_LINE, RF_INT_GPIO_PIN, EXTI_Trigger_Rising);
    NVIC_EnableIRQ(RF_INT_EXTI_IRQ);
}

void RF_INT_IRQ_Disable(void)
{
    EXTI_LineConfig(RF_INT_EXTI_LINE, RF_INT_GPIO_PIN, EXTI_Trigger_Off);
    NVIC_DisableIRQ(RF_INT_EXTI_IRQ);
}

void RF_INT_ClrStatus(void)
{
     EXTI_ClearITPendingBit(RF_INT_EXTI_LINE);
}

void RF_INT_NVIC_Init(void)
{
     NVIC_InitTypeDef NVIC_InitStructure;

  //  NVIC_SetPriorityGrouping(PWR_STATE_NVIC_PRIORITY_GROUP);
    NVIC_InitStructure.NVIC_IRQChannel = RF_INT_EXTI_IRQ;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = RF_INT_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = RF_INT_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

uint8_t Get_RF_INT_Status(void)
{
    return GPIO_ReadInputDataBit(RF_INT_GPIO, RF_INT_GPIO_PIN);
}

void RF_INT_Config(void)
{
  //  GPIO_InitTypeDef GPIO_InitStruct;
  //  NVIC_InitTypeDef NVIC_InitStructure;

    RF_INT_ConfigInput();
    RF_INT_NVIC_Init();
    
    EXTI_ClearITPendingBit(RF_INT_EXTI_LINE);
    EXTI_LineConfig(RF_INT_EXTI_LINE, RF_INT_GPIO_PIN, EXTI_Trigger_Rising);
}


void RF_CS_ConfigOutput(void)
{
    GPIO_Config(RF_SPI_CS_GPIO, RF_SPI_CS_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void RF_CS_High(void)
{
     RF_SPI_CS_PIN_HIGH;
}

void RF_CS_Low(void)
{
     RF_SPI_CS_PIN_LOW;
}

void RF_RST_ConfigOutput(void)
{
    GPIO_Config(RF_RST_GPIO, RF_RST_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void RF_RST_High(void)
{
     RF_RST_PIN_HIGH;
}

void RF_RST_Low(void)
{
     RF_RST_PIN_LOW;
}
/*
void RF_Reset(void)
{
    RF_RST_PIN_LOW;
    delay_ms(10);
    RF_RST_PIN_HIGH;
    delay_ms(10);
}*/

void RF_PWREN_ConfigOutput(void)
{
#if defined(RF_PWREN_GPIO_PIN)
    GPIO_Config(RF_PWREN_GPIO, RF_PWREN_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
#endif
}

void RF_PWREN_High(void)
{
#if defined(RF_PWREN_GPIO_PIN)
     RF_PWREN_PIN_HIGH;
#endif
}

void RF_PWREN_Low(void)
{
#if defined(RF_PWREN_GPIO_PIN)
     RF_PWREN_PIN_LOW;
#endif
}

void RF_SpiConfig(void)
{
    SPI_InitTypeDef SPI_InitStructure;
    GPIO_PinRemapConfig(RF_SPI_CLK_GPIO, RF_SPI_CLK_GPIO_PIN, RF_SPI_CLK_GPIO_REMAP);
    GPIO_PinRemapConfig(RF_SPI_MOSI_GPIO, RF_SPI_MOSI_GPIO_PIN, RF_SPI_MOSI_GPIO_REMAP);
    GPIO_PinRemapConfig(RF_SPI_MISO_GPIO, RF_SPI_MISO_GPIO_PIN, RF_SPI_MISO_GPIO_REMAP);

    SPI_InitStructure.SPI_Direction = SPI_Direction_2Lines_FullDuplex;
    SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
    SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;

    SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
    SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;

    SPI_InitStructure.SPI_NSS = SPI_NSS_0;

    SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_8;//SPI_BaudRatePrescaler_16;
    SPI_InitStructure.SPI_RXFIFOFullThreshold = SPI_RXFIFOFullThreshold_1;
    SPI_InitStructure.SPI_TXFIFOEmptyThreshold = SPI_TXFIFOEmptyThreshold_0;

    SPI_Init(RF_SPI, &SPI_InitStructure);    
    SPI_Cmd(RF_SPI, ENABLE);
}

int RF_spi_write(unsigned char *data, unsigned int length)
{
	unsigned int							size;
	volatile unsigned char					*ptr = (unsigned char*)data;
    
    uint8_t state = 0;
    uint16_t u16_time_out_counter = 8000;
    size = length;
    while(size)
    {
        SPI_SendData(RF_SPI, *ptr);
        
        while((RESET == SPI_GetFlagStatus(RF_SPI, SPI_FLAG_RXNE)) && u16_time_out_counter)
        {
            u16_time_out_counter--;
        }
        
        if (!u16_time_out_counter)
        {
            state = 1;
            break;
        }
        
       SPI_ReceiveData(RF_SPI);
       ptr++;
	size--;
   }
	
    return state;
}

int RF_spi_read(unsigned char *data, unsigned int length)
{
	unsigned int							size;
	volatile unsigned char					*ptr = (unsigned char*)data;
       uint8_t state = 0;
       uint16_t u16_time_out_counter = 8000;
    
	size = length;
	while(size)
	{
            	  SPI_SendData(RF_SPI, 0xFF);
                
                while((RESET == SPI_GetFlagStatus(RF_SPI, SPI_FLAG_RXNE)) && u16_time_out_counter)
                {
                    u16_time_out_counter--;
                }
                
                if (!u16_time_out_counter)
                {
                    printf("spi_read_byte failed!\r\n");
                }
                
               *ptr = SPI_ReceiveData(RF_SPI);
		//*ptr = spi_read_byte();
		ptr++;
		size--;
	}
	return 0;
}


#endif
//========================LCD=========================
void LCD_CS_ConfigOutput(void)
{
    GPIO_Config(LCD_SPI_CS_GPIO, LCD_SPI_CS_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void LCD_CS_High(void)
{
     LCD_SPI_CS_PIN_HIGH;
}

void LCD_CS_Low(void)
{
     LCD_SPI_CS_PIN_LOW;
}

void LCD_RST_ConfigOutput(void)
{
    GPIO_Config(LCD_RST_GPIO, LCD_RST_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void LCD_RST_High(void)
{
     LCD_RST_PIN_HIGH;
}

void LCD_RST_Low(void)
{
     LCD_RST_PIN_LOW;
}

void LCD_A0_ConfigOutput(void)
{
    GPIO_Config(LCD_A0_GPIO, LCD_A0_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void LCD_A0_High(void)
{
    LCD_A0_PIN_HIGH;
}

void LCD_A0_Low(void)
{
    LCD_A0_PIN_LOW;
}

void LCD_BL_ConfigOutput(void)
{
    GPIO_Config(LCD_BL_GPIO, LCD_BL_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void LCD_BL_High(void)
{
    LCD_BL_PIN_HIGH;
}

void LCD_BL_Low(void)
{
    LCD_BL_PIN_LOW;
}

void BG_PWM_PortInit(uint32_t period)
{
  //PortG_PWMx_Init(BG_PWM_TIMER, f);
  BG_Init(10000, period);
}

void BG_PWM_PortOn(void)
{
  PortG_PWM_On(BG_PWM_TIMER);
}

void BG_PWM_PortOff(void)
{
  PortG_PWM_Off(BG_PWM_TIMER);
  LCD_BL_ConfigOutput();
}

int Pwm_BGOff(void)
{
  BG_PWM_PortOff();
}

int Pwm_BGOn(int peroid)
{
	if(peroid == 4)
	{
		Pwm_BGOff();
		LCD_BL_High();
	}
	else
	{
		BG_PWM_PortInit(peroid * 1000);
		BG_PWM_PortOn();
	}
  
  return 0;
}

void LCD_spi_config(void)
{
  /// Mode 0, Polling
  SPI_InitTypeDef SPI_InitStructure;
  
  SYSCTRL_APBPeriphClockCmd(SYSCTRL_APBPeriph_SPI0, ENABLE);
  SYSCTRL_APBPeriphResetCmd(SYSCTRL_APBPeriph_SPI0, ENABLE);

  GPIO_PinRemapConfig(LCD_SPI_CLK_GPIO, LCD_SPI_CLK_GPIO_PIN, LCD_SPI_CLK_GPIO_REMAP);
  GPIO_PinRemapConfig(LCD_SPI_MOSI_GPIO, LCD_SPI_MOSI_GPIO_PIN, LCD_SPI_MOSI_GPIO_REMAP);

  SPI_InitStructure.SPI_Direction = SPI_Direction_1Line_Tx;
  SPI_InitStructure.SPI_Mode = SPI_Mode_Master;
  SPI_InitStructure.SPI_DataSize = SPI_DataSize_8b;

  SPI_InitStructure.SPI_CPOL = SPI_CPOL_Low;
  SPI_InitStructure.SPI_CPHA = SPI_CPHA_1Edge;

  SPI_InitStructure.SPI_NSS = SPI_NSS_0;

  SPI_InitStructure.SPI_BaudRatePrescaler = SPI_BaudRatePrescaler_2;
  SPI_InitStructure.SPI_RXFIFOFullThreshold = SPI_RXFIFOFullThreshold_1;
  SPI_InitStructure.SPI_TXFIFOEmptyThreshold = SPI_TXFIFOEmptyThreshold_0;

  SPI_Init(LCD_SPI, &SPI_InitStructure);
  SPI_Cmd(LCD_SPI, ENABLE);
}

uint8_t LCD_spi_write_byte(uint16_t write_data)
{
  uint8_t state = 0;
  uint16_t u16_time_out_counter = 0;

  SPI_SendData(LCD_SPI, write_data);

  //sp减少超时时间，或者不判断等待
  while ((RESET == SPI_GetFlagStatus(LCD_SPI, SPI_FLAG_RXNE)) && u16_time_out_counter)
  {
    u16_time_out_counter--;
  }

  if (!u16_time_out_counter)
  {
    state = 1;
  }

  SPI_ReceiveData(LCD_SPI);

  return state;
}


//========================PSAM============================
/*void PSAM_VCC_ConfigOutput(void)
{
    GPIO_Config(PSAM_VCC_GPIO, PSAM_VCC_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void PSAM_RST1_ConfigOutput(void)
{
    GPIO_Config(PSAM_RST1_GPIO, PSAM_RST1_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void PSAM_IO_ConfigOutput(void)
{
    GPIO_Config_2(PSAM_IO_GPIO, PSAM_IO_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void PSAM_IO_ConfigInput(void)
{
    GPIO_Config_2(PSAM_IO_GPIO, PSAM_IO_GPIO_PIN, GPIO_Mode_IPU, GPIO_Remap_1);
}
*/
//=======================IC CARD=============================

#if (SCI0_VCC_SELECT_ENABLE == 1)  
void EN_5V_3V_ConfigOutput(void)
{
    GPIO_Config(EN_5V_3V_GPIO, EN_5V_3V_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void EN_1_8V_ConfigOutput(void)
{
    GPIO_Config(EN_1_8V_GPIO, EN_1_8V_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

uint8_t Get_VCC1_8_Level(void)
{
      return GPIO_ReadOutputDataBit(EN_1_8V_GPIO, EN_1_8V_GPIO_PIN);
}

uint8_t Get_VCC5V_3V_Level(void)
{
      return GPIO_ReadOutputDataBit(EN_5V_3V_GPIO, EN_5V_3V_GPIO_PIN);
}

void Icc_Vcc_Select(unsigned char mode)
{
    switch(mode)
    {
          case 1:
          {
                   EN_5V_3V_PIN_HIGH;
                   EN_1_8V_PIN_HIGH;
          }
          break;
          case 2:
          {
                   EN_5V_3V_PIN_LOW;
                   EN_1_8V_PIN_HIGH;
          }
          break;
          case 3:
          {
                   EN_5V_3V_PIN_HIGH;
                   EN_1_8V_PIN_LOW;
          }
          break;
          default:
            EN_5V_3V_PIN_LOW;
            EN_1_8V_PIN_LOW;
            break;
    }
}

#endif

#if (SENSOR_ENABLE == 1)
#ifdef SENSOR_NOTIFY_PIN_ON
void SensorNotify_Pin_ConfigOutput(void)
{
    GPIO_Config(SENSOR_NOTIFY_GPIO, SENSOR_NOTIFY_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}

void SensorNotify_Pin_Low(void)
{
    SENSOR_NOTIFY_PIN_LOW;
}

void SensorNotify_Pin_High(void)
{
    SENSOR_NOTIFY_PIN_HIGH;
}
#endif

#endif

//=======================PRINTER============================
//------------------------------PRN_STROBE-----------------------------
void PRN_STROBE_ConfigOutput(void)
{
    GPIO_Config(PRN_STROBE_GPIO, PRN_STROBE_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void PRN_STROBE_High(void)
{
    PRN_STROBE_PIN_HIGH;
}
void PRN_STROBE_Low(void)
{
    PRN_STROBE_PIN_LOW;
}
//---------------------------PRN_LAT-------------------------------------------
void PRN_LAT_ConfigOutput(void)
{
    GPIO_Config(PRN_LAT_GPIO, PRN_LAT_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void PRN_LAT_High(void)
{
    PRN_LAT_PIN_HIGH;
}
void PRN_LAT_Low(void)
{
    PRN_LAT_PIN_LOW;
}
//-------------------------PRN_MTA0-----------------------------------------
void PRN_MTA0_ConfigOutput(void)
{
    GPIO_Config(PRN_MTA0_GPIO, PRN_MTA0_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void PRN_MTA0_High(void)
{
    PRN_MTA0_PIN_HIGH;
}
void PRN_MTA0_Low(void)
{
    PRN_MTA0_PIN_LOW;
}
//-------------------------PRN_MTA1-----------------------------------------
void PRN_MTA1_ConfigOutput(void)
{
    GPIO_Config(PRN_MTA1_GPIO, PRN_MTA1_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void PRN_MTA1_High(void)
{
    PRN_MTA1_PIN_HIGH;
}
void PRN_MTA1_Low(void)
{
    PRN_MTA1_PIN_LOW;
}
//-------------------------PRN_MTB0-----------------------------------------
void PRN_MTB0_ConfigOutput(void)
{
    GPIO_Config(PRN_MTB0_GPIO, PRN_MTB0_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void PRN_MTB0_High(void)
{
    PRN_MTB0_PIN_HIGH;
}
void PRN_MTB0_Low(void)
{
    PRN_MTB0_PIN_LOW;
}
//-------------------------PRN_MTB1-----------------------------------------
void PRN_MTB1_ConfigOutput(void)
{
    GPIO_Config(PRN_MTB1_GPIO, PRN_MTB1_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void PRN_MTB1_High(void)
{
    PRN_MTB1_PIN_HIGH;
}
void PRN_MTB1_Low(void)
{
    PRN_MTB1_PIN_LOW;
}
//-------------------------PRN_PWR--------------------------------------------
void PRN_PWR_ConfigOutput(void)
{
    GPIO_Config(PRN_PWR_GPIO, PRN_PWR_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void PRN_PWR_High(void)
{
    PRN_PWR_PIN_HIGH;
}
void PRN_PWR_Low(void)
{
    PRN_PWR_PIN_LOW;
}
//-------------------------PRN_CLK---------------------------------------------
void PRN_CLK_ConfigOutput(void)
{
    GPIO_Config(PRN_CLK_GPIO, PRN_CLK_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void PRN_CLK_High(void)
{
    PRN_CLK_PIN_HIGH;
}
void PRN_CLK_Low(void)
{
    PRN_CLK_PIN_LOW;
}
//-------------------------PRN_MOSI---------------------------------------------
void PRN_MOSI_ConfigOutput(void)
{
    GPIO_Config(PRN_MOSI_GPIO, PRN_MOSI_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void PRN_MOSI_High(void)
{
    PRN_MOSI_PIN_HIGH;
}
void PRN_MOSI_Low(void)
{
    PRN_MOSI_PIN_LOW;
}

//-------------------------PRN CheckPaper------------------------------------------
void PRN_CheckPaperGpio_ConfigInput(void)
{
    GPIO_Config(PRN_PAPER_GPIO, PRN_PAPER_GPIO_PIN, GPIO_Mode_IPU, GPIO_Remap_1);
}

int PRN_GetCheckPaperPin(void)
{
     return  GPIO_ReadInputDataBit(PRN_PAPER_GPIO, PRN_PAPER_GPIO_PIN);
}

#if 0
/*MOTOR timer*/
static int (* timer_motor_isr_handler)(void);

void PRN_Motor_TimerInit(void(*handler)(void), uint32_t timeout_us)
{
    TIM_InitTypeDef TIM_InitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;

    TIM_InitStruct.TIM_Period = 45*timeout_us;
    TIM_InitStruct.TIMx = PRN_MOTOR_TIMER;
    TIM_Init(TIMM0, &TIM_InitStruct);
    TIM_ITConfig(TIMM0, TIM_InitStruct.TIMx, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = PRN_MOTOR_IRQ_CHANNEL;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = PRN_MOTOR_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = PRN_MOTOR_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    timer_motor_isr_handler = handler;
  //  TIM_Cmd(TIMM0, PRN_MOTOR_TIMER, ENABLE);
}

void PRN_Motor_TimerStop(void)
{
    TIM_ClearITPendingBit(TIMM0, PRN_MOTOR_TIMER);
    TIM_Cmd(TIMM0, PRN_MOTOR_TIMER, DISABLE);
}

void PRN_Motor_TimerStart(void)
{
    TIM_Cmd(TIMM0, PRN_MOTOR_TIMER, ENABLE);
}

void PRN_MOTOR_IRQHandler(void)
{
    TIM_ClearITPendingBit(TIMM0, PRN_MOTOR_TIMER);
   // TIM_Cmd(TIMM0, PRN_MOTOR_TIMER, DISABLE);
    timer_motor_isr_handler();
}

/*PRN Heating timer*/
static int (* timer_heating_isr_handler)(void);

void PRN_Heating_TimerInit(void(*handler)(void), uint32_t timeout_us)
{
    TIM_InitTypeDef TIM_InitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;

    TIM_InitStruct.TIM_Period = 45*timeout_us;
    TIM_InitStruct.TIMx = PRN_HEATING_TIMER;
    TIM_Init(TIMM0, &TIM_InitStruct);
    TIM_ITConfig(TIMM0, TIM_InitStruct.TIMx, ENABLE);

    NVIC_InitStructure.NVIC_IRQChannel = PRN_HEATING_IRQ_CHANNEL;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = PRN_HEATING_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = PRN_HEATING_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    timer_heating_isr_handler = handler;
  //  TIM_Cmd(TIMM0, PRN_HEATING_TIMER, ENABLE);
}

void PRN_Heating_TimerStop(void)
{
    TIM_ClearITPendingBit(TIMM0, PRN_HEATING_TIMER);
    TIM_Cmd(TIMM0, PRN_HEATING_TIMER, DISABLE);
}

void PRN_Heating_TimerStart(void)
{
    TIM_Cmd(TIMM0, PRN_HEATING_TIMER, ENABLE);
}

void PRN_HEATING_IRQHandler(void)
{
    TIM_ClearITPendingBit(TIMM0, PRN_HEATING_TIMER);
   // TIM_Cmd(TIMM0, PRN_MOTOR_TIMER, DISABLE);
    timer_heating_isr_handler();
}
#endif

//======================WIFI================================
/*void WIFI_RST_ConfigOutput(void)
{
    GPIO_Config(WIFI_RST_GPIO, WIFI_RST_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void WIFI_RST_High(void)
{
    WIFI_RST_PIN_HIGH;
}
void WIFI_RST_Low(void)
{
    WIFI_RST_PIN_LOW;
}

void WIFI_PWR_ConfigOutput(void)
{
    GPIO_Config(WIFI_PWR_GPIO, WIFI_PWR_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void WIFI_PWR_High(void)
{
    WIFI_PWR_PIN_HIGH;
}
void WIFI_PWR_Low(void)
{
    WIFI_PWR_PIN_LOW;
}*/
//=======================2G/4G============================
/*void WL_EN_ConfigOutput(void)
{
    GPIO_Config(WL_EN_GPIO, WL_EN_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void WL_EN_High(void)
{
    WL_EN__PIN_HIGH;
}
void WL_EN_Low(void)
{
    WL_EN__PIN_LOW;
}

void WL_PWR_KEY_ConfigOutput(void)
{
    GPIO_Config(WL_PWR_KEY_GPIO, WL_PWR_KEY_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void WL_PWR_KEY_High(void)
{
    WL_PWR_KEY__PIN_HIGH;
}
void WL_PWR_KEY_Low(void)
{
    WL_PWR_KEY__PIN_LOW;
}

void WL_WAKEUP_ConfigOutput(void)
{
    GPIO_Config(WL_WAKEUP_GPIO, WL_WAKEUP_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void WL_WAKEUP_High(void)
{
    WL_WAKEUP__PIN_HIGH;
}
void WL_WAKEUP_Low(void)
{
    WL_WAKEUP__PIN_LOW;
}

void wl_power(uint8_t mode)
{
      if(mode)
      {
           //  WL_PWR_KEY_High();
            WL_EN_High();
      }
      else
      {
           //  WL_PWR_KEY_Low();
            WL_EN_Low();
      }
}
*/
//==========================Camera============================================
void CM_RST_ConfigOutput(void)
{
    GPIO_Config(CM_RST_GPIO, CM_RST_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void CM_RST_High(void)
{
    CM_RST_PIN_HIGH;
}
void CM_RST_Low(void)
{
    CM_RST_PIN_LOW;
}

void CM_STB_ConfigOutput(void)
{
    GPIO_Config(CM_STB_GPIO, CM_STB_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
}
void CM_STB_High(void)
{
    CM_STB_PIN_HIGH;
}
void CM_STB_Low(void)
{
    CM_STB_PIN_LOW;
}

void CM_DCMIGPIOInitialize(void) 
{
    /*控制信号*/
    GPIO_PinRemapConfig(CM_DCMI_VS_GPIO, CM_DCMI_VS_GPIO_PIN, CM_DCMI_VS_AF);
    GPIO_PinRemapConfig(CM_DCMI_HS_GPIO, CM_DCMI_HS_GPIO_PIN, CM_DCMI_HS_AF);
    GPIO_PinRemapConfig(CM_DCMI_PCLK_GPIO, CM_DCMI_PCLK_GPIO_PIN, CM_DCMI_PCLK_AF);
    /*数据信号*/
    GPIO_PinRemapConfig(CM_DCMI_D0_GPIO, CM_DCMI_D0_GPIO_PIN, CM_DCMI_D0_AF);
    GPIO_PinRemapConfig(CM_DCMI_D1_GPIO, CM_DCMI_D1_GPIO_PIN, CM_DCMI_D1_AF);
    GPIO_PinRemapConfig(CM_DCMI_D2_GPIO, CM_DCMI_D2_GPIO_PIN, CM_DCMI_D2_AF);
    GPIO_PinRemapConfig(CM_DCMI_D3_GPIO, CM_DCMI_D3_GPIO_PIN, CM_DCMI_D3_AF);
    GPIO_PinRemapConfig(CM_DCMI_D4_GPIO, CM_DCMI_D4_GPIO_PIN, CM_DCMI_D4_AF);
    GPIO_PinRemapConfig(CM_DCMI_D5_GPIO, CM_DCMI_D5_GPIO_PIN, CM_DCMI_D5_AF);
    GPIO_PinRemapConfig(CM_DCMI_D6_GPIO, CM_DCMI_D6_GPIO_PIN, CM_DCMI_D6_AF);
    GPIO_PinRemapConfig(CM_DCMI_D7_GPIO, CM_DCMI_D7_GPIO_PIN, CM_DCMI_D7_AF);
}

void CM_DCMI_NVICConfig(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;
     
 //    NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);
         // DCMI 中断配置
     NVIC_InitStructure.NVIC_IRQChannel = DCMI_IRQn;
     NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = CM_DCMI_PREEMPTION_PRIORITY;
     NVIC_InitStructure.NVIC_IRQChannelSubPriority = CM_DCMI_SUB_PRIORITY;
     NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;  
     NVIC_Init(&NVIC_InitStructure); 
     
    //    DCMI_ITConfig(DCMI_IT_VSYNC, ENABLE);
     DCMI_ITConfig(DCMI_IT_OVF, ENABLE);
    //    DCMI_ITConfig(DCMI_IT_LINE, ENABLE);
     DCMI_ITConfig(DCMI_IT_FRAME, ENABLE);
     DCMI_ITConfig(DCMI_IT_ERR, ENABLE);

     DCMI_ClearITPendingBit(DCMI_IT_VSYNC);
     DCMI_ClearITPendingBit(DCMI_IT_OVF);
     DCMI_ClearITPendingBit(DCMI_IT_LINE);
     DCMI_ClearITPendingBit(DCMI_IT_FRAME);
     DCMI_ClearITPendingBit(DCMI_IT_ERR);
}

/* I2C Pin Config */
void CM_I2CGPIOConfig(void)
{
    SYSCTRL_APBPeriphClockCmd( SYSCTRL_APBPeriph_I2C0, ENABLE);
    I2C_DeInit(I2C0);
    
    GPIO_PinRemapConfig( CM_I2C_SCL_GPIO, CM_I2C_SCL_GPIO_PIN, CM_I2C_SCL_GPIO_REMAP);
    GPIO_PinRemapConfig( CM_I2C_SDA_GPIO, CM_I2C_SDA_GPIO_PIN, CM_I2C_SDA_GPIO_REMAP);
}

/* Camera Clock Config */
void CM_CLK_Configuration(void)
{
    uint32_t Period = 0;
    uint32_t PWM_HZ = 24000000;
    SYSCTRL_ClocksTypeDef clocks;
    TIM_PWMInitTypeDef TIM_PWMSetStruct;

    SYSCTRL_APBPeriphClockCmd( SYSCTRL_APBPeriph_TIMM0, ENABLE);

    SYSCTRL_GetClocksFreq(&clocks);

    /* Check PCLK, need >= 48MHz */
    if(clocks.PCLK_Frequency / 2 < PWM_HZ)
    {
        PWM_HZ = clocks.PCLK_Frequency / 2;
    }

    Period = clocks.PCLK_Frequency / PWM_HZ;                                                                                                                                                                               

    TIM_PWMSetStruct.TIM_LowLevelPeriod = (Period / 2 - 1);
    TIM_PWMSetStruct.TIM_HighLevelPeriod = (Period - TIM_PWMSetStruct.TIM_LowLevelPeriod - 2);

    TIM_PWMSetStruct.TIMx = CM_XCK_TIMER;
    TIM_PWMInit(TIMM0, &TIM_PWMSetStruct);

    GPIO_PinRemapConfig(CM_XCK_GPIO, CM_XCK_GPIO_PIN, CM_XCK_TIMER_REMAP);

    TIM_Cmd(TIMM0, CM_XCK_TIMER, ENABLE);
}
//========================KeyBoard======================
#if (KEYBOARD_ENABLE == 1)

#if (KCU_ENABLE == 1)
void KeyBoard_GpioPin_Config(void)
{
    KCU_InitTypeDef KCU_InitStruct;

    KCU_StructInit(&KCU_InitStruct);
    KCU_InitStruct.KCU_DebounceTimeLevel = KCU_DEBOUNCE_TIMELEVEL;      
    KCU_InitStruct.KCU_PortInput = KCU_PORT_INPUT; 
    KCU_InitStruct.KCU_PortOutput = KCU_PORT_OUTPUT; 
    KCU_Init(&KCU_InitStruct);
    KCU_ITConfig(KCU_IT_PUSH  | KCU_IT_RELEASE, ENABLE);

    GPIO_PullUpCmd(KB_0_GPIO, KB_0_GPIO_PIN, ENABLE);
    GPIO_PullUpCmd(KB_1_GPIO, KB_1_GPIO_PIN, ENABLE);
    GPIO_PullUpCmd(KB_2_GPIO, KB_2_GPIO_PIN, ENABLE);
    GPIO_PullUpCmd(KB_3_GPIO, KB_3_GPIO_PIN, ENABLE);
    GPIO_PullUpCmd(KB_4_GPIO, KB_4_GPIO_PIN, ENABLE);
    GPIO_PullUpCmd(KB_5_GPIO, KB_5_GPIO_PIN, ENABLE);
    GPIO_PullUpCmd(KB_6_GPIO, KB_6_GPIO_PIN, ENABLE);
    GPIO_PullUpCmd(KB_7_GPIO, KB_7_GPIO_PIN, ENABLE);
    GPIO_PullUpCmd(KB_8_GPIO, KB_8_GPIO_PIN, ENABLE);

    GPIO_PinRemapConfig(KB_0_GPIO, KB_0_GPIO_PIN, KB_0_GPIO_REMAP);
    GPIO_PinRemapConfig(KB_1_GPIO, KB_1_GPIO_PIN, KB_1_GPIO_REMAP);
    GPIO_PinRemapConfig(KB_2_GPIO, KB_2_GPIO_PIN, KB_2_GPIO_REMAP);
    GPIO_PinRemapConfig(KB_3_GPIO, KB_3_GPIO_PIN, KB_3_GPIO_REMAP);
    GPIO_PinRemapConfig(KB_4_GPIO, KB_4_GPIO_PIN, KB_4_GPIO_REMAP);
    GPIO_PinRemapConfig(KB_5_GPIO, KB_5_GPIO_PIN, KB_5_GPIO_REMAP);
    GPIO_PinRemapConfig(KB_6_GPIO, KB_6_GPIO_PIN, KB_6_GPIO_REMAP);
    GPIO_PinRemapConfig(KB_7_GPIO, KB_7_GPIO_PIN, KB_7_GPIO_REMAP);
    GPIO_PinRemapConfig(KB_8_GPIO, KB_8_GPIO_PIN, KB_8_GPIO_REMAP);
}
#else

void KB_GpioPin_ConfigOutput(unsigned char kb_pin)
{
    switch(kb_pin)
    {
        case 0:
        {
            GPIO_Config(KB_0_GPIO, KB_0_GPIO_PIN, GPIO_Mode_Out_PP, KB_0_GPIO_REMAP);
        }
        break;
        case 1:
        {
            GPIO_Config(KB_1_GPIO, KB_1_GPIO_PIN, GPIO_Mode_Out_PP, KB_1_GPIO_REMAP);
        }
        break;
        case 2:
        {
            GPIO_Config(KB_2_GPIO, KB_2_GPIO_PIN, GPIO_Mode_Out_PP, KB_2_GPIO_REMAP);
        }
        break;
        case 3:
        {
            GPIO_Config(KB_3_GPIO, KB_3_GPIO_PIN, GPIO_Mode_Out_PP, KB_3_GPIO_REMAP);
        }
        break;
        case 4:
        {
            GPIO_Config(KB_4_GPIO, KB_4_GPIO_PIN, GPIO_Mode_Out_PP, KB_4_GPIO_REMAP);
        }
        break;
        case 5:
        {
            GPIO_Config(KB_5_GPIO, KB_5_GPIO_PIN, GPIO_Mode_Out_PP, KB_5_GPIO_REMAP);
        }
        break;
        case 6:
        {
            GPIO_Config(KB_6_GPIO, KB_6_GPIO_PIN, GPIO_Mode_Out_PP, KB_6_GPIO_REMAP);
        }
        break;
        case 7:
        {
            GPIO_Config(KB_7_GPIO, KB_7_GPIO_PIN, GPIO_Mode_Out_PP, KB_7_GPIO_REMAP);
        }
        break;
        case 8:
        {
            GPIO_Config(KB_8_GPIO, KB_8_GPIO_PIN, GPIO_Mode_Out_PP, KB_8_GPIO_REMAP);
        }
        break;
    }
}

void KB_GpioPin_Write(unsigned char kb_pin, unsigned char level)
{
    switch(kb_pin)
    {
        case 0:
        {
            (level > 0) ? KB_0_PIN_HIGH : KB_0_PIN_LOW;
        }
        break;
        case 1:
        {
            (level > 0) ? KB_1_PIN_HIGH : KB_1_PIN_LOW;
        }
        break;
        case 2:
        {
            (level > 0) ? KB_2_PIN_HIGH : KB_2_PIN_LOW;
        }
        break;
        case 3:
        {
            (level > 0) ? KB_3_PIN_HIGH : KB_3_PIN_LOW;
        }
        break;
        case 4:
        {
            (level > 0) ? KB_4_PIN_HIGH : KB_4_PIN_LOW;
        }
        break;
        case 5:
        {
            (level > 0) ? KB_5_PIN_HIGH : KB_5_PIN_LOW;
        }
        break;
        case 6:
        {
            (level > 0) ? KB_6_PIN_HIGH : KB_6_PIN_LOW;
        }
        break;
        case 7:
        {
            (level > 0) ? KB_7_PIN_HIGH : KB_7_PIN_LOW;
        }
        break;
        case 8:
        {
            (level > 0) ? KB_8_PIN_HIGH : KB_8_PIN_LOW;
        }
        break;
    }
}

int KB_GpioPin_Read(unsigned char kb_pin)
{
    switch(kb_pin)
    {
        case 0:
        {
            return KB_0_PIN_VALUE;
        }
        break;
        case 1:
        {
            return KB_1_PIN_VALUE;
        }
        break;
        case 2:
        {
            return KB_2_PIN_VALUE;
        }
        break;
        case 3:
        {
            return KB_3_PIN_VALUE;
        }
        break;
        case 4:
        {
            return KB_4_PIN_VALUE;
        }
        break;
        case 5:
        {
            return KB_5_PIN_VALUE;
        }
        break;
        case 6:
        {
            return KB_6_PIN_VALUE;
        }
        break;
        case 7:
        {
            return KB_7_PIN_VALUE;
        }
        break;
        case 8:
        {
            return KB_8_PIN_VALUE;
        }
        break;
    }
    return 0xff;
}


void KeyBoard_GpioPin_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;
    NVIC_InitTypeDef NVIC_InitStructure;
    unsigned char col;
    int i;

#if (KB_COL_SIZE >= 1)    
    GPIO_Config(KB_0_GPIO, KB_0_GPIO_PIN, GPIO_Mode_IPU, KB_0_GPIO_REMAP);
#endif

#if (KB_COL_SIZE >= 2)
    GPIO_Config(KB_1_GPIO, KB_1_GPIO_PIN, GPIO_Mode_IPU, KB_1_GPIO_REMAP);
#endif

#if (KB_COL_SIZE >= 3)    
    GPIO_Config(KB_2_GPIO, KB_2_GPIO_PIN, GPIO_Mode_IPU, KB_2_GPIO_REMAP);
#endif

#if (KB_COL_SIZE >= 4)
    GPIO_Config(KB_3_GPIO, KB_3_GPIO_PIN, GPIO_Mode_IPU, KB_3_GPIO_REMAP);
#endif

#if (KB_COL_SIZE >= 5)
    GPIO_Config(KB_4_GPIO, KB_4_GPIO_PIN, GPIO_Mode_IPU, KB_4_GPIO_REMAP);
#endif

#if (KB_COL_SIZE >= 6)
     GPIO_Config(KB_5_GPIO, KB_5_GPIO_PIN, GPIO_Mode_IPU, KB_5_GPIO_REMAP);
#endif


    for(i = 0; i < KB_ROW_SIZE; i++)
    {
        KB_GpioPin_ConfigOutput(KB_ROW_START_PIN+i);
    }

    NVIC_SetPriorityGrouping(KB_IN_NVIC_PRIORITY_GROUP);
    NVIC_InitStructure.NVIC_IRQChannel = KB_IN_EXTI_IRQ;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = KB_IN_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = KB_IN_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

#endif

#endif
//========================Battery ADC===============================
void Battery_Chrg_ConfigInput(void)
{
    GPIO_Config(BAT_CHRG_GPIO, BAT_CHRG_GPIO_PIN, GPIO_Mode_IPU, BAT_CHRG_GPIO_REMAP);
}

int Get_Battery_Chrg_Pin_Status(void)
{
    return GPIO_ReadInputDataBit(BAT_CHRG_GPIO, BAT_CHRG_GPIO_PIN);
}

//=========================ADC================================
void Adc_Init(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    ADC_InitTypeDef ADC_InitStruct;

    NVIC_InitStructure.NVIC_IRQChannel = ADC0_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = ADC_PREEMPTION_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = ADC_SUB_PRIORITY;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);

    GPIO_PinRemapConfig(BAT_DET_GPIO, BAT_DET_GPIO_PIN, BAT_DET_GPIO_REMAP);
    GPIO_PullUpCmd(BAT_DET_GPIO,BAT_DET_GPIO_PIN, DISABLE);

    GPIO_PinRemapConfig(PRN_TM_GPIO, PRN_TM_GPIO_PIN, PRN_TM_GPIO_REMAP);
    GPIO_PullUpCmd(PRN_TM_GPIO, PRN_TM_GPIO_PIN, DISABLE);

    ADC_InitStruct.ADC_Channel = ADC_CHANNEL_1;
    ADC_InitStruct.ADC_SampSpeed = ADC_SpeedPrescaler_2;
    ADC_InitStruct.ADC_IRQ_EN = DISABLE;
    ADC_InitStruct.ADC_FIFO_EN = DISABLE;
    ADC_Init(&ADC_InitStruct);

    ADC_StartCmd(ENABLE);
    ADC_BuffCmd(ENABLE);
}
//==========================LED Control===========================
#if (LED_CONTROL_ENABLE == 1)
void LED_Control_ConfigOutput(void)
{
    GPIO_Config(LED1_GPIO, LED1_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
    
    GPIO_Config(LED2_GPIO, LED2_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
    
    GPIO_Config(LED3_GPIO, LED3_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);
    
    GPIO_Config(LED4_GPIO, LED4_GPIO_PIN, GPIO_Mode_Out_PP, GPIO_Remap_1);    
}
void LED1_Pin_High(void)
{
    LED1_PIN_HIGH;
}
void LED1_Pin_Low(void)
{
    LED1_PIN_LOW;
}

void LED2_Pin_High(void)
{
    LED2_PIN_HIGH;
}
void LED2_Pin_Low(void)
{
    LED2_PIN_LOW;
}

void LED3_Pin_High(void)
{
    LED3_PIN_HIGH;
}
void LED3_Pin_Low(void)
{
    LED3_PIN_LOW;
}

void LED4_Pin_High(void)
{
    LED4_PIN_HIGH;
}
void LED4_Pin_Low(void)
{
    LED4_PIN_LOW;
}

int Lib_SetLed(unsigned char index,unsigned char onoff)
{
    unsigned char mode;
    mode = onoff ? 0 : 1;
    switch(index)
    {
        case 0x00:
            if(mode)
            {
                LED1_Pin_High();
            }
            else
            {
                LED1_Pin_Low();
            }
            break;
        case 0x01:
            if(mode)
            {
                LED2_Pin_High();
            }
            else
            {
                LED2_Pin_Low();
            }
            break;
        case 0x02:
            if(mode)
            {
                LED3_Pin_High();
            }
            else
            {
                LED3_Pin_Low();
            }
            break;
        case 0x03:
            if(mode)
            {
                LED4_Pin_High();
            }
            else
            {
                LED4_Pin_Low();
            }
            break;
        default:break;
    }
}

#endif

#if (LVGL_TICK_ENABLE == 1)

#endif

#else




#endif

