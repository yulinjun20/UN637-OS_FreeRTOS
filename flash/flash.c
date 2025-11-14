#include "MyCustomConfig.h"

#ifdef MH1903_MY_CUSTOM_BUILD

#if (FLASH_ENABLE == 1)

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mhscpu.h"
#include "mhscpu_it.h"
#include "mhscpu_cache.h"
#include "user.h"
#include "flash.h"



typedef enum
{
	DATA_TYPE_ALL_ZERO = 0x0,
	DATA_TYPE_ALL_ONE,
	DATA_TYPE_A5A5A5A5,
	DATA_TYPE_ADDRESS_SELF,
    DATA_TYPE_00TOFF,
}FLASH_TEST_DATA_TYPE;

static unsigned char mh_buffer[4096];

#define IS_FLASH_ADDRESS(ADDRESS) (((ADDRESS) > FLASH_START_ADDR - 1) && ((ADDRESS) < FLASH_START_ADDR + FLASH_SIZE_BYTES))


int flash_init()
{
	return 0;
}

void DataPrintf(void *buf, uint32_t bufsize)
{
	uint32_t i = 0;
	uint8_t *pBuf = (uint8_t *)buf;
	
	if (0 != bufsize)
	{
		for (i = 0; i < bufsize; i++)
		{
			if (0 != i && 0 == i%16)
			{
				printf(" \r\n");			
			}

			printf("%02X ", pBuf[i]);
		}
	}
	printf("\n");
}
/*
static int DataCheck(void *src, void *dst, uint32_t size)
{
	uint8_t *pSrc = (uint8_t *)src, *pDst = (uint8_t *)dst;
	
	if (memcmp(pDst, pSrc, size))
	{
		DataPrintf(pDst, size);
		return -1;
	}

	return 0;
}

static int DataCheckReverse(void *src, void *dst, uint32_t size)
{
	uint32_t i;
	uint8_t *pSrc = (uint8_t *)src, *pDst = (uint8_t *)dst;

	for (i = size - 1; i > 0; i--)
	{
		if (pSrc[i] != pDst[i])
		{
			return -1;
		}
	}
	
	return 0;
}
*/

//static unsigned char mh_buffer[4096];
void WordToBytes(WORD *pdwIn, int iLen, BYTE *pbyOut)
{
    int i;

    for (i=0; i<iLen; i++)
    {
        pbyOut[i*2  ] = (BYTE)(pdwIn[i]>>8);
        pbyOut[i*2+1] = (BYTE)(pdwIn[i]);
    }
}

void ByteToWord(BYTE *pbyIn, int iLen, WORD *pdwOut)
{
    int i;
    for (i=0; i<iLen; i+=2)
    {
        pdwOut[i/2] = pbyIn[i]*256+pbyIn[i+1];
   
    }
}
void ByteToDword(BYTE *pbyIn, uint32_t iLen, DWORD *pdwOut)
{
    uint32_t i;
    for (i=0; i<iLen; i+=4)
    {
        pdwOut[i/4] = (pbyIn[i]*256+pbyIn[i+1])*65536
            +pbyIn[i+2]*256+pbyIn[i+3];
    }
}

void DwordToBytes(DWORD *pdwIn, uint32_t iLen, BYTE *pbyOut)
{
    uint32_t i;

    for (i=0; i<iLen; i++)
    {
        pbyOut[i*4  ] = (BYTE)(pdwIn[i]>>24);
        pbyOut[i*4+1] = (BYTE)(pdwIn[i]>>16);
        pbyOut[i*4+2] = (BYTE)(pdwIn[i]>>8);
        pbyOut[i*4+3] = (BYTE)pdwIn[i];
    }
}
unsigned char toupper(unsigned char c)
{
	if((c >= 'a') && (c <= 'z'))
	c = c - ('a' - 'A');
	return c;
}
/*------------------------------------------------
         Two ASCII Bytes to One Hex Byte
 ------------------------------------------------*/
void vTwoOne(unsigned char *in, unsigned short in_len, unsigned char *out)
{
    unsigned char tmp;
    unsigned short i;

    for(i=0;i<in_len;i+=2)
    {
        tmp = in[i];
        if(tmp > '9')
            tmp = toupper(tmp) - ('A' - 0x0A);
        else
            tmp &= 0x0f;
        tmp <<= 4;
        out[i/2]=tmp;

        tmp=in[i+1];
        if(tmp>'9')
            tmp = toupper(tmp) - ('A' - 0x0A);
        else
            tmp &= 0x0f;
        out[i/2]+=tmp;
    }
}

/*--------------------------------------------
        One Hex Byte To Two Ascii Bytes
 ----------------------------------------------*/

