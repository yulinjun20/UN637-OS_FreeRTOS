/**************************************************************************************************
 * Copyright (c) keyst.one 2020-2025. All rights reserved.
 * Description: User message defining and subscription.
 * Author: leon sun
 * Create: 2022-11-8
 ************************************************************************************************/

#include "user_msg.h"
#include "cmsis_os.h"
#include "general_msg.h"

osMessageQueueId_t g_cmdQueue = NULL;


void UserMsgInit(void)
{
    //消息机制的队列在此创建
    g_cmdQueue = osMessageQueueNew(10, sizeof(Message_t), NULL);

    //所有消息在此统一注册
    SubMessageID(MSG_TEST_CMD_FRAME, g_cmdQueue);
}

