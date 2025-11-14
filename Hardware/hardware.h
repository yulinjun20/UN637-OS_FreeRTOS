#ifndef _HARDWARE_H_
#define _HARDWARE_H_

#include "MyCustomConfig.h"

#ifndef MY_MH1903_CUSTOM_HARDWARE

/*
                             Hardware Control Definition
*/
//======================POWER Control=====================
#if (POWER_KEY_ENABLE == 1)
#define PWR_STATE_GPIO            GPIOH
#define PWR_STATE_GPIO_PIN     GPIO_Pin_10
#define PWR_STATE_EXTI_LINE     EXTI_Line7
#define PWR_STATE_EXTI_IRQ      EXTI7_IRQn
//#define PWR_STATE_NVIC_PRIORITY_GROUP   NVIC_PriorityGroup_3
#define PWR_STATE_PREEMPTION_PRIORITY   0
#define PWR_STATE_SUB_PRIORITY                  0
#define PWR_STATE_EXTI_IRQHandler     EXTI7_IRQHandler

#define CHARGE_EN_GPIO                GPIOE
#define CHARGE_EN_GPIO_PIN            GPIO_Pin_8
#define CHARGE_EN_GPIO_RAMAP          GPIO_Remap_1
#define CHARGE_EN_PIN_HIGH            GPIO_SetBits(CHARGE_EN_GPIO, CHARGE_EN_GPIO_PIN) 
#define CHARGE_EN_PIN_LOW             GPIO_ResetBits(CHARGE_EN_GPIO, CHARGE_EN_GPIO_PIN) 

#define SYS_PWR_GPIO                 GPIOC
#define SYS_PWR_GPIO_PIN          GPIO_Pin_8
#define SYS_PWR_PIN_HIGH         GPIO_SetBits(SYS_PWR_GPIO, SYS_PWR_GPIO_PIN) 
#define SYS_PWR_PIN_LOW          GPIO_ResetBits(SYS_PWR_GPIO, SYS_PWR_GPIO_PIN)
#endif
//======================BEEP Control=======================
#if  (BEEP_ENABLE == 1)
#define BEEP_CONTROL_GPIO                GPIOG
#define BEEP_CONTROL_GPIO_PIN         GPIO_Pin_4
#define BEEP_CONTROL_PIN_HIGH         GPIO_SetBits(BEEP_CONTROL_GPIO, BEEP_CONTROL_GPIO_PIN)
#define BEEP_CONTROL_PIN_LOW          GPIO_ResetBits(BEEP_CONTROL_GPIO, BEEP_CONTROL_GPIO_PIN)
#endif
//=========================TIMER========================
#if (EXTEND_TIMER_ENABLE == 1)
/*Extended Timer*/
#define EXTEND_TIMER                           TIM_1
    #define EXTEND_TIMER_IRQ_CHANNEL   TIM0_1_IRQn
    #define EXTEND_TIMER_PREEMPTION_PRIORITY   3
    #define EXTEND_TIMER_SUB_PRIORITY                   0
    #define EXTEND_TIMER_IRQHandler   TIM0_1_IRQHandler
#endif  
#if (POWER_KEY_ENABLE == 1)
#define PWR_KEY_OFF_MAX_COUNT      100
/*Power Key Timer*/
#define PWR_KEY_TIMER                         TIM_2
    #define PWR_KEY_TIMER_IRQ_CHANNEL    TIM0_2_IRQn
    #define PWR_KEY_TIMER_PREEMPTION_PRIORITY   0
    #define PWR_KEY_TIMER_SUB_PRIORITY                  0
    #define PWR_KEY_TIMER_IRQHandler                       TIM0_2_IRQHandler
#endif
#if (BEEP_PWM_ENABLE == 1)
/*Beep PWM Timer*/   
#define BEEP_PWM_TIMER                      TIM_7
/*Beep On timeout Timer*/
#define BEEP_TIMEOUT_TIMER                TIM_3
    #define BEEP_TIMEOUT_IRQ_CHANNEL   TIM0_3_IRQn
    #define BEEP_TIMEOUT_PREEMPTION_PRIORITY   0
    #define BEEP_TIMEOUT_SUB_PRIORITY                   0
    #define BEEP_TIMEOUT_IRQHandler   TIM0_3_IRQHandler
#endif

#if (KEYBOARD_ENABLE == 1)
#if (KCU_ENABLE == 0)
#define KB_TIMER              TIM_5
    #define KB_TIMER_IRQ_CHANNEL   TIM0_5_IRQn
    #define KB_TIMER_PREEMPTION_PRIORITY   3
    #define KB_TIMER_SUB_PRIORITY                   0
    #define KB_TIMER_IRQHandler   TIM0_5_IRQHandler
#endif
#endif

#if (LVGL_TICK_ENABLE == 1)

#define LVGL_TICK_TIMER         TIM_0
	#define LVGL_TICK_TIMER_IRQ_CHANNEL   TIM0_0_IRQn
    #define LVGL_TICK_TIMER_PREEMPTION_PRIORITY   0
    #define LVGL_TICK_TIMER_SUB_PRIORITY                   0
    #define LVGL_TICK_TIMER_IRQHandler   TIM0_0_IRQHandler
#endif



/*SAM CLK PWM*/
//#define SAM_PWM_TIMER                        TIM_7
/*Camera XCK PWM*/
#define CM_XCK_PWM_TIMER                  TIM_5
/*
#define PRN_MOTOR_TIMER              TIM_1
    #define PRN_MOTOR_IRQ_CHANNEL   TIM0_1_IRQn
    #define PRN_MOTOR_PREEMPTION_PRIORITY   3
    #define PRN_MOTOR_SUB_PRIORITY                   0
    #define PRN_MOTOR_IRQHandler   TIM0_1_IRQHandler
#define PRN_HEATING_TIMER            TIM_4
    #define PRN_HEATING_IRQ_CHANNEL   TIM0_4_IRQn
    #define PRN_HEATING_PREEMPTION_PRIORITY   3
    #define PRN_HEATING_SUB_PRIORITY                   0
    #define PRN_HEATING_IRQHandler   TIM0_4_IRQHandler
*/

#define BG_PWM_TIMER                  TIM_6

//========================UART=========================
//-------------------------------UART0--------------------------------
#if (UART0_DEV_ENABLE == 1)
#define UART0_CONFIG_ENABLE               1

#define UART0_RXD_GPIO                         GPIOA
#define UART0_RXD_GPIO_PIN                  GPIO_Pin_0
#define UART0_RXD_GPIO_REMAP             GPIO_Remap_0

