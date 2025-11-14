#include <stdlib.h>
#include <stdio.h>
#include "Uart.h"
#include "mhscpu.h"

#include "usbd_core.h"
#include "usbd_desc.h"
#include "usbd_hid_core.h"
#include "usbd_usr.h"
#include "usb_otg.h"
#include "usbd_cdc_vcp.h"

#include "USBBSP.h"
#include "usbd_usr.h"

#include "USBBSP.h"
#include "usb.h"


void print_xxx(void);


//uint8_t TestBuf[256];

uint8_t USB_open_flag = 0;
int Usb_Init(void)
{
	uint16_t i = 0;
	uint8_t ch;

	NVIC_InitTypeDef   NVIC_InitStructure;
	USBPHY_CR1_TypeDef usbphy_cr1;

	if (USB_open_flag == 1)
	{
		return 0;
	}
	
  //---------------------------------------------------------
#if CONFIG_MHSCPU_MH1903
  /*   SYSCTRL_SYSCLKSourceSelect(SELECT_INC12M);
     SYSCTRL_PLLConfig(SYSCTRL_PLL_204MHz);
     SYSCTRL_PLLDivConfig(SYSCTRL_PLL_Div2);
     SYSCTRL_HCLKConfig(SYSCTRL_HCLK_Div_None);
     SYSCTRL_PCLKConfig(SYSCTRL_PCLK_Div2);*/
#endif // CONFIG_MHSCPU_MH1903
  //---------------------------------------------------------
	SYSCTRL_AHBPeriphClockCmd(SYSCTRL_AHBPeriph_USB, ENABLE);
	SYSCTRL_AHBPeriphResetCmd(SYSCTRL_AHBPeriph_USB, ENABLE);    /* Enable USB Interrupt */
	NVIC_SetPriorityGrouping(NVIC_PriorityGroup_3);
	NVIC_InitStructure.NVIC_IRQChannel                   = USB_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority        = 1;
	NVIC_InitStructure.NVIC_IRQChannelCmd                = ENABLE;
	NVIC_Init(&NVIC_InitStructure);
	USB_OTG_BSP_mDelay(200);
	usbphy_cr1.d32                   = MHSCPU_READ_REG32(&SYSCTRL->USBPHY_CR1);
	usbphy_cr1.b.commononn           = 0;
	usbphy_cr1.b.stop_ck_for_suspend = 0;
	MHSCPU_WRITE_REG32(&SYSCTRL->USBPHY_CR1, usbphy_cr1.d32);
	memset(&USBDev, 0x00, sizeof(USBDev));
	USBD_Init(&USBDev, USB_OTG_FS_CORE_ID, &USR_desc, DeviceCallback, &USRD_cb);

  //       UsbReset();
  //  Usb_Clr_SendBusy();
	printf("usb init complete!\r\n");
	USB_open_flag = 1;
}

void Usb_DeInit(void)
{
	if(USB_open_flag == 0)
		return;
  USB_open_flag = 0;
  SYSCTRL_AHBPeriphResetCmd(SYSCTRL_AHBPeriph_USB, ENABLE);
}

/*
void UsbPortSend(unsigned char ch)
{
    uint8_t cBuf[64];
  memset(cBuf, 0, sizeof(cBuf));
  cBuf[0] = ch;
  DCD_EP_Tx (&USB_OTG_dev, HID_IN_EP, cBuf, 64);
}
*/
int UsbSend(unsigned char* data, unsigned short len)
{
  int i;

  for (i = 0; i < len; i++)
  {
    VCP_SetTxChar(data[i]);
  }

  return 0;
}

int UsbSend2(unsigned char* data, unsigned short len)
{

  return 0;
}



int UsbPortSend(unsigned char ch)
{
  VCP_SetTxChar(ch);
  return 0;
}

unsigned char UsbPortRecv(unsigned char* ch, unsigned long ms)
{
  int ret;
  int i;

  i = ms;

  while (i--)
  {
    ret = VCP_GetRxChar();

    if (ret != -1)
    {
      *ch = ret;
      return 0;
    }

    delay_ms(1);
  }

  return COMM_TIMEOUT_ERR;
}

void Dll_UsbInit(void)
{
  Usb_Init();
}

void Dll_UsbDeInit(void)
{
  Usb_DeInit();
}

int Dll_UsbCheckData(void)
{
  if (VCP_GetRxBuflen())
  {
    return 0;
  }

  return 1;
}

unsigned char UsbStatusFlag = 0;
void Dll_UsbSendByte(unsigned char ch)
{	
	if(!UsbStatusFlag)
  {
    return;
  }
	if(VCP_GetTxBuflen() > 24)
  VCP_SetTxChar(ch);
}

unsigned char Dll_UsbRecvByte(unsigned char* ch, unsigned long ms)
{
  return UsbPortRecv(ch, ms);
}

void print_xxx(void)
{
}

unsigned char UsbReset(void)
{

}




