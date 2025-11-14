#ifndef __USBBSP_H__
#define __USBBSP_H__

#include "mhscpu.h"
#include "usb_bsp.h"
#include "usb_dcd_int.h"
#include "usb_otg.h"
#include "usbd_core.h"
#include "usbd_desc.h"



#if CONFIG_USB_DEVICE_VCP
#include "usbd_cdc_vcp.h"
#undef DeviceCallback
#define DeviceCallback &USBD_CDC_cb
#endif // CONFIG_USB_DEVICE_VCP




extern USB_OTG_CORE_HANDLE USBDev;

extern void USBSetup(void);

extern void USBLoop(void);

#endif
