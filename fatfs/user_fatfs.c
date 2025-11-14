#include <stdio.h>
#include <string.h>
#include "mhscpu.h"

#include "MyCustomConfig.h"

#include "ff.h"
#include "flash.h"
#include "user.h"

#include "diskio.h"
#include "user_fatfs.h"

static uint32_t FlashReadData(uint32_t addr, uint8_t *buffer, uint32_t size)
{
    if (addr > FAT_FS_END || NULL == buffer || size < 1) 
	{
        return -10;
    }

    WDT_ReloadCounter();

    CACHE_CleanAll(CACHE);
	flash_read(buffer, addr, size);

    return size;
}

int32_t FlashReadBuffer(uint32_t addr, uint8_t *buffer, uint32_t size)
{
    int32_t lastSize = size;
    int32_t len = 0;
    int32_t readBytes = 0;
	uint32_t address;
	
#if (FLASH_USE_MUTEX)
    osMutexAcquire(g_flashMutex, osWaitForever);
#endif

	address = FAT_FS_START + addr;

    while (lastSize) 
	{
        len = lastSize > FLASH_IAP_PAGE_SIZE ? FLASH_IAP_PAGE_SIZE : lastSize;
        readBytes += FlashReadData(address + readBytes, buffer + readBytes, len);
        lastSize -= len;
    }
	
#if (FLASH_USE_MUTEX)
    osMutexRelease(g_flashMutex);
#endif

    return readBytes;
}

int32_t FlashSectorErase(uint32_t addr)
{
	uint32_t address;

    address = FAT_FS_START + addr;
	
	if ((address < FAT_FS_START) || (address > FAT_FS_END))
	{
		return -10;
	}
	
	return eraseFlashPage(address);
}

static uint32_t FlashPageProgram(uint32_t addr, const uint8_t *buffer, uint32_t size)
{
	if ((addr > FAT_FS_END) || (NULL == buffer) || (size < 1)) 
	{
		return -10;
	}

	flash_write(addr, (uint8_t *)buffer, size);

	return size;
}

int32_t FlashWriteBuffer(uint32_t addr, const uint8_t *buffer, uint32_t size)
{
    int32_t writeBytes, writeCount = 0;
    uint32_t address;

#if (FLASH_USE_MUTEX)
    osMutexAcquire(g_flashMutex, osWaitForever);
#endif

    address = FAT_FS_START + addr;

    if (address % FLASH_IAP_PAGE_SIZE + size > FLASH_IAP_PAGE_SIZE) 
	{
        //across page
        writeBytes = FLASH_IAP_PAGE_SIZE - address % FLASH_IAP_PAGE_SIZE;
        FlashPageProgram(address, buffer, writeBytes);
        writeCount += writeBytes;
    }
    while (writeCount < size) 
	{
        writeBytes = size - writeCount > FLASH_IAP_PAGE_SIZE ? FLASH_IAP_PAGE_SIZE : size - writeCount;
        FlashPageProgram(address + writeCount, buffer + writeCount, writeBytes);
        writeCount += writeBytes;
    }
	
#if (FLASH_USE_MUTEX)
    osMutexRelease(g_flashMutex);
#endif
    return writeCount;
}



int Flash_disk_initialize(void)
{
    printf("Flash_disk_initialize\r\n");
    return RES_OK;
}

int Flash_disk_read(
    BYTE *buff,     /* Data buffer to store read data */
    LBA_t sector,   /* Start sector in LBA */
    UINT count      /* Number of sectors to read */
)
{
    printf("Flash_disk_read\r\n");
    for (uint16_t i = 0; i < count; i++) 
	{
        FlashReadBuffer((sector + i) * FLASH_IAP_PAGE_SIZE, buff + i * FLASH_IAP_PAGE_SIZE, FLASH_IAP_PAGE_SIZE);
    }

    return RES_OK;
}

int Flash_disk_write(
    const BYTE *buff, /* Data to be written */
    LBA_t sector,       /* Start sector in LBA */
    UINT count          /* Number of sectors to write */
)
{
    printf("Flash_disk_write\r\n");
    for (uint16_t i = 0; i < count; i++) 
	{
        FlashSectorErase((sector + i) * FLASH_IAP_PAGE_SIZE);
        FlashWriteBuffer((sector + i) * FLASH_IAP_PAGE_SIZE, buff + i * FLASH_IAP_PAGE_SIZE, FLASH_IAP_PAGE_SIZE);
    }

    return RES_OK;
}