#define UART0_TXD_GPIO                         GPIOA
#define UART0_TXD_GPIO_PIN                  GPIO_Pin_1
#define UART0_TXD_GPIO_REMAP            GPIO_Remap_0

#define UART0_PREEMPTION_PRIORITY       6
#define UART0_SUB_PRIORITY              0
#endif
//------------------------------UART1-------------------------------------
#if (UART1_DEV_ENABLE == 1)
#define UART1_CONFIG_ENABLE               1

#define UART1_RXD_GPIO                         GPIOB
#define UART1_RXD_GPIO_PIN                  GPIO_Pin_12
#define UART1_RXD_GPIO_REMAP             GPIO_Remap_3

#define UART1_TXD_GPIO                         GPIOB
#define UART1_TXD_GPIO_PIN                  GPIO_Pin_13
#define UART1_TXD_GPIO_REMAP            GPIO_Remap_3

#define UART1_CTS_GPIO                          GPIOB
#define UART1_CTS_GPIO_PIN                   GPIO_Pin_14
#define UART1_CTS_GPIO_REMAP             GPIO_Remap_3 

#define UART1_RTS_GPIO                          GPIOB
#define UART1_RTS_GPIO_PIN                   GPIO_Pin_15
#define UART1_RTS_GPIO_REMAP             GPIO_Remap_3 

#define UART1_PREEMPTION_PRIORITY       6
#define UART1_SUB_PRIORITY              0
#endif
//------------------------------UART2-------------------------------------
#if (UART2_DEV_ENABLE == 1)
#define UART2_CONFIG_ENABLE               1

#define UART2_RXD_GPIO                         GPIOB
#define UART2_RXD_GPIO_PIN                  GPIO_Pin_3
#define UART2_RXD_GPIO_REMAP             GPIO_Remap_3

#define UART2_TXD_GPIO                         GPIOB
#define UART2_TXD_GPIO_PIN                  GPIO_Pin_2
#define UART2_TXD_GPIO_REMAP            GPIO_Remap_3

#define UART2_PREEMPTION_PRIORITY       6
#define UART2_SUB_PRIORITY              0
#endif
//------------------------------UART3-------------------------------------
#if (UART3_DEV_ENABLE == 1)
#define UART3_CONFIG_ENABLE               1

#define UART3_RXD_GPIO                         GPIOE
#define UART3_RXD_GPIO_PIN                  GPIO_Pin_8
#define UART3_RXD_GPIO_REMAP             GPIO_Remap_2

#define UART3_TXD_GPIO                         GPIOE
#define UART3_TXD_GPIO_PIN                  GPIO_Pin_9
#define UART3_TXD_GPIO_REMAP            GPIO_Remap_2

#define UART3_PREEMPTION_PRIORITY       6
#define UART3_SUB_PRIORITY              0
#endif
//=========================I2C=========================
#define I2C0_SCL_GPIO                              GPIOB
#define I2C0_SCL_GPIO_PIN                      GPIO_Pin_0
#define I2C0_SDA_GPIO                              GPIOB
#define I2C0_SDA_GPIO_PIN                      GPIO_Pin_1
//=========================SPI==========================
//--------------------------------SPI0---------------------------------
#define SPI0_CS_GPIO                                 GPIOC
#define SPI0_CS_GPIO_PIN                         GPIO_Pin_13
#define SPI0_CS_GPIO_REMAP                   GPIO_Remap_2

#define SPI0_CLK_GPIO                               GPIOC
#define SPI0_CLK_GPIO_PIN                       GPIO_Pin_12
#define SPI0_CLK_GPIO_REMAP                   GPIO_Remap_2

#define SPI0_MOSI_GPIO                               GPIOC
#define SPI0_MOSI_GPIO_PIN                       GPIO_Pin_14
#define SPI0_MOSI_GPIO_REMAP                   GPIO_Remap_2

#define SPI0_MISO_GPIO                               GPIOC
#define SPI0_MISO_GPIO_PIN                       GPIO_Pin_15
#define SPI0_MISO_GPIO_REMAP                   GPIO_Remap_2
//---------------------------------SPI2---------------------------------
#define SPI2_CS_GPIO                                 GPIOB
#define SPI2_CS_GPIO_PIN                         GPIO_Pin_3
#define SPI2_CS_GPIO_REMAP                   GPIO_Remap_0

#define SPI2_CLK_GPIO                               GPIOB
#define SPI2_CLK_GPIO_PIN                       GPIO_Pin_2
#define SPI2_CLK_GPIO_REMAP                   GPIO_Remap_0


#define SPI2_MOSI_GPIO                               GPIOB
#define SPI2_MOSI_GPIO_PIN                       GPIO_Pin_4
#define SPI2_MOSI_GPIO_REMAP                   GPIO_Remap_0


#define SPI2_MISO_GPIO                               GPIOB
#define SPI2_MISO_GPIO_PIN                       GPIO_Pin_5
#define SPI2_MISO_GPIO_REMAP                   GPIO_Remap_0

//---------------------------------SPI3---------------------------------
#define SPI3_CS_GPIO                                 GPIOD
#define SPI3_CS_GPIO_PIN                         GPIO_Pin_9
#define SPI3_CS_GPIO_REMAP                   GPIO_Remap_0

#define SPI3_CLK_GPIO                               GPIOD
#define SPI3_CLK_GPIO_PIN                       GPIO_Pin_8
#define SPI3_CLK_GPIO_REMAP                   GPIO_Remap_0

#define SPI3_MOSI_GPIO                               GPIOD
#define SPI3_MOSI_GPIO_PIN                       GPIO_Pin_10
#define SPI3_MOSI_GPIO_REMAP                   GPIO_Remap_0

#define SPI3_MISO_GPIO                               GPIOD
#define SPI3_MISO_GPIO_PIN                       GPIO_Pin_11
#define SPI3_MISO_GPIO_REMAP                   GPIO_Remap_0


//=========================RFID=============================
#if (RF_MODULE_ENABLE == 1)

#define RF_INT_GPIO                                          GPIOC
#define RF_INT_GPIO_PIN                                   GPIO_Pin_7
#define RF_INT_EXTI_LINE                                   EXTI_Line2
#define RF_INT_EXTI_IRQ                                     EXTI2_IRQn
#define RF_INT_PREEMPTION_PRIORITY   6
#define RF_INT_SUB_PRIORITY                  0
#define CLIF_IRQHandler  RF_INT_EXTI_IRQHandler//EXTI2_IRQHandler
#define RF_INT_EXTI_IRQHandler                       EXTI2_IRQHandler //EXTI2_IRQHandler

