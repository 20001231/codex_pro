/*
 * @Author       : sansi
 * @Date         : 2023-01-31 13:30:46
 * @LastEditors  : sansi
 * @LastEditTime : 2023-01-31 16:08:33
 * @FilePath     : \MDK-ARMd:\hqf\code\2023\bp130\Thread\ctrl_thread.h
 * @brief        :  
 */
#ifndef __CTRL_THREAD_H__
#define __CTRL_THREAD_H__

#define ENUM_TO_STR(e) (#e)


enum PC_STATE
{
    PC_IDLE_S = 0,
    PC_DEV_OFF_S,
    PC_DC_POWER_ON_S,
    PC_POWER_ON_TMO_S,
    PC_AMP_EN_S,
    PC_DEV_ON_S,
    PC_DCEN_OFF_S,
    PC_POWER_OFF_S,
};

extern dev_interface_t dev_interface;
extern osThreadId_t MsgProThread_id;
extern osMessageQueueId_t  GUI_MsgQueue_id; //
extern osMessageQueueId_t  Slave_MsgQueue_id; //

#endif

