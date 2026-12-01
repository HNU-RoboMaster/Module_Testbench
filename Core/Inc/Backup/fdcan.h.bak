/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    fdcan.h
  * @brief   This file contains all the function prototypes for
  *          the fdcan.c file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __FDCAN_H__
#define __FDCAN_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern FDCAN_HandleTypeDef hfdcan1;

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_FDCAN1_Init(void);

/* USER CODE BEGIN Prototypes */
/**
 * @brief 发送一帧 8 字节标准数据帧(适配 DJI 电机控制报文)
 * @param hfdcan FDCAN 句柄
 * @param id     标准帧 ID
 * @param data   8 字节发送数据
 * @return HAL_StatusTypeDef HAL 执行结果
 */
HAL_StatusTypeDef FDCAN_SendStdMsg(FDCAN_HandleTypeDef *hfdcan, uint32_t id, uint8_t *data);

/**
 * @brief 启动 FDCAN1 并使能 RX FIFO0 新消息中断
 */
void FDCAN1_Start(void);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __FDCAN_H__ */