#define RF_INT_PIN_HIGH            GPIO_SetBits(RF_INT_GPIO, RF_INT_GPIO_PIN) 
#define RF_INT_PIN_LOW             GPIO_ResetBits(RF_INT_GPIO, RF_INT_GPIO_PIN) 


#define RF_SPI                            SPIM2
#define RF_SPI_CASE_GPIO(a)               SPI##2##_##a


#define RF_SPI_CS_GPIO                                     RF_SPI_CASE_GPIO(CS_GPIO) 
#define RF_SPI_CS_GPIO_PIN                              RF_SPI_CASE_GPIO(CS_GPIO_PIN) //SPI2_CS_GPIO_PIN
#define RF_SPI_CS_GPIO_REMAP                        RF_SPI_CASE_GPIO(CS_GPIO_REMAP) //SPI2_CS_GPIO_REMAP
#define RF_SPI_CS_PIN_HIGH            GPIO_SetBits(RF_SPI_CS_GPIO, RF_SPI_CS_GPIO_PIN) 
#define RF_SPI_CS_PIN_LOW             GPIO_ResetBits(RF_SPI_CS_GPIO, RF_SPI_CS_GPIO_PIN) 


#define RF_SPI_CLK_GPIO                                   RF_SPI_CASE_GPIO(CLK_GPIO) //SPI2_CLK_GPIO
#define RF_SPI_CLK_GPIO_PIN                            RF_SPI_CASE_GPIO(CLK_GPIO_PIN) //SPI2_CLK_GPIO_PIN
#define RF_SPI_CLK_GPIO_REMAP                      RF_SPI_CASE_GPIO(CLK_GPIO_REMAP) //SPI2_CLK_GPIO_REMAP

#define RF_SPI_MOSI_GPIO                                 RF_SPI_CASE_GPIO(MOSI_GPIO) //SPI2_MOSI_GPIO
#define RF_SPI_MOSI_GPIO_PIN                          RF_SPI_CASE_GPIO(MOSI_GPIO_PIN) //SPI2_MOSI_GPIO_PIN
#define RF_SPI_MOSI_GPIO_REMAP                    RF_SPI_CASE_GPIO(MOSI_GPIO_REMAP) //SPI2_MOSI_GPIO_REMAP


#define RF_SPI_MISO_GPIO                                  RF_SPI_CASE_GPIO(MISO_GPIO) //SPI2_MISO_GPIO
#define RF_SPI_MISO_GPIO_PIN                           RF_SPI_CASE_GPIO(MISO_GPIO_PIN) //SPI2_MISO_GPIO_PIN
#define RF_SPI_MISO_GPIO_REMAP                     RF_SPI_CASE_GPIO(MISO_GPIO_REMAP) //SPI2_MISO_GPIO_REMAP

#define RF_RST_GPIO                                         GPIOH
#define RF_RST_GPIO_PIN                                  GPIO_Pin_5
#define RF_RST_PIN_HIGH            GPIO_SetBits(RF_RST_GPIO, RF_RST_GPIO_PIN) 
#define RF_RST_PIN_LOW             GPIO_ResetBits(RF_RST_GPIO, RF_RST_GPIO_PIN) 

//#define RF_PWREN_GPIO              GPIOH
//#define RF_PWREN_GPIO_PIN      GPIO_Pin_8
//#define RF_PWREN_PIN_HIGH            GPIO_SetBits(RF_PWREN_GPIO, RF_PWREN_GPIO_PIN) 
//#define RF_PWREN_PIN_LOW             GPIO_ResetBits(RF_PWREN_GPIO, RF_PWREN_GPIO_PIN) 

#endif
//=======================LCD============================
#define LCD_SPI                         SPIM0
#define LCD_SPI_CASE_GPIO(a)               SPI##0##_##a

#define LCD_SPI_CS_GPIO                                     LCD_SPI_CASE_GPIO(CS_GPIO) //SPI0_CS_GPIO
#define LCD_SPI_CS_GPIO_PIN                              LCD_SPI_CASE_GPIO(CS_GPIO_PIN) //SPI0_CS_GPIO_PIN
#define LCD_SPI_CS_GPIO_REMAP                        LCD_SPI_CASE_GPIO(CS_GPIO_REMAP) //SPI0_CS_GPIO_REMAP
#define LCD_SPI_CS_PIN_HIGH            GPIO_SetBits_2(LCD_SPI_CS_GPIO, LCD_SPI_CS_GPIO_PIN) 
#define LCD_SPI_CS_PIN_LOW             GPIO_ResetBits_2(LCD_SPI_CS_GPIO, LCD_SPI_CS_GPIO_PIN) 

#define LCD_SPI_CLK_GPIO                                    LCD_SPI_CASE_GPIO(CLK_GPIO) //SPI0_CLK_GPIO
#define LCD_SPI_CLK_GPIO_PIN                            LCD_SPI_CASE_GPIO(CLK_GPIO_PIN) //SPI0_CLK_GPIO_PIN
#define LCD_SPI_CLK_GPIO_REMAP                      LCD_SPI_CASE_GPIO(CLK_GPIO_REMAP) //SPI0_CLK_GPIO_REMAP

#define LCD_SPI_MOSI_GPIO                          LCD_SPI_CASE_GPIO(MOSI_GPIO) //SPI0_MOSI_GPIO
#define LCD_SPI_MOSI_GPIO_PIN                   LCD_SPI_CASE_GPIO(MOSI_GPIO_PIN) //SPI0_MOSI_GPIO_PIN
#define LCD_SPI_MOSI_GPIO_REMAP             LCD_SPI_CASE_GPIO(MOSI_GPIO_REMAP) //SPI0_MOSI_GPIO_REMAP

//#define LCD_SPI_MISO_GPIO                                  SPI0_MISO_GPIO
//#define LCD_SPI_MISO_GPIO_PIN                           SPI0_MISO_GPIO_PIN
//#define LCD_SPI_MISO_GPIO_REMAP                     SPI0_MISO_GPIO_REMAP

#define LCD_BL_GPIO                                           GPIOG
#define LCD_BL_GPIO_PIN                                    GPIO_Pin_3
#define LCD_BL_PIN_HIGH            GPIO_SetBits(LCD_BL_GPIO, LCD_BL_GPIO_PIN) 
#define LCD_BL_PIN_LOW             GPIO_ResetBits(LCD_BL_GPIO, LCD_BL_GPIO_PIN) 

#define LCD_RST_GPIO                                         GPIOC
#define LCD_RST_GPIO_PIN                                  GPIO_Pin_11
#define LCD_RST_PIN_HIGH            GPIO_SetBits(LCD_RST_GPIO, LCD_RST_GPIO_PIN) 
#define LCD_RST_PIN_LOW             GPIO_ResetBits(LCD_RST_GPIO, LCD_RST_GPIO_PIN) 

