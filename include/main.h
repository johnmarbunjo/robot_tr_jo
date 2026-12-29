/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define STEPPER1_CW_Pin GPIO_PIN_13
#define STEPPER1_CW_GPIO_Port GPIOC
#define STEPPER1_CLK_Pin GPIO_PIN_15
#define STEPPER1_CLK_GPIO_Port GPIOC
#define PNEU1_Pin GPIO_PIN_0
#define PNEU1_GPIO_Port GPIOC
#define PNEU2_Pin GPIO_PIN_1
#define PNEU2_GPIO_Port GPIOC
#define PNEU3_Pin GPIO_PIN_2
#define PNEU3_GPIO_Port GPIOC
#define PNEU4_Pin GPIO_PIN_3
#define PNEU4_GPIO_Port GPIOC
#define STEPPER2_CW_Pin GPIO_PIN_5
#define STEPPER2_CW_GPIO_Port GPIOC
#define STEPPER2_CLK_Pin GPIO_PIN_13
#define STEPPER2_CLK_GPIO_Port GPIOB
#define STEPPER3_CW_Pin GPIO_PIN_4
#define STEPPER3_CW_GPIO_Port GPIOD
#define STEPPER3_CLK_Pin GPIO_PIN_6
#define STEPPER3_CLK_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */
#define PNEU1_ON HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_SET)
#define PNEU1_OFF HAL_GPIO_WritePin(GPIOC, GPIO_PIN_0, GPIO_PIN_RESET)

#define PNEU2_ON HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_SET)
#define PNEU2_OFF HAL_GPIO_WritePin(GPIOC, GPIO_PIN_1, GPIO_PIN_RESET)

#define PNEU3_ON HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_SET)
#define PNEU3_OFF HAL_GPIO_WritePin(GPIOC, GPIO_PIN_2, GPIO_PIN_RESET)

#define PNEU4_ON HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_SET)
#define PNEU4_OFF HAL_GPIO_WritePin(GPIOC, GPIO_PIN_3, GPIO_PIN_RESET)  
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
