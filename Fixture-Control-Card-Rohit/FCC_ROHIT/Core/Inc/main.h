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
#include "stm32f1xx_hal.h"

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
#define CONTINUTY_STS_PIN_Pin GPIO_PIN_3
#define CONTINUTY_STS_PIN_GPIO_Port GPIOA
#define CONNECTOR_PRESENCE_PIN_Pin GPIO_PIN_4
#define CONNECTOR_PRESENCE_PIN_GPIO_Port GPIOA
#define HARDWARE_RELASE_KEY_PIN_Pin GPIO_PIN_5
#define HARDWARE_RELASE_KEY_PIN_GPIO_Port GPIOA
#define NAV_STATUS_PIN_Pin GPIO_PIN_6
#define NAV_STATUS_PIN_GPIO_Port GPIOA
#define NAV_STATUS_PIN_EXTI_IRQn EXTI9_5_IRQn
#define PRESSURE_SWITCH_INPUT_PIN_Pin GPIO_PIN_7
#define PRESSURE_SWITCH_INPUT_PIN_GPIO_Port GPIOA
#define _24V_DC_R_LED_Pin GPIO_PIN_0
#define _24V_DC_R_LED_GPIO_Port GPIOB
#define _5V_DC_G_LED_Pin GPIO_PIN_1
#define _5V_DC_G_LED_GPIO_Port GPIOB
#define PNEUMATIC_LOCK_Pin GPIO_PIN_10
#define PNEUMATIC_LOCK_GPIO_Port GPIOB
#define VACUUM_SOLENOID_Pin GPIO_PIN_11
#define VACUUM_SOLENOID_GPIO_Port GPIOB
#define LEAK_TEST_STS_Pin GPIO_PIN_12
#define LEAK_TEST_STS_GPIO_Port GPIOB
#define SELECT_1_Pin GPIO_PIN_3
#define SELECT_1_GPIO_Port GPIOB
#define SELECT_2_Pin GPIO_PIN_4
#define SELECT_2_GPIO_Port GPIOB
#define SELECT_3_Pin GPIO_PIN_5
#define SELECT_3_GPIO_Port GPIOB
#define SELECT_4_Pin GPIO_PIN_6
#define SELECT_4_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