/*
int  Lib_FileOpen(char* filename, BYTE mode)
{
  int fd;
  BYTE attr[2];

  if (mode < 0 || mode > 3)       //9.1.4
  {
    FileErrno = BINVALID_MODE;
    errno = FILE_INVALID_MODE;
    return FILE_INVALID_MODE;
  }

  attr[0] = g_byCurAppNum;
  attr[1] = 0x04;
  fd = s_open(filename, mode, attr);

  return fd;
}
*/


//=========================================

static FATFS   g_Fatfs;
static FIL     g_Fatfp;
/*
// 文件系统变量
static FATFS   fs;
static FIL     fp;
static FRESULT fres;
static UINT    fnum;
 
// 文件读写变量
BYTE    buffer[4096] = {0};
BYTE    textBuffer[] = "ABCDEFG";
uint8_t c[256]       = {0};

void TestFilesystem(void)
{
	fres = f_mount(&fs, "0:", 1);					   // 挂载文件系统
	   
	if(fres == FR_NO_FILESYSTEM) 					  // 检测是否存在文件系统
	{
		fres = f_mkfs("0:", NULL, buffer, 4096); 	  // 创建文件系统
		if(fres == FR_OK)							  // 判断是否创建成功
		{
			printf("FATFS has been mkf\n");
			fres = f_mount(NULL, "0:", 0);			  // 卸载文件系统
			fres = f_mount(&fs,	"0:", 1);			  // 重新挂载文件系统
		}
		else 										  // 创建失败
		{
			printf("FATFS mkf filed: %d\n", fres);
			while(1) 								  // 死循环
			{
			}			   
		}
	}
	else if(fres != FR_OK)							  // 挂载失败
	{
		printf("mount ERROR:%d\n", fres);
		while(1) 									  // 死循环
		{
		}
	}
	else 												   // 挂载成功
	{
		printf("mount OK\n");
	}
	   	
	fres = f_open(&fp, "0:ABC.txt", FA_CREATE_ALWAYS | FA_WRITE);  // 创建文件					   
	if(fres == FR_OK)								  // 判断是否创建成功
	{
		printf("File open is OK\n");
	}
	fres = f_write(&fp, "ABCDEFG", 7, &fnum);		// 写入数据
	printf("f_write: fres=%d, fnum=%d\r\n", fres, fnum);
	if(fres == FR_OK)								  // 判断是否写入成功
	{
		printf("File write is OK\n");
	}
	else 												   // 写入失败
	{
		printf("%d\n", fres);
	}
	f_close(&fp);										 // 关闭文件
	if(fres == FR_OK)								  // 判断是否关闭成功
	{
		printf("File close is OK\n");
	}
	else 												   // 关闭失败
	{
		printf("%d\n", fres);
	}
	fres = f_unmount("0:");							  // 卸载文件系统				 

	fres = f_mount(&fs,"0:",1);						  // 重新挂载文件系统
	fres = f_open(&fp, "0:ABC.txt", FA_OPEN_EXISTING | FA_READ);   // 打开文件
	if(fres == FR_OK)								  // 判断是否打开成功
	{
		printf("File open is OK\n");
	}
	else 												   // 打开失败
	{
		printf("%d\n", fres);
	}
	fres = f_read(&fp, c, 7, &fnum); 				// 读取文件内容
	if(fres == FR_OK)								  // 判断是否读取成功
	{
		printf("File read is OK\n");
		printf("%s\n", c);
	}
	else 												   // 读取失败
	{
		printf("%d\n", fres);
	}
	
	f_close(&fp);										 // 关闭文件
	fres = f_unmount("0:");							  // 卸载文件系统
	if(fres == FR_OK)								  // 判断是否卸载成功
	{
		printf("unmount OK\n");
	}
	   
	while (1)
	{	   
		delay_ms(500);
	}
}

void Test_MountFilesystem(void)
{
	fres = f_mount(&fs, "0:", 1);					   // 挂载文件系统
	printf("f_mount: fres=%d\r\n", fres);	   
	if(fres == FR_NO_FILESYSTEM)					  // 检测是否存在文件系统
	{
		fres = f_mkfs("0:", NULL, buffer, 4096);	  // 创建文件系统
		if(fres == FR_OK)							  // 判断是否创建成功
		{
			printf("FATFS has been mkf\n");
			fres = f_mount(NULL, "0:", 1);			  // 卸载文件系统
			printf("unmount:fres=%d\r\n", fres);
			fres = f_mount(&fs, "0:", 1);			  // 重新挂载文件系统
			printf("remount:fres=%d\r\n", fres);
		}
		else										  // 创建失败
		{
			printf("FATFS mkf filed: %d\n", fres);
			while(1)								  // 死循环
			{
			}			   
		}
	}
	else if(fres != FR_OK)							  // 挂载失败
	{
		printf("mount ERROR:%d\n", fres);
		while(1)									  // 死循环
		{
		}
	}
	else												   // 挂载成功
	{
		printf("mount OK\n");
	}
}


void TestFileAreaFlash(void)
{
    uint32_t address;
	int i;
	
	address = FAT_FS_START;
	eraseFlashPage(address);
	for(i = 0; i < 4096; i++)
	{
       buffer[i] = i;
	}
	flash_write(address, buffer, 4096);
	printf("address=0x%08x\r\n", address);
	flash_read(buffer, address, 4096);
	for(i = 0; i < 256; i++)
	{
        printf("%02x ", buffer[i]);
	}
	printf("\r\n");

    address = FAT_FS_START + 0x100000;
	eraseFlashPage(address);
	for(i = 0; i < 4096; i++)
	{
       buffer[i] = i;
	}
	flash_write(address, buffer, 4096);
	printf("address=0x%08x\r\n", address);
	flash_read(buffer, address, 4096);
	for(i = 0; i < 256; i++)
	{
        printf("%02x ", buffer[i]);
	}
	printf("\r\n");

	
	address = FAT_FS_START + 0x200000;
	eraseFlashPage(address);
	for(i = 0; i < 4096; i++)
	{
       buffer[i] = i;
	}
	flash_write(address, buffer, 4096);
	printf("address=0x%08x\r\n", address);
	flash_read(buffer, address, 4096);
	for(i = 0; i < 256; i++)
	{
		printf("%02x ", buffer[i]);
	}
	printf("\r\n");
}
*/

