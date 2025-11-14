#ifndef _USER_H_
#define _USER_H_
#include <stdbool.h>

#include <stdint.h>

#define MUTEX 0


#define PCI_COM    0
#define PCI_COM_BAUD  115200

#define DEFAULT_COLOR 0x0000
#define LINE_COLOR 0x0000
#define BACKGROUND_COLOR 0xFFFF

#define BLUE_COLOR 0x051f


#define STATUSBAR_BACKGROUNDCOLOR 	0X2946//0xad55



#ifndef WORD
#define WORD unsigned short
#endif

#ifndef DWORD
#define DWORD unsigned int
#endif

#ifndef BYTE
#define BYTE unsigned char
#endif
/*
#ifndef uint32_t
#define uint32_t unsigned int
#endif

#ifndef uint16_t
#define uint16_t unsigned short
#endif

#ifndef uint8_t
#define uint8_t unsigned char
#endif
*/
#ifndef uchar
#define uchar unsigned char
#endif

#ifndef ushort
#define ushort unsigned short
#endif

#ifndef ulong
#define ulong  unsigned long
#endif

#ifndef uint
#define uint unsigned int
#endif

#ifndef NULL
#define NULL 0x0
#endif

#define BAUD_RATE  115200 // 230400//115200// 460800//

//#define PINENTRY_ON_MODULE

#define MY_DEBUG_COM  0

#define SCAN_TIMEOUT_EXTEND_TIMER         0
#define KB_INPUT_TIMOUT_EXTEND_TIMER      3
#define KB_INPUT_TIMOUT2_EXTEND_TIMER      2


#define ABS(a) ((a)>=0?(a):(-(a)))
#define   LOW_BYTE(x)   ((x)   &   0xff)
#define   HI_BYTE(x)   (((x)   >>   8)   &   0xff)
#define   LOW_WORD(x)   ((x)   &   0xffff)
#define   HI_WORD(x)   ((x)   >>   16)
#define   LOW_DWORD(x)   ((x)   &   0xffffffff)   
#define   HI_DWORD(x)   ((x)   >>   32)

#define MAKEWORD(a, b)      ((WORD)(((BYTE)(a)) | ((WORD)((BYTE)(b))) << 8))
#define MAKELONG(a, b)      ((LONG)(((WORD)(a)) | ((DWORD)((WORD)(b))) << 16))
#define LOWORD(l)           ((WORD)(l))
#define HIWORD(l)           ((WORD)(((DWORD)(l) >> 16) & 0xFFFF))
#define LOBYTE(w)           ((BYTE)(w))
#define HIBYTE(w)           ((BYTE)(((WORD)(w) >> 8) & 0xFF))

#define DECRYPT 0
#define ENCRYPT 1




#define KEY_START_ADDR   0xE0000
#define DUKPT_ADDR           0xEB000
#define KEY_BACKUP_ADDR 0xE6000

#define VND_RSA_KEY_ADDR   0xE8000 
#define SERIAL_NO     0xE9000    //SN
#define TRIGGER_FLAG_ADDR       0xEA000
#define TRIGGER_MODE     (TRIGGER_FLAG_ADDR + 20)

#define BOOTVERSION_ADDR    (1020 * 1024) 


#define BT_CUSTOM_NAME_ADDR (1012 * 1024)

#define BT_PIN_CODE_ADDR       (1008 * 1024)

#define RESET_FLAG_ADDR       (1004 * 1024)

#define SENSOR_TRIGGER_ADDR        (1000 * 1024)

#define SENSOR_TRIGGER_ON     "TRIGGER_ON"

//==========================================================

//==========================================================
/*
BPK: 64 bytes,0~15(DWORD)
0~31      AES_MMK: 32 bytes     8*4
32~47    AES_ELRCK: 16 bytes  4*4
48~55    COUNTS_PIN: 8 bytes  2*4
56~59          COUNTS_PAN: 4bytes            1*4
60~63        BPK_VALIDATE_FLAG  1*4
*/
//==========================================================
#define AES_MMK_ADDR 0
#define AES_ELRCK_ADDR 8
#define COUNTS_PIN_ADDR 12
#define COUNTS_ACCOUNT_ADDR 14



typedef struct
{
	unsigned char   Command[4]; // CLA INS  P1 P2
	unsigned short  Lc;         // P3
	unsigned char   DataIn[512];//512
	unsigned short  Le;
} APDU_SEND;

typedef struct
{
	unsigned short  LenOut;     // length of dataout 
	unsigned char   DataOut[512];
	unsigned char   SWA;
	unsigned char   SWB;
} APDU_RESP;


typedef struct
{
	unsigned char mod[256];
	unsigned short modlen;
	unsigned char exp[4];
	unsigned short explen;
}rsa_public_key_t;

typedef struct{
	unsigned char ModulLen;          //Module length
	unsigned char Modul[248];        //Module
	unsigned char ExponentLen;       //Exponent length
	unsigned char Exponent[3];       //Exponent
}PUBLIC_KEY;



//#define memset SecureMemset
//#define memcmp SecureMemcmp



//===========================================
//        Defined for file system
//
//============================================
#define   FILE_EXIST               (-8001)
#define   FILE_NOTEXIST            (-8002)
#define   FILE_MEM_OVERFLOW        (-8003)
#define   FILE_TOO_MANY_FILES      (-8004)
#define   FILE_INVALID_HANDLE      (-8005)
#define   FILE_INVALID_MODE        (-8006)
#define   FILE_NO_FILESYS          (-8007)
#define   FILE_NOT_OPENED          (-8008)
#define   FILE_OPENED              (-8009)
#define   FILE_END_OVERFLOW        (-8010)
#define   FILE_TOP_OVERFLOW        (-8011)
#define   FILE_NO_PERMISSION       (-8012)
#define   FILE_FS_CORRUPT          (-8013)
#define   FILE_INVALID_PARA        (-8014)
#define   FILE_WRITE_ERR           (-8015)
#define   FILE_READ_ERR            (-8016)
#define   FILE_NO_MATCH_RECORD     (-8017)

#define   O_RDWR                   0x01
#define   O_CREATE                 0x02

#define   FILE_SEEK_CUR            0
#define   FILE_SEEK_SET            1
#define   FILE_SEEK_END            2


#endif





