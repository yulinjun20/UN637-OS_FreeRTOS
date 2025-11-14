#ifndef _UART_H_
#define _UART_H_

#include "MyCustomConfig.h"


#ifdef MH1903_MY_CUSTOM_BUILD
#include "mhscpu_uart.h"
#include <stdio.h>


#define OPENED	          1
#define CLOSED	          0

#define COMM_OK			     0x00
#define COMM_OVR_ERR	     0x01	// overrun error
#define COMM_PRT_ERR	     0x02	//  parity error
#define COMM_FRM_ERR	     0x03	//  framing error
#define COMM_OVF_ERR	     0x04	//  overflow error
#define COMM_OTR_ERR	     0x05	//  others error
#define COMM_PARAM_ERR	 	 0xf0
#define COMM_OPEN_ERR		 0xf1	//not opened
#define COMM_TIMEOUT_ERR	 0xf2	//timeout error

#define RECV_INT  (BIT0)
#define SEND_INT  (BIT1 | BIT7)



#if (UART_COMM_MAX > 0)
    #define COMM_MAX      UART_COMM_MAX
#else
    #define COMM_MAX      4
#endif

#if (UART_RECV_BUF_SIZE_IN_BYTES > 100)
    #define K_COBRA_LOCAL_BUF_SIZE_IN_BYTES     UART_RECV_BUF_SIZE_IN_BYTES
#else
    #define K_COBRA_LOCAL_BUF_SIZE_IN_BYTES     530
#endif

typedef struct
{
	/** Read data buffer */
	unsigned char							buffer[K_COBRA_LOCAL_BUF_SIZE_IN_BYTES];
	/** Relative offset on next free room for data to receive */
	unsigned int								ofst_free;
	/** Relative offset on last data to read */
	unsigned int								ofst_last;
} t_uart_context;


#endif

#endif