#if 1
static void FatfsError(FRESULT errNum)
{
    const char *str =
        "OK\0" "DISK_ERR\0" "INT_ERR\0" "NOT_READY\0" "NO_FILE\0" "NO_PATH\0"
        "INVALID_NAME\0" "DENIED\0" "EXIST\0" "INVALID_OBJECT\0" "WRITE_PROTECTED\0"
        "INVALID_DRIVE\0" "NOT_ENABLED\0" "NO_FILE_SYSTEM\0" "MKFS_ABORTED\0" "TIMEOUT\0"
        "LOCKED\0" "NOT_ENOUGH_CORE\0" "TOO_MANY_OPEN_FILES\0" "INVALID_PARAMETER\0";
    FRESULT i;

    for (i = FR_OK; i != errNum && *str; i++) {
        while (*str++) ;
    }
    printf("errNum = %u FR_%s\n", (UINT)errNum, str);
}
#else

int FatfsError(FRESULT errNum)
{
    switch(errNum)
    {
		case FR_OK:
			return 0;
			break;
		case FR_NO_FILE:
		case FR_NO_PATH:
		case FR_INVALID_NAME:
		case FR_INVALID_OBJECT:
			return FILE_NOTEXIST;
			break;
		case FR_EXIST:
			return FILE_EXIST;
			break;
		case FR_WRITE_PROTECTED:
			return FILE_WRITE_ERR;
			break;
		case FR_INVALID_DRIVE:
			return FILE_INVALID_HANDLE;
			break;
		case FR_DENIED:
		case FR_LOCKED:
			return FILE_NO_PERMISSION;
			break;
		case FR_NO_FILESYSTEM:
			return FILE_NO_FILESYS;
			break;
		case FR_MKFS_ABORTED:
			return FILE_FS_CORRUPT;
			break;
		case FR_NOT_ENOUGH_CORE:
			return FILE_MEM_OVERFLOW;
			break;
		case FR_TOO_MANY_OPEN_FILES:
			return FILE_TOO_MANY_FILES;
			break;
		case FR_INVALID_PARAMETER:
			return FILE_INVALID_PARA;
			break;
		case FR_NOT_ENABLED:
			return FILE_END_OVERFLOW;
			break;
		
	}
	
	return errNum;
}
#endif