#define LCD_A0_GPIO                                           SPI0_MISO_GPIO
#define LCD_A0_GPIO_PIN                                    SPI0_MISO_GPIO_PIN
#define LCD_A0_PIN_HIGH            GPIO_SetBits_2(LCD_A0_GPIO, LCD_A0_GPIO_PIN) 
#define LCD_A0_PIN_LOW             GPIO_ResetBits_2(LCD_A0_GPIO, LCD_A0_GPIO_PIN)  

//=======================PSAM==============================
/*#define PSAM_CLK_GPIO                             GPIOG
#define PSAM_CLK_GPIO_PIN                     GPIO_Pin_4
#define PSAM_CLK_TIMER                              SAM_PWM_TIMER

#define PSAM_VCC_GPIO             GPIOE
#define PSAM_VCC_GPIO_PIN      GPIO_Pin_10
#define PSAM_VCC_PIN_HIGH            GPIO_SetBits(PSAM_VCC_GPIO, PSAM_VCC_GPIO_PIN) 
#define PSAM_VCC_PIN_LOW             GPIO_ResetBits(PSAM_VCC_GPIO, PSAM_VCC_GPIO_PIN) 
#define PSAM_VCC_ON         PSAM_VCC_PIN_HIGH
#define PSAM_VCC_OFF        PSAM_VCC_PIN_LOW

#define PSAM_RST1_GPIO             GPIOE
#define PSAM_RST1_GPIO_PIN      GPIO_Pin_7
#define PSAM_RST1_PIN_HIGH            GPIO_SetBits(PSAM_RST1_GPIO, PSAM_RST1_GPIO_PIN) 
#define PSAM_RST1_PIN_LOW             GPIO_ResetBits(PSAM_RST1_GPIO, PSAM_RST1_GPIO_PIN) 
#define PSAM1_RST_ON    PSAM_RST1_PIN_HIGH
#define PSAM1_RST_OFF   PSAM_RST1_PIN_LOW


#define PSAM_IO_GPIO             GPIOE
#define PSAM_IO_GPIO_PIN      GPIO_Pin_6
#define PSAM_IO_PIN_HIGH            GPIO_SetBits_2(PSAM_IO_GPIO, PSAM_IO_GPIO_PIN) 
#define PSAM_IO_PIN_LOW             GPIO_ResetBits_2(PSAM_IO_GPIO, PSAM_IO_GPIO_PIN) */
//======================IC Card=====================================
#if (ICC_ENABLE == 1)

#define SCI0_ENABLE
//#define SCI1_ENABLE
#define SCI2_ENABLE



#define SCI0_DET_BIT                   (1UL << 16)
#define SCI1_DET_BIT                   (1UL << 17)
#define SCI2_DET_BIT                   (1UL << 18)

#define SCI0_DETECT_HIGH_LOW       (1UL << 20)
#define SCI1_DETECT_HIGH_LOW       (1UL << 21)
#define SCI2_DETECT_HIGH_LOW       (1UL << 22)
//-----------------------------SCI0-------------------------------------
#ifdef SCI0_ENABLE
#define SCI0_VCC_SELECT_ENABLE         1 // 1
//#define SCI0_CARD_DETECT_LOW
#define SCI0_ACTIVE_LEVEL_LOW


#define SCI0_CLK_GPIO                               GPIOA
#define SCI0_CLK_GPIO_PIN                       GPIO_Pin_8
#define SCI0_CLK_GPIO_RAMAP                 GPIO_Remap_0

#define SCI0_VCCEN_GPIO                          GPIOA
#define SCI0_VCCEN_GPIO_PIN                   GPIO_Pin_7
#define SCI0_VCCEN_GPIO_RAMAP                 GPIO_Remap_0

#define SCI0_RSTN_GPIO                             GPIOA
#define SCI0_RSTN_GPIO_PIN                     GPIO_Pin_9
#define SCI0_RSTN_GPIO_RAMAP                 GPIO_Remap_0

#define SCI0_DET_GPIO                                GPIOA
#define SCI0_DET_GPIO_PIN                        GPIO_Pin_6
#define SCI0_DET_GPIO_RAMAP                 GPIO_Remap_0

#define SCI0_IO_GPIO                                   GPIOA
#define SCI0_IO_GPIO_PIN                           GPIO_Pin_10
#define SCI0_IO_GPIO_RAMAP                 GPIO_Remap_0

#if (SCI0_VCC_SELECT_ENABLE == 1)
#define EN_5V_3V_GPIO                               GPIOC
#define EN_5V_3V_GPIO_PIN                       GPIO_Pin_10
#define EN_5V_3V_PIN_HIGH            GPIO_SetBits_2(EN_5V_3V_GPIO, EN_5V_3V_GPIO_PIN) 
#define EN_5V_3V_PIN_LOW             GPIO_ResetBits_2(EN_5V_3V_GPIO, EN_5V_3V_GPIO_PIN) 

#define EN_1_8V_GPIO                                  GPIOC
#define EN_1_8V_GPIO_PIN                           GPIO_Pin_5
#define EN_1_8V_PIN_HIGH            GPIO_SetBits_2(EN_1_8V_GPIO, EN_1_8V_GPIO_PIN) 
#define EN_1_8V_PIN_LOW             GPIO_ResetBits_2(EN_1_8V_GPIO, EN_1_8V_GPIO_PIN) 
#endif

#endif

//------------------------------SCI2-------------------------------------------
#ifdef SCI2_ENABLE
#define SCI2_VCC_SELECT_ENABLE         0
//#define SCI2_CARD_DETECT_LOW
#define SCI2_ACTIVE_LEVEL_LOW


#define SCI2_CLK_GPIO                               GPIOE
#define SCI2_CLK_GPIO_PIN                       GPIO_Pin_10
#define SCI2_CLK_GPIO_RAMAP                 GPIO_Remap_0

#define SCI2_VCCEN_GPIO                          GPIOE
#define SCI2_VCCEN_GPIO_PIN                   GPIO_Pin_9
#define SCI2_VCCEN_GPIO_RAMAP                 GPIO_Remap_0

#define SCI2_RSTN_GPIO                             GPIOE
#define SCI2_RSTN_GPIO_PIN                     GPIO_Pin_11
#define SCI2_RSTN_GPIO_RAMAP                 GPIO_Remap_0

#define SCI2_DET_GPIO                                GPIOE
#define SCI2_DET_GPIO_PIN                        GPIO_Pin_8
#define SCI2_DET_GPIO_RAMAP                 GPIO_Remap_0