void vOneTwo(unsigned char *in, unsigned short lc, unsigned char *out)
{
    unsigned char ucHexToChar[17];
    unsigned short nCounter;

    memcpy(ucHexToChar,"0123456789ABCDEF",16);
    for(nCounter = 0; nCounter < lc; nCounter++)
    {
        out[2*nCounter]   = ucHexToChar[(in[nCounter] >> 4)];
        out[2*nCounter+1] = ucHexToChar[(in[nCounter] & 0x0F)];
    }
    return;
}
int eraseFlashPage(int pageAddress)
{
#if (WDT_ENABLE == 1)
    WDT_ReloadCounter();
#endif
    printf("erase:0x%08x\r\n", pageAddress);
    FLASH_EraseSector(FLASH_START_ADDR + pageAddress);
    return 0;
}
int flash_erase(uint32_t page)
{
#if (WDT_ENABLE == 1)
    WDT_ReloadCounter();
#endif
    FLASH_EraseSector(FLASH_START_ADDR + page*FLASH_PAGE_SIZE);
    return 0;
}
int flash_write( uint32_t addr, uint8_t *data, uint32_t size)
{
#if (WDT_ENABLE == 1)
        WDT_ReloadCounter();
#endif

    printf("write:0x%08x\r\n", addr);
    FLASH_ProgramPage(FLASH_START_ADDR + addr, size, data);	
    return 0;
}

int flash_read(uint8_t *data, uint32_t addr, uint32_t size )
{
    CACHE_CleanAll(CACHE);
	printf("read:0x%08x\r\n", addr);
    memcpy(data,(uint8_t *)(FLASH_START_ADDR + addr),size);
    return 0;
}

int flash_write_witherase( uint32_t u32Addr, uint8_t *data, uint32_t len)
{
    uint32_t Page;
    uint32_t PageOffSet;
//    uint32_t i;
    uint32_t remain_len;
    uint32_t size;
    uint8_t *p;
    int iRet;
    
    p = data;
    if (0 == len)
    {
        return 0;
    }
    
    assert_param((IS_FLASH_ADDRESS(FLASH_START_ADDR + u32Addr) && IS_FLASH_ADDRESS(FLASH_START_ADDR + u32Addr + len - 1)));
//  assert_param(0 == (u32Addr & 0x03));
    
   
    remain_len = len;
    size = 0;
    Page = u32Addr / FLASH_IAP_PAGE_SIZE;
    PageOffSet = u32Addr % FLASH_IAP_PAGE_SIZE;
    
    memset(mh_buffer, 0xff, sizeof(mh_buffer));
    flash_read(mh_buffer, Page * FLASH_IAP_PAGE_SIZE, FLASH_IAP_PAGE_SIZE);
    if(remain_len >= (FLASH_IAP_PAGE_SIZE - PageOffSet))
    {
        size = FLASH_IAP_PAGE_SIZE - PageOffSet;
    }
    else
    {
        size = remain_len;
    }
    
    memcpy(&mh_buffer[PageOffSet], p, size); 
    
    iRet = flash_erase(Page);
    if(iRet)
    {
         return iRet;
    }
    iRet = flash_write(Page * FLASH_IAP_PAGE_SIZE, mh_buffer, FLASH_IAP_PAGE_SIZE);
    if(iRet)
    {
         return iRet;
    }
    
    remain_len = remain_len - size;
    p += size;

    Page++;
    PageOffSet = 0;
    while(remain_len >= FLASH_IAP_PAGE_SIZE)
    {
        memcpy(&mh_buffer[0], p, FLASH_IAP_PAGE_SIZE);
        iRet = flash_erase(Page);
        if(iRet)
        {
             return iRet;
        }
        iRet = flash_write(Page * FLASH_IAP_PAGE_SIZE, mh_buffer, FLASH_IAP_PAGE_SIZE);
        if(iRet)
        {
             return iRet;
        }
        remain_len -= FLASH_IAP_PAGE_SIZE; 
        p = p + FLASH_IAP_PAGE_SIZE;

        Page++;
        PageOffSet = 0;
    }
    
    if(remain_len)
    {
        memset(mh_buffer, 0xff, sizeof(mh_buffer));
        flash_read(mh_buffer, Page * FLASH_IAP_PAGE_SIZE, FLASH_IAP_PAGE_SIZE);
        memcpy(&mh_buffer[0], p, remain_len);
        iRet = flash_erase(Page);
        if(iRet)
        {
           return iRet;
        }
        iRet = flash_write(Page * FLASH_IAP_PAGE_SIZE, mh_buffer, FLASH_IAP_PAGE_SIZE);
        if(iRet)
        {
           return iRet;
        }
    }
    
    return 0;
}

#endif

#endif