int FatfsMount(void)
{
	FRESULT fres;
//	FATFS   fs;

	fres = f_mount(&g_Fatfs, "0:", 1);					   // 挂载文件系统
	printf("f_mount: fres=%d\r\n", fres);	   
	if(fres == FR_NO_FILESYSTEM)					  // 检测是否存在文件系统
	{
	    BYTE buffer[FF_MAX_SS];
		fres = f_mkfs("0:", NULL, buffer, 4096);	  // 创建文件系统
		if(fres == FR_OK)							  // 判断是否创建成功
		{
			printf("FATFS has been mkf\n");
			fres = f_mount(NULL, "0:", 1);			  // 卸载文件系统
			printf("unmount:fres=%d\r\n", fres);
			fres = f_mount(&g_Fatfs, "0:", 1);			  // 重新挂载文件系统
			printf("remount:fres=%d\r\n", fres);
			if(fres == FR_OK)
			{
                return 0;
			}
			return fres;
		}
		else										  // 创建失败
		{
			printf("FATFS mkf filed: %d\n", fres);
			return fres;
		//	while(1)								  // 死循环
			{
			}			   
		}
	}
	else if(fres != FR_OK)							  // 挂载失败
	{
		printf("mount ERROR:%d\n", fres);
		return fres;
		//while(1)									  // 死循环
		{
		}
	}
	else												   // 挂载成功
	{
		printf("mount OK\n");
		return 0;
	}

    return fres;
}


/*
int  Lib_FatfsOpen(char* filename, BYTE mode)
{
	FRESULT fres;
	FIL     fp;
	uint8_t f_mode;

	if (mode < 0 || mode > 3)		//9.1.4
	{
		return FILE_INVALID_MODE;
	}

	if(mode == 0)//  read only
	{
       f_mode = FA_OPEN_EXISTING | FA_READ;
	}
	else if(mode == 1)
	{
		f_mode = FA_OPEN_EXISTING | FA_READ | FA_WRITE;
	}
	else if(mode == 2)
	{
		f_mode = FA_OPEN_ALWAYS | FA_READ | FA_WRITE;
	}
	else
	{
		f_mode = FA_OPEN_ALWAYS | FA_READ | FA_WRITE;
	}

	fres = f_open(&fp, filename, f_mode);  // 创建文件	
	printf("f_open:fres=%d\r\n", fres);
	if(fres == FR_OK)								  // 判断是否创建成功
	{
		printf("File open is OK\n");
		return fp;
	}

    return FatfsError(fres);
}
*/
/*
int Dll_FatfsTouchFile(FIL* fp, const char* path)
{
    FRESULT res = f_open(fp, path, FA_CREATE_ALWAYS);
    if (res) 
	{
        FatfsError(res);
        return RES_ERROR;
    }
    f_close(fp);
    return RES_OK;
}
*/
int Dll_FatfsFileOpen(FIL* fp,const char* path, BYTE mode)
{
    FRESULT res = f_open(fp, path, mode);
	if (res) 
	{
        FatfsError(res);
        return RES_ERROR;
    }
	return RES_OK;
}

int Dll_FatfsFileRead(FIL* fp, uint8_t *data, uint32_t len, uint32_t *outLen)
{
	uint32_t fileSize = 0;
	uint32_t readBytes = 0;
	uint32_t read_len;
	FRESULT res;

    fileSize = f_size(fp);
	if(len <= fileSize)
    {
        read_len = len;
	}
	else
	{
		read_len = fileSize;
	}

	res = f_read(fp, (void*)data, read_len, &readBytes);
    if (res) 
	{
        FatfsError(res);
        return RES_ERROR;
    }

	if(outLen)
	{
       *outLen = readBytes;
	}
	return RES_OK;
}

int Dll_FatfsFileWrite(FIL* fp, const uint8_t *data, uint32_t len)
{
	FRESULT res;
    UINT writeBytes;
    res = f_write(fp, (void*)data, len, &writeBytes);
    if (res) 
	{
        FatfsError(res);
        return RES_ERROR;
    }
printf("f_sync...\r\n");
	f_sync(fp);
	
	return RES_OK;
}

int Dll_FatfsFileDelete(const char* path)
{
	FRESULT res = f_unlink(path);
	
	if (res) 
	{
		FatfsError(res);
		return RES_ERROR;
	}

	printf("delete %s success\r\n", path);
	return RES_OK;
}

