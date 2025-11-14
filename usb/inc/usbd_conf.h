/************************ (C) COPYRIGHT Megahuntmicro *************************
 * File Name            : usbd_conf.h
 * Author               : Megahuntmicro
 * Version              : V1.0.0
 * Date                 : 21-October-2014
 * Description          : USB Device configuration file
 *****************************************************************************/

#ifndef __USBD_CONF__H__
#define __USBD_CONF__H__

#include "usb_conf.h"

/* USB Device Config Start */
#define USBD_CFG_MAX_NUM 1

// May be smaller than USB_OTG_MAX_EP_COUNT, define it as needed
#define USBD_ITF_MAX_NUM USB_OTG_MAX_EP_COUNT

#define USB_MAX_STR_DESC_SIZ 64

#define USBD_SELF_POWERED
/* USB Device Config End */



#if CONFIG_USB_DEVICE_VCP
/* VCP Config Start */
#define CDC_IN_EP                0x82 // Endpoint for data IN
#define CDC_OUT_EP               0x02 // Endpoint for data OUT
#define CDC_DATA_MAX_PACKET_SIZE 64   // Endpoint IN & OUT Packet size

#define CDC_CMD_PACKET_SIZE 8 // Control Endpoint Interface Class Request Packet size
// #define CDC_CMD_EP 0x81      // Endpoint for cmd IN, Undef this tag will save one endpoint, but some host device may not support

#define CDC_IN_FRAME_INTERVAL 5    // Number of frames between AsynchXfer
#define CDC_APP_TX_DATA_SIZE  1024 // IN buffer
#define CDC_APP_RX_DATA_SIZE  1024 // OUT buffer

#define APP_FOPS VCPHandle
/* VCP Config End */
#endif // CONFIG_USB_DEVICE_VCP



#endif //__USBD_CONF__H__

/************************ (C) COPYRIGHT 2014 Megahuntmicro ****END OF FILE****/