#define SCI2_IO_GPIO                                   GPIOE
#define SCI2_IO_GPIO_PIN                           GPIO_Pin_12
#define SCI2_IO_GPIO_RAMAP                 GPIO_Remap_0

#endif

#endif
//===========================Sensor===========================
#if (SENSOR_ENABLE == 1)

//#define SENSOR_MODE_STATIC

#define SENSOR_MODE_DYNAMIC

/*Sensor indication status pin*/ 
#define SENSOR_NOTIFY_PIN_ON

/*Sensor indication status Low level active*/
#define SENSOR_NOTIFY_PIN__ACTIVE_LOW    

#ifdef SENSOR_NOTIFY_PIN_ON
    #define SENSOR_NOTIFY_GPIO                                           GPIOG
    #define SENSOR_NOTIFY_GPIO_PIN                                    GPIO_Pin_3
    #define SENSOR_NOTIFY_PIN_HIGH            GPIO_SetBits(SENSOR_NOTIFY_GPIO, SENSOR_NOTIFY_GPIO_PIN) 
    #define SENSOR_NOTIFY_PIN_LOW             GPIO_ResetBits(SENSOR_NOTIFY_GPIO, SENSOR_NOTIFY_GPIO_PIN) 
#endif

#ifdef SENSOR_MODE_STATIC
    #define SENSOR_STATIC_PORT_S0_ENABLE
    #define SENSOR_STATIC_PORT_S1_ENABLE
    #define SENSOR_STATIC_PORT_S2_ENABLE
    #define SENSOR_STATIC_PORT_S3_ENABLE
    #define SENSOR_STATIC_PORT_S4_ENABLE
    #define SENSOR_STATIC_PORT_S5_ENABLE
    #define SENSOR_STATIC_PORT_S6_ENABLE
    #define SENSOR_STATIC_PORT_S7_ENABLE
#endif

#ifdef SENSOR_MODE_DYNAMIC
    #define SENSOR_DYNAMIC_PORT_S01_ENABLE
    #define SENSOR_DYNAMIC_PORT_S23_ENABLE
    #define SENSOR_DYNAMIC_PORT_S45_ENABLE
    #define SENSOR_DYNAMIC_PORT_S67_ENABLE
#endif


#endif
//===========================Printer===========================
#define PRN_SPI                                       SPIM3
#define PRN_SPI_CASE_GPIO(a)               SPI##3##_##a

#define PRN_STROBE_GPIO                             GPIOA
#define PRN_STROBE_GPIO_PIN                     GPIO_Pin_4
#define PRN_STROBE_PIN_HIGH            GPIO_SetBits(PRN_STROBE_GPIO, PRN_STROBE_GPIO_PIN) 
#define PRN_STROBE_PIN_LOW             GPIO_ResetBits(PRN_STROBE_GPIO, PRN_STROBE_GPIO_PIN) 

#define PRN_LAT_GPIO                                    GPIOB
#define PRN_LAT_GPIO_PIN                             GPIO_Pin_6
#define PRN_LAT_PIN_HIGH            GPIO_SetBits(PRN_LAT_GPIO, PRN_LAT_GPIO_PIN) 
#define PRN_LAT_PIN_LOW             GPIO_ResetBits(PRN_LAT_GPIO, PRN_LAT_GPIO_PIN) 

#define PRN_MTA0_GPIO                                   GPIOE
#define PRN_MTA0_GPIO_PIN                           GPIO_Pin_6
#define PRN_MTA0_PIN_HIGH            GPIO_SetBits_2(PRN_MTA0_GPIO, PRN_MTA0_GPIO_PIN) 
#define PRN_MTA0_PIN_LOW             GPIO_ResetBits_2(PRN_MTA0_GPIO, PRN_MTA0_GPIO_PIN) 

#define PRN_MTA1_GPIO                                   GPIOE
#define PRN_MTA1_GPIO_PIN                           GPIO_Pin_7
#define PRN_MTA1_PIN_HIGH            GPIO_SetBits_2(PRN_MTA1_GPIO, PRN_MTA1_GPIO_PIN) 
#define PRN_MTA1_PIN_LOW             GPIO_ResetBits_2(PRN_MTA1_GPIO, PRN_MTA1_GPIO_PIN) 

#define PRN_MTB0_GPIO                                   GPIOD
#define PRN_MTB0_GPIO_PIN                           GPIO_Pin_11
#define PRN_MTB0_PIN_HIGH            GPIO_SetBits_2(PRN_MTB0_GPIO, PRN_MTB0_GPIO_PIN) 
#define PRN_MTB0_PIN_LOW             GPIO_ResetBits_2(PRN_MTB0_GPIO, PRN_MTB0_GPIO_PIN) 

#define PRN_MTB1_GPIO                                   GPIOD
#define PRN_MTB1_GPIO_PIN                           GPIO_Pin_9
#define PRN_MTB1_PIN_HIGH            GPIO_SetBits_2(PRN_MTB1_GPIO, PRN_MTB1_GPIO_PIN) 
#define PRN_MTB1_PIN_LOW             GPIO_ResetBits_2(PRN_MTB1_GPIO, PRN_MTB1_GPIO_PIN) 

#define PRN_TM_GPIO                                        GPIOC
#define PRN_TM_GPIO_PIN                                GPIO_Pin_0
#define PRN_TM_GPIO_REMAP                          GPIO_Remap_2
#define PRN_TM_ADC_CHANNEL                      ADC_CHANNEL_0

#define PRN_PAPER_GPIO                                  GPIOA
#define PRN_PAPER_GPIO_PIN                          GPIO_Pin_2

#define PRN_PWR_GPIO                                      GPIOC
#define PRN_PWR_GPIO_PIN                              GPIO_Pin_9
#define PRN_PWR_PIN_HIGH            GPIO_SetBits(PRN_PWR_GPIO, PRN_PWR_GPIO_PIN) 
#define PRN_PWR_PIN_LOW             GPIO_ResetBits(PRN_PWR_GPIO, PRN_PWR_GPIO_PIN) 

#define PRN_CLK_GPIO                    PRN_SPI_CASE_GPIO(CLK_GPIO)  // SPI3_CLK_GPIO  //GPIOB
#define PRN_CLK_GPIO_PIN             PRN_SPI_CASE_GPIO(CLK_GPIO_PIN)  //SPI2_CLK_GPIO_PIN  //GPIO_Pin_2
#define PRN_CLK_GPIO_REMAP                      PRN_SPI_CASE_GPIO(CLK_GPIO_REMAP) //SPI0_CLK_GPIO_REMAP
#define PRN_CLK_PIN_HIGH            GPIO_SetBits_2(PRN_CLK_GPIO, PRN_CLK_GPIO_PIN) 
#define PRN_CLK_PIN_LOW             GPIO_ResetBits_2(PRN_CLK_GPIO, PRN_CLK_GPIO_PIN) 

