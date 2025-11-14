#ifndef MHSMCU_USB
#define MHSMCU_USB

#ifdef __cplusplus
extern "C"
{
#endif

#include <stdint.h>



#define COMM_OK			     0x00
#define COMM_OVR_ERR	     0x01	// overrun error
#define COMM_PRT_ERR	     0x02	//  parity error
#define COMM_FRM_ERR	     0x03	//  framing error
#define COMM_OVF_ERR	     0x04	//  overflow error
#define COMM_OTR_ERR	     0x05	//  others error
#define COMM_PARAM_ERR	 	 0xf0
#define COMM_OPEN_ERR		 0xf1	//not opened
#define COMM_TIMEOUT_ERR	 0xf2	//timeout error



#define USB_RECV_BUF_SIZE      (64*100)

typedef struct
{
	/** Read data buffer */
	unsigned char								buffer[USB_RECV_BUF_SIZE];
	/** Relative offset on next free room for data to receive */
	unsigned int								ofst_free;
	/** Relative offset on last data to read */
	unsigned int								ofst_last;

} t_usb_context;


int Usb_Init(void);
unsigned char UsbReset(void);
int UsbPortCheck(void);
int UsbSend(unsigned char *data, unsigned short len);
unsigned char UsbPortRecv(unsigned char * ch,unsigned long ms);

#endif

