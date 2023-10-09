#define LOG_TAG "thread create"

#include "cmsis_os2.h"
#include "main.h"
#include <elog.h>
#include "..\config\config.h"
#include "..\APP\rw_flash.h"

#define ATTR(s) s##Thread_attr
#define ID(s) s##Thread_id
#define FUN(s) s##Thread

#define __log_e(arg) log_e(#arg)

#define ERROR(arg) __log_e(arg is null.)

#define CREATE_THREAD(arg)                                 \
    do                                                     \
    {                                                      \
        ID(arg) = osThreadNew(FUN(arg), NULL, &ATTR(arg)); \
        if (NULL == ID(arg))                               \
        {                                                  \
            ERROR(ID(arg));                                \
        }                                                  \
    } while (0)

extern void FUN(MsgPro)(void *argument);

extern void FUN(KeyLed)(void *argument);

extern void FUN(DSP)(void *argument);

extern void FUN(Slave)(void *argument);

extern void FUN(Create)(void *argument);
    
extern void FUN(GUI)(void *argument);

/*********线程*********/

osThreadId_t ID(MsgPro) = NULL;

osThreadId_t ID(KeyLed) = NULL;

osThreadId_t ID(DSP) = NULL;

osThreadId_t ID(Slave) = NULL;

osThreadId_t ID(Create) = NULL;

osThreadId_t ID(GUI) = NULL;

/* Definitions for ControlTask */

const osThreadAttr_t ATTR(MsgPro) = {
    .name = "MsgProThread",
    .priority = (osPriority_t)osPriorityLow7,
    .stack_size = 1024 * 2};

const osThreadAttr_t ATTR(KeyLed) = {
    .name = "key&led",
    .priority = (osPriority_t)osPriorityBelowNormal7,
    .stack_size = 1024 * 2};

const osThreadAttr_t ATTR(DSP) = {
    .name = "DSP",
    .priority = (osPriority_t)osPriorityLow5,
    .stack_size = 1024 * 2};

const osThreadAttr_t ATTR(Slave) = {
    .name = "Slave",
    .priority = (osPriority_t)osPriorityLow3,
    .stack_size = 1024 * 2};

const osThreadAttr_t ATTR(Create) = {
    .name = "Create Thread ",
    .priority = (osPriority_t)osPriorityLow1,
    .stack_size = 1024 * 4};

const osThreadAttr_t ATTR(GUI) = {
    .name = "GUI",
    .priority = (osPriority_t)osPriorityLow2,
    .stack_size = 1024 * 2};

    
static void AppTaskCreate(void)
{

    CREATE_THREAD(MsgPro);
    
    #if defined(USE_TFT_GUI)
    
    CREATE_THREAD(GUI);
    
    #endif

    CREATE_THREAD(KeyLed);

    CREATE_THREAD(DSP);

    //CREATE_THREAD(Slave);
}

const osMessageQueueAttr_t GUIQue_attr = {.name = "uart gui"};
osMessageQueueId_t  GUI_MsgQueue_id; //

const osMessageQueueAttr_t SlaveQue_attr = {.name = "master to slave"};
osMessageQueueId_t  Slave_MsgQueue_id; //

static void AppObjCreate(void)
{
    elog_init();
    elog_set_text_color_enabled(true);
    elog_set_fmt(ELOG_LVL_ASSERT, ELOG_FMT_LVL | ELOG_FMT_TAG | ELOG_FMT_TIME);
    elog_set_fmt(ELOG_LVL_ERROR, ELOG_FMT_LVL | ELOG_FMT_TAG | ELOG_FMT_TIME | ELOG_FMT_FUNC);
    elog_set_fmt(ELOG_LVL_WARN, ELOG_FMT_LVL | ELOG_FMT_TAG | ELOG_FMT_TIME);
    elog_set_fmt(ELOG_LVL_INFO, ELOG_FMT_LVL | ELOG_FMT_TAG | ELOG_FMT_TIME);
    elog_set_fmt(ELOG_LVL_DEBUG, ELOG_FMT_LVL | ELOG_FMT_TAG | ELOG_FMT_TIME);
    elog_set_fmt(ELOG_LVL_VERBOSE, ELOG_FMT_LVL | ELOG_FMT_TAG | ELOG_FMT_TIME);
    elog_set_filter_lvl(ELOG_LVL_DEBUG);
    elog_start();

//    GUI_MsgQueue_id = osMessageQueueNew(16,sizeof(uint32_t),&GUIQue_attr);
//    Slave_MsgQueue_id = osMessageQueueNew(16,sizeof(uint32_t),&SlaveQue_attr);
}

void Init_Thread(void)
{
    SystemCoreClockUpdate();
    osKernelInitialize();

    CREATE_THREAD(Create);

    osKernelStart();
}


void CreateThread(void *arg)
{
    AppObjCreate();
    
    init_flash_info(0);
    
    AppTaskCreate();
    osDelay(100);
    

    while (1)
    {
        osThreadDetach(ID(Create));
        osThreadTerminate(ID(Create));
    }
}
