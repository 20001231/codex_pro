/*
 * @Author       : sansi
 * @Date         : 2021-10-27 14:16:59
 * @LastEditors  : sansi
 * @LastEditTime : 2022-08-26 14:59:38
 * @FilePath     : \MDK-ARMd:\hqf\code\8compound1\slave_arm\f30x\core\inc\usart.h
 * @brief        :  
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

  /* USER CODE BEGIN Includes */

  /* USER CODE END Includes */

  /* USER CODE BEGIN Private defines */
  typedef uint32_t HAL_UART_RxTypeTypeDef;

  /**
  * @brief  UART handle Structure definition
  */
  typedef struct __UART_HandleTypeDef
  {

    uint32_t usart_periph;

    uint32_t dma_periph;

    dma_channel_enum channelx;

    //uint8_t *pTxBuffPtr; /*!< Pointer to UART Tx transfer Buffer */

    //uint16_t TxXferSize; /*!< UART Tx Transfer size              */

    //__IO uint16_t TxXferCount; /*!< UART Tx Transfer Counter           */

    uint8_t *pRxBuffPtr; /*!< Pointer to UART Rx transfer Buffer */

    uint16_t RxXferSize; /*!< UART Rx Transfer size              */

    //__IO uint16_t RxXferCount; /*!< UART Rx Transfer Counter           */

  } UART_HandleTypeDef;
  /* USER CODE END Private defines */

  void MX_USART1_UART_Init(void);
  void MX_USART3_UART_Init(void);

  /* USER CODE BEGIN Prototypes */
  void SS_UART_Transmit(uint32_t usart_periph, uint8_t *pData, uint16_t Size);
  void SS_UARTEx_ReceiveToIdle_DMA(UART_HandleTypeDef *uartHandle);
  uint16_t usart_get_dma_receive_cnt(UART_HandleTypeDef *uartHandle);
  /* USER CODE END Prototypes */

  extern UART_HandleTypeDef huart1;
  extern UART_HandleTypeDef huart3;


  extern __IO uint32_t usart_rx_flag;

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
