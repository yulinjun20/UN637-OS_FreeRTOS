/**************************************************************************************************
 * Copyright (c) keyst.one 2020-2025. All rights reserved.
 * Description: 基于发布/订阅机制的通用消息.
 * Author: leon sun
 * Create: 2022-11-8
 ************************************************************************************************/

#include "general_msg.h"
#include "stdio.h"
#include "string.h"
#include "stdbool.h"
#include "cmsis_os.h"

static void* GetQueueFromMid(uint32_t messageID, uint32_t index);

struct __QueueNode {
    void* queue;
    struct __QueueNode *next;
};
typedef struct __QueueNode QueueNode_t;

struct __MessageNode {
    uint32_t messageID;
    QueueNode_t *queueList;
    struct __MessageNode *next;
};
typedef struct __MessageNode MessageNode_t;


MessageNode_t messageListHead;

uint32_t PubBufferMsg(uint32_t messageID, void *buffer, uint32_t length)
{
    Message_t msg;
    osMessageQueueId_t queue;
    osStatus_t err = osOK;

    msg.id = messageID;
    msg.value = 0;
    msg.length = length;

    for (uint32_t i = 0;; i++) {
        queue = GetQueueFromMid(messageID, i);
        if (queue == NULL) {
            if (i == 0) {
                printf("msg id err,msg id=0x%08X\r\n", messageID);
                return MSG_MESSAGE_ID_ERROR;
            } else {
                return MSG_SUCCESS;
            }
        } else if (osMessageQueueGetSpace(queue) == 0) {  // queue is full
            return MSG_SEND_ERROR;
        }
        msg.buffer = (uint8_t *)pvPortMalloc(length); // 申请内存，heap_4
        if (msg.buffer == NULL) {
            printf("msg malloc err\n");
            return MSG_MEM_ERROR;
        }
        memcpy(msg.buffer, buffer, length);
        err = osMessageQueuePut(queue, &msg, 0, 0);
        if (err != osOK) {
            vPortFree(msg.buffer); // 释放内存
            printf("msg bugger write queue err,queue=0x%08X,msgID=0x%08X,errid=0x%08X\r\n", queue, messageID, err);
            continue;
        }
    }
}


uint32_t PubValueMsg(uint32_t messageID, uint32_t value)
{
    Message_t msg;
    osMessageQueueId_t queue;
    osStatus_t err = osOK;

    msg.id = messageID;
    msg.value = value;
    msg.buffer = NULL;
    msg.length = 0;


    for (uint32_t i = 0;; i++) {
        queue = GetQueueFromMid(messageID, i);
        if (queue == NULL) { // queue is empty
            if (i == 0) {
                printf("msg id err,msg id=0x%08X\r\n", messageID);
                return MSG_MESSAGE_ID_ERROR;
            } else {
                return MSG_SUCCESS;
            }
        } else if (osMessageQueueGetSpace(queue) == 0) {  // queue is full
            return MSG_SEND_ERROR;
        }
        err = osMessageQueuePut(queue, &msg, 0, 0);
        if (err != osOK) {
            printf("msg write queue err,queue=0x%08X,msgID=0x%08X,errid=0x%08X\r\n", queue, messageID, err);
            continue;
        }
    }
}



//订阅，即消息注册表，使用二维链表管理：每行一个messageID
//
//mID1->    queue1->    queue2->    NULL
//mID2->    queue2->    NULL
//mID3->    queue3->    NULL
//mID4->    queue1->    NULL
//
//在消息注册表里注册消息，注册之后可以通过messageID查询需要给哪些queue发送数据
uint32_t SubMessageID(uint32_t messageID, void* queue)
{
    if (queue == NULL) {
        return MSG_NULL_QUEUE;
    }

    if (messageID == 0) {
        return MSG_MESSAGE_ID_ERROR;
    }

    MessageNode_t *p_messageNode = &messageListHead;
    QueueNode_t *p_queueNode;

    if (p_messageNode->messageID == 0) {
        //全新消息注册表
        p_messageNode->messageID = messageID;
    }

    while (1) {
        if (p_messageNode->messageID == messageID) {
            //查到了注册表中与messageID相同的行
            p_queueNode = p_messageNode->queueList;
            while (1) {
                //需要寻找列尾，然后在列尾增加queue项
                if (p_queueNode == NULL) {
                    //全新的行
                    p_queueNode = (QueueNode_t *)pvPortMalloc(sizeof(QueueNode_t));
                    p_queueNode->queue = queue;
                    p_queueNode->next = NULL;
                    p_messageNode->queueList = p_queueNode;
                    //am_util_debug_printf("new line\r\n");
                    return MSG_SUCCESS;
                }

                if (p_queueNode->queue == queue) {
                    //防止重新注册
                    return MSG_QUEUE_ALREADY_REG_IN_MID;
                } else if (p_queueNode->next == NULL) {
                    //已达到列尾，增加一列，写入queue
                    p_queueNode->next = (QueueNode_t *)pvPortMalloc(sizeof(QueueNode_t));;
                    p_queueNode = p_queueNode->next;
                    p_queueNode->queue = queue;
                    p_queueNode->next = NULL;
                    //am_util_debug_printf("add new col\r\n");
                    return MSG_SUCCESS;
                } else {
                    //没查到，进入下一列
                    p_queueNode = p_queueNode->next;
                    //am_util_debug_printf("goto next col\r\n");
                }
            }
        } else if (p_messageNode->next == NULL) {
            //已经到达行尾，需要新建新行，新行的messageID赋值为本地注册的messageID
            p_messageNode->next = (MessageNode_t *)pvPortMalloc(sizeof(MessageNode_t));
            p_messageNode = p_messageNode->next;
            p_messageNode->messageID = messageID;
            p_messageNode->next = NULL;
        } else {
            //没查到，进入下一行
            p_messageNode = p_messageNode->next;
        }
    }
}

//通过messageID和索引号查询消息注册表里的queue
//查到了返回queue句柄，查不到返回NULL
static void* GetQueueFromMid(uint32_t messageID, uint32_t index)
{
    MessageNode_t *p_messageNode = &messageListHead;
    QueueNode_t *p_queueNode;

    if (messageID == 0) {
        return NULL;
    }
    while (1) {
        if (p_messageNode->messageID == messageID) {
            p_queueNode = p_messageNode->queueList;
            if (p_queueNode == NULL) {
                return NULL;
            }
            //找到了对应的messageID行
            for (uint32_t i = 0; i < index; i++) {
                p_queueNode = p_queueNode->next;
                if (p_queueNode == NULL) {
                    return NULL;
                }
            }
            return p_queueNode->queue;
        } else if (p_messageNode->next == NULL) {
            //行已查完，没有对应的messageID
            return NULL;
        } else {
            //下一行
            p_messageNode = p_messageNode->next;
        }
    }
}
