/**************************************************************************************************
 * Copyright (c) keyst.one 2020-2025. All rights reserved.
 * Description: User message defining and subscription.
 * Author: leon sun
 * Create: 2022-11-8
 ************************************************************************************************/

#ifndef _USER_MSG_H
#define _USER_MSG_H

#include "stdint.h"
#include "stdbool.h"
#include "cmsis_os.h"
#include "general_msg.h"

//GENERAL_MSG_BASE为未分类消息，通常为广播消息或特殊消息
#define GENERAL_MSG_BASE                0x00000001
#define CMD_MSG_BASE                    0x00010000
#define TEST_MSG_BASE                   0x00020000
#define QRDECODE_MSG_BASE               0x00030000
#define UI_MSG_BASE                     0x00040000
#define BACKGROUND_MSG_BASE             0x00050000
#define LOG_MSG_BASE                    0x00060000
#define USB_MSG_BASE                    0x00070000
#define FINGERPRINT_MSG_BASE            0x00080000



//通用事件消息ID，需要时订阅到各自模块即可
//enum {
//};


enum {
    MSG_TEST_CMD_FRAME = CMD_MSG_BASE,
};

enum {
    TEST_MSG_MEASUREMENT = TEST_MSG_BASE,
    TEST_MSG_ASYNPRINT,
    TEST_MSG_LEDGER_DATA_RCV,
};




extern osMessageQueueId_t g_cmdQueue;



void UserMsgInit(void);

#endif