#define PRN_MOSI_GPIO                   PRN_SPI_CASE_GPIO(MOSI_GPIO)  //SPI3_MOSI_GPIO  //GPIOB
#define PRN_MOSI_GPIO_PIN            PRN_SPI_CASE_GPIO(MOSI_GPIO_PIN)  //SPI3_MOSI_GPIO_PIN // GPIO_Pin_4
#define PRN_MOSI_GPIO_REMAP      PRN_SPI_CASE_GPIO(MOSI_GPIO_REMAP)

#define PRN_MOSI_PIN_HIGH            GPIO_SetBits_2(PRN_MOSI_GPIO, PRN_MOSI_GPIO_PIN) 
#define PRN_MOSI_PIN_LOW             GPIO_ResetBits_2(PRN_MOSI_GPIO, PRN_MOSI_GPIO_PIN) 

//===========================WIFI===============================
/*#define WIFI_COM                         1
#define WIFI_BAUDRATE               115200

#define WIFI_RST_GPIO                               GPIOC
#define WIFI_RST_GPIO_PIN                        GPIO_Pin_2
#define WIFI_RST_PIN_HIGH            GPIO_SetBits(WIFI_RST_GPIO, WIFI_RST_GPIO_PIN) 
#define WIFI_RST_PIN_LOW             GPIO_ResetBits(WIFI_RST_GPIO, WIFI_RST_GPIO_PIN) 

#define WIFI_PWR_GPIO                             GPIOC
#define WIFI_PWR_GPIO_PIN                      GPIO_Pin_4
#define WIFI_PWR_PIN_HIGH            GPIO_SetBits(WIFI_PWR_GPIO, WIFI_PWR_GPIO_PIN) 
#define WIFI_PWR_PIN_LOW             GPIO_ResetBits(WIFI_PWR_GPIO, WIFI_PWR_GPIO_PIN) 
*/
//===========================2G/4G===========================
/*#define WL_COM                           0
#define WL_BAUDRATE                 115200

#define WL_EN_GPIO                                   GPIOA
#define WL_EN_GPIO_PIN                           GPIO_Pin_3
#define WL_EN__PIN_HIGH            GPIO_SetBits(WL_EN_GPIO, WL_EN_GPIO_PIN) 
#define WL_EN__PIN_LOW             GPIO_ResetBits(WL_EN_GPIO, WL_EN_GPIO_PIN) 

#define WL_PWR_KEY_GPIO                         GPIOC
#define WL_PWR_KEY_GPIO_PIN                 GPIO_Pin_3
#define WL_PWR_KEY__PIN_HIGH            GPIO_SetBits(WL_PWR_KEY_GPIO, WL_PWR_KEY_GPIO_PIN) 
#define WL_PWR_KEY__PIN_LOW             GPIO_ResetBits(WL_PWR_KEY_GPIO, WL_PWR_KEY_GPIO_PIN) 

#define WL_WAKEUP_GPIO                         GPIOH
#define WL_WAKEUP_GPIO_PIN                  GPIO_Pin_6
#define WL_WAKEUP__PIN_HIGH            GPIO_SetBits(WL_WAKEUP_GPIO, WL_WAKEUP_GPIO_PIN) 
#define WL_WAKEUP__PIN_LOW             GPIO_ResetBits(WL_WAKEUP_GPIO, WL_WAKEUP_GPIO_PIN) 
*/
//========================Camera===============================
/*单buff解码最小内存*/
#define SINGLE_BUFF_MIN_SIZE          (410 * 1024)
/*双buff解码最小内存*/
#define DOUBLE_BUFF_MIN_SIZE          (710 * 1024)
/*解码buff大小*/
#define DECODE_BUFF_SIZE              (SINGLE_BUFF_MIN_SIZE)//(DOUBLE_BUFF_MIN_SIZE)

#define CM_DCMI_PREEMPTION_PRIORITY   2
#define CM_DCMI_SUB_PRIORITY                  0
#define CM_DCMI_IRQHandler            DCMI_IRQHandler

#define CM_XCK_GPIO                                GPIOA
#define CM_XCK_GPIO_PIN                         GPIO_Pin_5
#define CM_XCK_TIMER                              CM_XCK_PWM_TIMER
#define CM_XCK_TIMER_REMAP                 GPIO_Remap_2

#define CM_DCMI_PCLK_GPIO                              GPIOH
#define CM_DCMI_PCLK_GPIO_PIN                      GPIO_Pin_13
#define CM_DCMI_PCLK_AF                                 GPIO_Remap_0

#define CM_DCMI_D0_GPIO                          GPIOG
#define CM_DCMI_D0_GPIO_PIN                  GPIO_Pin_13
#define CM_DCMI_D0_AF					GPIO_Remap_0

#define CM_DCMI_D1_GPIO                          GPIOG
#define CM_DCMI_D1_GPIO_PIN                  GPIO_Pin_14
#define CM_DCMI_D1_AF					GPIO_Remap_0

#define CM_DCMI_D2_GPIO                          GPIOG
#define CM_DCMI_D2_GPIO_PIN                  GPIO_Pin_15
#define CM_DCMI_D2_AF					GPIO_Remap_0

#define CM_DCMI_D3_GPIO                          GPIOH
#define CM_DCMI_D3_GPIO_PIN                   GPIO_Pin_0
#define CM_DCMI_D3_AF					GPIO_Remap_0

#define CM_DCMI_D4_GPIO                          GPIOH
#define CM_DCMI_D4_GPIO_PIN                   GPIO_Pin_1
#define CM_DCMI_D4_AF					GPIO_Remap_0

#define CM_DCMI_D5_GPIO                          GPIOH
#define CM_DCMI_D5_GPIO_PIN                   GPIO_Pin_2
#define CM_DCMI_D5_AF					GPIO_Remap_0

#define CM_DCMI_D6_GPIO                          GPIOH
#define CM_DCMI_D6_GPIO_PIN                   GPIO_Pin_3
#define CM_DCMI_D6_AF					GPIO_Remap_0

#define CM_DCMI_D7_GPIO                          GPIOH
#define CM_DCMI_D7_GPIO_PIN                   GPIO_Pin_4
#define CM_DCMI_D7_AF					GPIO_Remap_0

#define CM_DCMI_VS_GPIO                                  GPIOH
#define CM_DCMI_VS_GPIO_PIN                           GPIO_Pin_11
#define CM_DCMI_VS_AF					GPIO_Remap_0

