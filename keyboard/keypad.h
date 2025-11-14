#ifndef  _KEYPAD_H_
#define  _KEYPAD_H_

#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD


//Defined for input key values
#define KEYF1            0x01
#define KEYF2            0x02
#define KEYF3            0x03
#define KEYF4            0x04
#define KEYF5            0x09
#define KEYF6            0x0a

#define KEY1             0x31
#define KEY2             0x32
#define KEY3             0x33
#define KEY4             0x34
#define KEY5             0x35
#define KEY6             0x36
#define KEY7             0x37
#define KEY8             0x38
#define KEY9             0x39
#define KEY0             0x30
#define KEY00            0x4f
#define KEYBLANK     0x20
#define KEYPOINT      0x2e
#define KEYCLEAR         0x08
#define KEYALPHA         0x07
#define KEYUP            0x05
#define KEYDOWN          0x06
#define KEYFN            0x15
#define KEYMENU          0x14
#define KEYENTER         0x0d
#define KEYCANCEL        0x1b
#define KEYBACKSPACE     0x1c
#define KEYPRINTERUP     0x1d
#define F1				 0x1e
#define F2				 0x1f
#define F3				 0x20
#define F4				 0x21
#define NOKEY            0xff

#define KB_NoKey_Err        (14)
#define KB_InputPara_Err    (10)
#define KB_InputTimeOut_Err (11)
#define KB_UserCancel_Err   (12)
#define KB_UserEnter_Exit   (13)

#define CAN_ENTER_EXIT     0x80
#define IS_FONT_WIDTH_8    0x40
#define CAN_INPUT_NUMBER   0x20
#define CAN_INPUT_CHAR     0x10
#define CAN_INPUT_PASSWORD 0x08
#define IS_FLUSH_LEFT      0x04
#define CAN_INPUT_DECIMAL  0x02
#define DISPLAY_NOT_REVER  0x01
#define BIG_STRING_NUM   49
#define SMALL_STRING_NUM  49


void s_KbInit(void);
int Lib_KbCheck(void);
unsigned char Lib_KbGetCh(void);
void Lib_KbFlush(void);


int Lib_KbGetStr(unsigned char *str,unsigned char minlen, unsigned char maxlen,unsigned char mode,unsigned int timeoutsec);
int s_KbGetStrPwd(unsigned char *strOutPwd, unsigned char byMinLen, unsigned char byMaxLen, unsigned char byMode,unsigned int dwTimeOut10ms);
void s_DisplayPwd(unsigned char x, unsigned char y, unsigned char byMode, unsigned char byLen,unsigned char *buf, unsigned char byClearLastFlag);
void ClearString(unsigned char x, unsigned char y,  unsigned char byMode);



#endif

#endif

