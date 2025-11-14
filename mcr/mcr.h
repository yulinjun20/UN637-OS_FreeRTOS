#ifndef _MCR_H
#define _MCR_H

#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (MSR_ENABLE == 1)



#define SET 0x53
#define READ 0x52
#define NONE 0x00
#define STX 0x02
#define ETX 0x03

#define ACK 0x06
#define NAK 0x15

#define  MCR_NOTSWIPED  (-3000)
#define  MCR_CallTimeInte_Err  (-3010)
#endif

#endif

#endif /* _MCR_H */

