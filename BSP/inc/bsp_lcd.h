#ifndef __BSP_LCD_H_
#define __BSP_LCD_H_

#include "main.h"

#define RGB(R,G,B)	(((R >> 3) << 11) | ((G >> 2) << 5) | (B >> 3))	/* 将8位R,G,B转化为 16位RGB565格式 */

#define LCD_X  800
#define LCD_Y  480

#define DISP_ENABLE() 			HAL_GPIO_WritePin(DISP_GPIO_Port,DISP_Pin,GPIO_PIN_SET)
#define DISP_DISABLE() 			HAL_GPIO_WritePin(DISP_GPIO_Port,DISP_Pin,GPIO_PIN_RESET) 
	
#define TFT_BL_ENABLE()			HAL_GPIO_WritePin(TFT_BL_GPIO_Port,TFT_BL_Pin,GPIO_PIN_SET)
#define TFT_BL_DISABLE()		HAL_GPIO_WritePin(TFT_BL_GPIO_Port,TFT_BL_Pin,GPIO_PIN_RESET)

#define LCD_ENABLE()        do{DISP_ENABLE();TFT_BL_ENABLE();}while(0)
#define LCD_DISABLE()        do{DISP_DISABLE();TFT_BL_DISABLE();}while(0)

void DMA2D_FillBuffer(uint32_t LayerIndex, void * pDst, uint32_t xSize, uint32_t ySize, uint32_t OffLine, uint32_t ColorIndex) ;


#endif