int Dll_FatfsFileExist(const char* path)
{
	FILINFO fno;
	FRESULT res;
	res = f_stat(path, &fno);
	if (res) 
	{
		FatfsError(res);
		return RES_ERROR;
	}

	printf("file %s already exist\r\n", path);
	return RES_OK;
}


int Dll_FatfsGetFree(uint32_t *Totol_Sector, uint32_t *Free_Sector)
{
	FATFS *fs;
	DWORD fre_clust, fre_sect, tot_sect;
	FRESULT res;

	/* Get volume information and free clusters of drive 1 */
	res = f_getfree("0:", &fre_clust, &fs);
	if(res == FR_OK)
	{
		/* Get total sectors and free sectors */
		tot_sect = (fs->n_fatent - 2) * fs->csize;
		fre_sect = fre_clust * fs->csize;

		/* Print the free space (assuming 4096 bytes/sector) */
		printf("%10lu KiB total drive space.\n%10lu KiB available.\n", tot_sect *4, fre_sect * 4); 

		if(Totol_Sector)
		{
            *Totol_Sector = tot_sect;// * 4 * 1024;
		}

		if(Free_Sector)
		{
            *Free_Sector = fre_sect;// * 4 * 1024;
		}
		return RES_OK;
	}
	else
	{
		printf("f_getfree failed: fres=%d\r\n", res);
	}

    FatfsError(res);
	return RES_ERROR;
}


uint32_t Dll_FatfsFileGetSize(FIL* fp)
{
	uint32_t file_size;

	file_size = f_size(fp);
	printf("f_size:%d\r\n", file_size);
		
    return file_size;
}

int Dll_FatfsFileClose(FIL* fp)
{
    FRESULT res;
	res = f_close(fp);
	if (res) 
	{
		FatfsError(res);
		return RES_ERROR;
	}
	return RES_OK;
}

int Dll_FatfsFileLseek(FIL* fp, long offset)
{
    FRESULT res;
	
	res = f_lseek(fp, offset);	
	
	if (res) 
	{
		FatfsError(res);
		return RES_ERROR;
	}
	return RES_OK;
}

uint32_t Dll_FatfsFileCurrentRWPointer(FIL* fp)
{
	uint32_t rw_ptr;
    rw_ptr = f_tell(fp);
	return rw_ptr;
}


#define FILE_NAME "ABC.txt"

