#ifndef _USER_FATFS_H_
#define _USER_FATFS_H_

#define FAT_FS_START    0x500000U
#define FAT_FS_END      0x7fffffU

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