#define CM_DCMI_HS_GPIO                                  GPIOH
#define CM_DCMI_HS_GPIO_PIN                           GPIO_Pin_12
#define CM_DCMI_HS_AF					GPIO_Remap_0

#define CM_I2C_SCL_GPIO                          I2C0_SCL_GPIO
#define CM_I2C_SCL_GPIO_PIN                  I2C0_SCL_GPIO_PIN
#define CM_I2C_SCL_GPIO_REMAP            GPIO_Remap_0

#define CM_I2C_SDA_GPIO                         I2C0_SDA_GPIO
#define CM_I2C_SDA_GPIO_PIN                 I2C0_SDA_GPIO_PIN
#define CM_I2C_SDA_GPIO_REMAP            GPIO_Remap_0


#define CM_RST_GPIO                                 GPIOH
#define CM_RST_GPIO_PIN                         GPIO_Pin_9
#define CM_RST_PIN_HIGH            GPIO_SetBits(CM_RST_GPIO, CM_RST_GPIO_PIN) 
#define CM_RST_PIN_LOW             GPIO_ResetBits(CM_RST_GPIO, CM_RST_GPIO_PIN) 

#define CM_STB_GPIO                                 GPIOH
#define CM_STB_GPIO_PIN                         GPIO_Pin_7
#define CM_STB_PIN_HIGH            GPIO_SetBits(CM_STB_GPIO, CM_STB_GPIO_PIN) 
#define CM_STB_PIN_LOW             GPIO_ResetBits(CM_STB_GPIO, CM_STB_GPIO_PIN) 

//======================KEY Board=================================
#if (KEYBOARD_ENABLE == 1)
#define KCU_ENABLE            1
#if (KCU_ENABLE == 1)
#define KB_0_GPIO                              GPIOF
#define KB_0_GPIO_PIN                       GPIO_Pin_4
#define KB_0_GPIO_REMAP                 GPIO_Remap_0

#define KB_1_GPIO                              GPIOF
#define KB_1_GPIO_PIN                       GPIO_Pin_5
#define KB_1_GPIO_REMAP                 GPIO_Remap_0

#define KB_2_GPIO                              GPIOF
#define KB_2_GPIO_PIN                       GPIO_Pin_6
#define KB_2_GPIO_REMAP                 GPIO_Remap_0

#define KB_3_GPIO                              GPIOF
#define KB_3_GPIO_PIN                       GPIO_Pin_7
#define KB_3_GPIO_REMAP                 GPIO_Remap_0

#define KB_4_GPIO                              GPIOF
#define KB_4_GPIO_PIN                       GPIO_Pin_8
#define KB_4_GPIO_REMAP                 GPIO_Remap_0

#define KB_5_GPIO                              GPIOF
#define KB_5_GPIO_PIN                       GPIO_Pin_9
#define KB_5_GPIO_REMAP                 GPIO_Remap_0

#define KB_6_GPIO                              GPIOF
#define KB_6_GPIO_PIN                       GPIO_Pin_10
#define KB_6_GPIO_REMAP                 GPIO_Remap_0

#define KB_7_GPIO                              GPIOF
#define KB_7_GPIO_PIN                       GPIO_Pin_11
#define KB_7_GPIO_REMAP                 GPIO_Remap_0

#define KB_8_GPIO                              GPIOF
#define KB_8_GPIO_PIN                       GPIO_Pin_12
#define KB_8_GPIO_REMAP                 GPIO_Remap_0

#define KCU_DEBOUNCE_TIMELEVEL  KCU_DEBOUNCETIMELEVEL_0

#define KCU_PORT_INPUT     (KCU_PORT_0 | KCU_PORT_1 | KCU_PORT_2)
#define KCU_PORT_OUTPUT  (KCU_PORT_3 | KCU_PORT_4 | KCU_PORT_5 | KCU_PORT_6 | KCU_PORT_7 | KCU_PORT_8)

#define KB_ROW_SIZE       6
#define KB_COL_SIZE         3
#define KB_ROW_START    3

/*
例如: 6x3键盘
row: out
col: in

KCU_PORT_0、KCU_PORT_1、KCU_PORT_2:用于扫描输入，作为列(Col)
KCU_PORT_3、KCU_PORT_4、KCU_PORT_5、KCU_PORT_6、KCU_PORT_7、KCU_PORT_8:用于扫描输出，作为行(Row)
一共是6行3列，因此定义:
#define KB_ROW_SIZE       6
#define KB_COL_SIZE        3

KB_ROW_START定义值和KCU_EVENT寄存器有关，KCU_EVENT的高4位表示按键发生在哪个输出管脚，
由于按键输出管脚从KCU_PORT_3开始，并且因为是行(Row)输出，因此定义KB_ROW_START值为3.
*/

#define KB_PREEMPTION_PRIORITY   6//0
#define KB_SUB_PRIORITY                  0
#else
#define KB_ROW_SIZE       6
#define KB_COL_SIZE         3
#define KB_ROW_START_PIN    3



#define KB_IN_EXTI_LINE     EXTI_Line5
#define KB_IN_EXTI_IRQ      EXTI5_IRQn
#define KB_IN_NVIC_PRIORITY_GROUP   NVIC_PriorityGroup_3
#define KB_IN_PREEMPTION_PRIORITY   0
#define KB_IN_SUB_PRIORITY                  0
#define KB_IN_EXTI_IRQHandler     EXTI5_IRQHandler

#define KB_0_GPIO                              GPIOF
#define KB_0_GPIO_PIN                       GPIO_Pin_4
#define KB_0_GPIO_REMAP                 GPIO_Remap_1

#define KB_1_GPIO                              GPIOF
#define KB_1_GPIO_PIN                       GPIO_Pin_5
#define KB_1_GPIO_REMAP                 GPIO_Remap_1

#define KB_2_GPIO                              GPIOF
#define KB_2_GPIO_PIN                       GPIO_Pin_6
#define KB_2_GPIO_REMAP                 GPIO_Remap_1

#define KB_3_GPIO                              GPIOF
#define KB_3_GPIO_PIN                       GPIO_Pin_7
#define KB_3_GPIO_REMAP                 GPIO_Remap_1

#define KB_4_GPIO                              GPIOF
#define KB_4_GPIO_PIN                       GPIO_Pin_8
#define KB_4_GPIO_REMAP                 GPIO_Remap_1

#define KB_5_GPIO                              GPIOF
#define KB_5_GPIO_PIN                       GPIO_Pin_9
#define KB_5_GPIO_REMAP                 GPIO_Remap_1