#if 0
void TestFileSystem_Menu(void)
{
	unsigned char ch;
	int i;
	uint32_t address;
	uint32_t len;
	uint8_t file_buf[4096];

	while(1)
	{

		printf("\r\n");
		printf("=====================================\r\n");
		printf("   1-Erase File Areas 		  2-Test File Areas	   \r\n");
		printf("   3-Test mount filesystem		  4-f_write	 \r\n");
		printf("   5-f_read 	      6-f_unmount	 \r\n");
		printf("   7-f_getfree		  8-f_unlink	 \r\n");
		printf("   9-Test KB		  0-Test swi	 \r\n");

		printf("=====================================\r\n");
		ch=s_getkey(MY_DEBUG_COM);
		printf("ch = %02x\r\n", ch);
	    switch(ch)
	    {
			case '1':
			{
	            printf("Erase File Areas...\r\n");
				for(address = FAT_FS_START; address < FAT_FS_END; address = address + 4096)
				{
	                eraseFlashPage(address);
				}
				printf("Erase File Areas OK\r\n");
			}
			break;

			case '2':
			{
	            printf("Test File Areas...\r\n");
				TestFileAreaFlash();
			}
			break;

			case '3':
			{
				printf("Test mount filesystem...\r\n");
				Test_MountFilesystem();
			}
			break;

			case '4':
			{
				fres = f_open(&fp, FILE_NAME, FA_OPEN_ALWAYS | FA_WRITE);  // 创建文件	
				printf("f_open:fres=%d\r\n", fres);
				if(fres == FR_OK)								  // 判断是否创建成功
				{
					printf("File open is OK\n");
				}

                len = f_size(&fp);
				f_lseek(&fp, len);

				for(i = 0; i < 4096; i++)
				{
                     file_buf[i] = i;
				}

				fres = f_write(&fp, file_buf, 1024, &fnum);		// 写入数据
				printf("f_write: fres=%d, fnum=%d\r\n", fres, fnum);
				if(fres == FR_OK)								  // 判断是否写入成功
				{
					printf("File write is OK\n");
				}
				else												   // 写入失败
				{
					printf("%d\n", fres);
				}
				f_close(&fp);
			}
			break;

			case '5':
			{
				fres = f_open(&fp, FILE_NAME, FA_OPEN_EXISTING | FA_READ);   // 打开文件
				printf("f_open:fres=%d\r\n", fres);
				if(fres == FR_OK)								  // 判断是否打开成功
				{
					printf("File open is OK\n");
				}
				else 												   // 打开失败
				{
					printf("%d\n", fres);
				}

				len = f_size(&fp);
				printf("f_size:%d\r\n", len);
				fres = f_read(&fp, file_buf, len, &fnum); 				// 读取文件内容
				if(fres == FR_OK)								  // 判断是否读取成功
				{
					printf("File read is OK\n");
				//	printf("%s\n", c);
				    for(i = 0; i < fnum; i++)
				    {
                        printf("%02x", file_buf[i]);
					}
					printf("\r\n");
				}
				else 												   // 读取失败
				{
					printf("%d\n", fres);
				}
				
				f_close(&fp);	

			}
			break;

			case '6':
			{
				fres = f_unmount("0:"); 						  // 卸载文件系统
				printf("f_unmount: fres=%d\r\n", fres);
				if(fres == FR_OK)								  // 判断是否卸载成功
				{
					printf("unmount OK\n");
				}
			}
			break;

			case '7':
			{
				FATFS *fs;
				DWORD fre_clust, fre_sect, tot_sect;

				/* Get volume information and free clusters of drive 1 */
				fres = f_getfree("0:", &fre_clust, &fs);
				if(fres == FR_OK)
				{
					/* Get total sectors and free sectors */
					tot_sect = (fs->n_fatent - 2) * fs->csize;
					fre_sect = fre_clust * fs->csize;

					/* Print the free space (assuming 4096 bytes/sector) */
					printf("%10lu KiB total drive space.\n%10lu KiB available.\n", tot_sect *4, fre_sect * 4); 
				}
				else
				{
                    printf("f_getfree failed: fres=%d\r\n", fres);
				}
			}
			break;

			case '8':
			{
                fres = f_unlink(FILE_NAME);
				if(fres == FR_OK)
				{
                     printf("Delete file OK\r\n");
				}
				else
				{
					printf("f_unlink failed: fres=%d\r\n", fres);
				}
			}
			break;

			case '9':
			{
				FILINFO fno;
    			const char *fname = FILE_NAME;
                fres = f_stat(fname, &fno);
				if(fres == FR_OK)
				{
                     printf("file exist\r\n");

					 printf("Size: %lu\n", fno.fsize);
		        printf("Timestamp: %u-%02u-%02u, %02u:%02u\n",
		               (fno.fdate >> 9) + 1980, fno.fdate >> 5 & 15, fno.fdate & 31,
		               fno.ftime >> 11, fno.ftime >> 5 & 63);
		        printf("Attributes: %c%c%c%c%c\n",
		               (fno.fattrib & AM_DIR) ? 'D' : '-',
		               (fno.fattrib & AM_RDO) ? 'R' : '-',
		               (fno.fattrib & AM_HID) ? 'H' : '-',
		               (fno.fattrib & AM_SYS) ? 'S' : '-',
		               (fno.fattrib & AM_ARC) ? 'A' : '-');
				}
				else
				{
					printf("f_stat failed: fres=%d\r\n", fres);
				}
			}
			break;

			default:
				break;
		}
	}
}
#endif

