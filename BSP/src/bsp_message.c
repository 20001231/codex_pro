#include "bsp_message.h"
#include "cmsis_os2.h"


//event flags id

const osEventFlagsAttr_t GUIEvt_attr = {.name = "uart tft Event Flags"};
osEventFlagsId_t  GUIEvt_id; // 

void bsp_message(void)
{
}

void m_msg_init(void)
{

  GUIEvt_id = osEventFlagsNew(&GUIEvt_attr);
  if (GUIEvt_id == NULL)
  {
    ; // Message Queue object not created, handle failure
  }
}