#define KB_6_GPIO                              GPIOF
#define KB_6_GPIO_PIN                       GPIO_Pin_10
#define KB_6_GPIO_REMAP                 GPIO_Remap_1

#define KB_7_GPIO                              GPIOF
#define KB_7_GPIO_PIN                       GPIO_Pin_11
#define KB_7_GPIO_REMAP                 GPIO_Remap_1

#define KB_8_GPIO                              GPIOF
#define KB_8_GPIO_PIN                       GPIO_Pin_12
#define KB_8_GPIO_REMAP                 GPIO_Remap_1

#define KB_0_PIN_VALUE     GPIO_ReadInputDataBit(KB_0_GPIO, KB_0_GPIO_PIN)
#define KB_1_PIN_VALUE     GPIO_ReadInputDataBit(KB_1_GPIO, KB_1_GPIO_PIN)
#define KB_2_PIN_VALUE     GPIO_ReadInputDataBit(KB_2_GPIO, KB_2_GPIO_PIN)
#define KB_3_PIN_VALUE     GPIO_ReadInputDataBit(KB_3_GPIO, KB_3_GPIO_PIN)
#define KB_4_PIN_VALUE     GPIO_ReadInputDataBit(KB_4_GPIO, KB_4_GPIO_PIN)
#define KB_5_PIN_VALUE     GPIO_ReadInputDataBit(KB_5_GPIO, KB_5_GPIO_PIN)
#define KB_6_PIN_VALUE     GPIO_ReadInputDataBit(KB_6_GPIO, KB_6_GPIO_PIN)
#define KB_7_PIN_VALUE     GPIO_ReadInputDataBit(KB_7_GPIO, KB_7_GPIO_PIN)
#define KB_8_PIN_VALUE     GPIO_ReadInputDataBit(KB_8_GPIO, KB_8_GPIO_PIN)

#define KB_0_PIN_HIGH      GPIO_SetBits(KB_0_GPIO, KB_0_GPIO_PIN)
#define KB_0_PIN_LOW      GPIO_ResetBits(KB_0_GPIO, KB_0_GPIO_PIN)

#define KB_1_PIN_HIGH      GPIO_SetBits(KB_1_GPIO, KB_1_GPIO_PIN)
#define KB_1_PIN_LOW      GPIO_ResetBits(KB_1_GPIO, KB_1_GPIO_PIN)

#define KB_2_PIN_HIGH      GPIO_SetBits(KB_2_GPIO, KB_2_GPIO_PIN)
#define KB_2_PIN_LOW      GPIO_ResetBits(KB_2_GPIO, KB_2_GPIO_PIN)

#define KB_3_PIN_HIGH      GPIO_SetBits(KB_3_GPIO, KB_3_GPIO_PIN)
#define KB_3_PIN_LOW      GPIO_ResetBits(KB_3_GPIO, KB_3_GPIO_PIN)

#define KB_4_PIN_HIGH      GPIO_SetBits(KB_4_GPIO, KB_4_GPIO_PIN)
#define KB_4_PIN_LOW      GPIO_ResetBits(KB_4_GPIO, KB_4_GPIO_PIN)

#define KB_5_PIN_HIGH      GPIO_SetBits(KB_5_GPIO, KB_5_GPIO_PIN)
#define KB_5_PIN_LOW      GPIO_ResetBits(KB_5_GPIO, KB_5_GPIO_PIN)

#define KB_6_PIN_HIGH      GPIO_SetBits(KB_6_GPIO, KB_6_GPIO_PIN)
#define KB_6_PIN_LOW      GPIO_ResetBits(KB_6_GPIO, KB_6_GPIO_PIN)

#define KB_7_PIN_HIGH      GPIO_SetBits(KB_7_GPIO, KB_7_GPIO_PIN)
#define KB_7_PIN_LOW      GPIO_ResetBits(KB_7_GPIO, KB_7_GPIO_PIN)

#define KB_8_PIN_HIGH      GPIO_SetBits(KB_8_GPIO, KB_8_GPIO_PIN)
#define KB_8_PIN_LOW      GPIO_ResetBits(KB_8_GPIO, KB_8_GPIO_PIN)



#endif
#endif
//==========================Battery ADC=======================
#define BAT_DET_GPIO                        GPIOC
#define BAT_DET_GPIO_PIN                GPIO_Pin_1
#define BAT_DET_GPIO_REMAP          GPIO_Remap_2
#define BAT_DET_ADC_CHANNEL      ADC_CHANNEL_1

#define BAT_CHRG_GPIO                     GPIOC
#define BAT_CHRG_GPIO_PIN              GPIO_Pin_6
#define BAT_CHRG_GPIO_REMAP        GPIO_Remap_1


#define BAT_ADC_REF_VOL_VALUE      1880
#define BAT_R_L                            100
#define BAT_R_H                           200
//===========================ADC===============================
#define ADC_PREEMPTION_PRIORITY    5
#define ADC_SUB_PRIORITY                     0




#define BAT_R_L                            100
#define BAT_R_H                           200
//===========================ADC===============================
#define ADC_PREEMPTION_PRIORITY    5
#define ADC_SUB_PRIORITY                     0

//==========================LED Control===========================
#if (LED_CONTROL_ENABLE == 1)
#define LED1_GPIO              GPIOB
#define LED1_GPIO_PIN      GPIO_Pin_0
#define LED1_PIN_HIGH            GPIO_SetBits(LED1_GPIO, LED1_GPIO_PIN) 
#define LED1_PIN_LOW             GPIO_ResetBits(LED1_GPIO, LED1_GPIO_PIN) 

#define LED2_GPIO              GPIOB
#define LED2_GPIO_PIN      GPIO_Pin_1
#define LED2_PIN_HIGH            GPIO_SetBits(LED2_GPIO, LED2_GPIO_PIN) 
#define LED2_PIN_LOW             GPIO_ResetBits(LED2_GPIO, LED2_GPIO_PIN) 

#define LED3_GPIO              GPIOG
#define LED3_GPIO_PIN      GPIO_Pin_14
#define LED3_PIN_HIGH            GPIO_SetBits(LED3_GPIO, LED3_GPIO_PIN) 
#define LED3_PIN_LOW             GPIO_ResetBits(LED3_GPIO, LED3_GPIO_PIN) 

#define LED4_GPIO              GPIOE
#define LED4_GPIO_PIN      GPIO_Pin_11
#define LED4_PIN_HIGH            GPIO_SetBits(LED4_GPIO, LED4_GPIO_PIN) 
#define LED4_PIN_LOW             GPIO_ResetBits(LED4_GPIO, LED4_GPIO_PIN) 
#endif

#else

#endif

#endif