void TestMyFileSystemFunc(void)
{
	unsigned char ch;
	int i;
	uint32_t address;
	uint32_t len;
	uint8_t file_buf[8192];
    int ret;
	
	uint32_t rw_current_ptr = 0;
	uint32_t file_size;
	while(1)
	{
		printf("\r\n");
		printf("=====================================\r\n");
		printf("   1-Erase File Areas 		  2-Mount filesystem	   \r\n");
		printf("   3-Dll_FatfsFileOpen		  4-Dll_FatfsFileWrite	 \r\n");
		printf("   5-Dll_FatfsFileRead 	      6-f_unmount	 \r\n");
		printf("   7-Dll_FatfsGetFree		  8-Dll_FatfsFileDelete	 \r\n");
		printf("   9-Dll_FatfsFileExist		  A-Dll_FatfsFileLseek	 \r\n");
		printf("   B-Dll_FatfsFileCurrentRWPointer 	  C-Dll_FatfsFileClose	 \r\n");
		printf("   D-Dll_FatfsFileGetSize 	  	 \r\n");
		printf("=====================================\r\n");
		ch=s_getkey(MY_DEBUG_COM);
		printf("ch = %02x\r\n", ch);
	    switch(ch)
	    {
			case '1':
			{
	            printf("Erase File Areas...\r\n");
				for(address = FAT_FS_START; address < FAT_FS_END; address = address + 4096)
				{
	                eraseFlashPage(address);
				}
				printf("Erase File Areas OK\r\n");
			}
			break;

			case '2':
			{
				printf("Mount filesystem...\r\n");
				//Test_MountFilesystem();
				ret = FatfsMount();
				printf("FatfsMount=%d\r\n", ret);
			}
			break;

			case '3':
			{
	            printf("Dll_FatfsFileOpen...\r\n");
				//ret = f_open(&fp, FILE_NAME, FA_OPEN_ALWAYS | FA_WRITE);
				ret = Dll_FatfsFileOpen(&g_Fatfp, FILE_NAME, FA_OPEN_ALWAYS | FA_WRITE | FA_READ);
				printf("Dll_FatfsFileOpen=%d\r\n", ret);
			}
			break;

			case '4':
			{
				
				for(i = 0; i < 4096; i++)
				{
					file_buf[i] = i;
				}
				ret = Dll_FatfsFileWrite(&g_Fatfp, file_buf, 2048);
				printf("Dll_FatfsFileWrite=%d\r\n", ret);
			}
			break;

			case '5':
			{
				for(i = 0; i < 8192; i++)
				{
					file_buf[i] = 0;
				}
				ret = Dll_FatfsFileRead(&g_Fatfp, file_buf, file_size, &len);
				printf("Dll_FatfsFileRead=%d, len=%d\r\n", ret, len);
				if(ret == 0)
				{
                    for(i = 0; i < len; i++)
                    {
                        printf("%02x ", file_buf[i]);
					}
					printf("\r\n");
				}
			}
			break;

			case '6':
			{
				ret = f_unmount("0:"); 						  // 卸载文件系统
				printf("f_unmount: ret=%d\r\n", ret);
				if(ret == FR_OK)								  // 判断是否卸载成功
				{
					printf("unmount OK\n");
				}
			}
			break;

			case '7':
			{
				DWORD fre_sect, tot_sect;

				ret = Dll_FatfsGetFree(&tot_sect, &fre_sect);
				printf("Dll_FatfsGetFree: ret=%d\r\n", ret);
			}
			break;

			case '8':
			{
				
				ret = Dll_FatfsFileDelete(FILE_NAME);
				printf("Dll_FatfsFileDelete: ret=%d\r\n", ret);                
			}
			break;

			case '9':
			{
				ret = Dll_FatfsFileExist(FILE_NAME);
				printf("Dll_FatfsFileExist: ret=%d\r\n", ret);
			}
			break;

			case 'a':
			case 'A':
			{
                ret = Dll_FatfsFileLseek(&g_Fatfp, rw_current_ptr);
				printf("Dll_FatfsFileLseek: ret=%d\r\n", ret);
			}
			break;

			case 'b':
			case 'B':
			{                
                rw_current_ptr = Dll_FatfsFileCurrentRWPointer(&g_Fatfp);
				printf("Dll_FatfsFileCurrentRWPointer: rw_addr=%d\r\n", rw_current_ptr);
			}
			break;

			case 'c':
			case 'C':
			{                
                ret = Dll_FatfsFileClose(&g_Fatfp);
				printf("Dll_FatfsFileClose: ret=%d\r\n", ret);
			}
			break;

			case 'd':
			case 'D':
			{
				file_size = Dll_FatfsFileGetSize(&g_Fatfp);
                printf("Dll_FatfsFileGetSize: file_size=%d\r\n", file_size);
			}
			break;

			default:
				break;
		}
	}
}


/*
写文件后要调用f_sync函数用于更新写数据，否则如果没有调用f_close函数时写的数据将不会被保存。
挂载文件系统时，变量fs需要是全局的。
文件大小需在文件打开后才能调用。
*/

