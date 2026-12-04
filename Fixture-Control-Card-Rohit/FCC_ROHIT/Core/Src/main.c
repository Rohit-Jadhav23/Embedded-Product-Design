/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32f1xx_hal.h"
#include "gpio.h"
#include "usart.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>

#define FCC_MODE 1
#define REGULAR_MODE 0

/* Inputs - renamed for clarity */
#define IS_NAV_STATUS_SET()             HAL_GPIO_ReadPin(NAV_STATUS_PIN_GPIO_Port, NAV_STATUS_PIN_Pin)
#define IS_CONNECTOR_PRESENT()          HAL_GPIO_ReadPin(GPIOA, CONNECTOR_PRESENCE_PIN_Pin)
#define IS_HW_RELEASE_PRESSED()         HAL_GPIO_ReadPin(GPIOA, HARDWARE_RELASE_KEY_PIN_Pin)
#define IS_CONTINUITY_OK()              HAL_GPIO_ReadPin(GPIOA, CONTINUTY_STS_PIN_Pin)
#define PRESSURE_SWITCH_INPUT()         HAL_GPIO_ReadPin(GPIOA, PRESSURE_SWITCH_INPUT_PIN_Pin)

/* Outputs - renamed for clarity */
#define RED_LED_ON()     HAL_GPIO_WritePin(GPIOB, _24V_DC_R_LED_Pin, GPIO_PIN_SET)
#define RED_LED_OFF()    HAL_GPIO_WritePin(GPIOB, _24V_DC_R_LED_Pin, GPIO_PIN_RESET)

#define GREEN_LED_ON()   HAL_GPIO_WritePin(GPIOB, _5V_DC_G_LED_Pin, GPIO_PIN_SET)
#define GREEN_LED_OFF()  HAL_GPIO_WritePin(GPIOB, _5V_DC_G_LED_Pin, GPIO_PIN_RESET)

#define CLAMP_LOCK()     HAL_GPIO_WritePin(GPIOB, PNEUMATIC_LOCK_Pin, GPIO_PIN_SET)//CHANGES
#define CLAMP_RELEASE()  HAL_GPIO_WritePin(GPIOB, PNEUMATIC_LOCK_Pin, GPIO_PIN_RESET)

#define VACUUM_ON()      HAL_GPIO_WritePin(GPIOB, VACUUM_SOLENOID_Pin, GPIO_PIN_SET)
#define VACUUM_OFF()     HAL_GPIO_WritePin(GPIOB, VACUUM_SOLENOID_Pin, GPIO_PIN_RESET)

#define LEAK_TEST_STATUS_ON()   HAL_GPIO_WritePin(GPIOB, LEAK_TEST_STS_Pin, GPIO_PIN_SET)
#define LEAK_TEST_STATUS_OFF()  HAL_GPIO_WritePin(GPIOB, LEAK_TEST_STS_Pin, GPIO_PIN_RESET)
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum {
  state_1,
  state_2,
  state_3,
  state_4,
  state_5,
  state_6,
  state_7,
  state_8,
  state_9,
  state_10
} state_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

char pass_flag = 0;
char fail_retry_count = 2; // Allows 2 retry on failure before reset
uint32_t state_time = 0;
state_t next_state = state_1;
static uint8_t conn_removed = 0;
static volatile uint8_t nav_status_irq_override = 0;
static volatile uint32_t nav_status_irq_last_tick = 0;
uint8_t fixture_mode = FCC_MODE;

uint32_t BUILD_TIME = 1500U;;
uint32_t PRESS_TIME = 500U;
uint32_t HOLD_TIME = 1000U;
uint32_t TEST_TIMEOUT = 2000U;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
// static void red_led_set(GPIO_PinState state)//gives control of red LED to either FSM or EXTI based on override flag and timing
// {
//   if ((nav_status_irq_override != 0U) && ((HAL_GetTick() - nav_status_irq_last_tick) > 100U))
//   {
//     nav_status_irq_override = 0U;
//   }

//   if (nav_status_irq_override == 0U)
//   {
//     HAL_GPIO_WritePin(GPIOB, _24V_DC_R_LED_Pin, state);
//   }
// }

//Mode selection FCC or Regular mode.
void read_dip_switch(void)//only SELECT_1 is used right now, others can be added for time seting.
{
    fixture_mode = FCC_MODE;

    if (HAL_GPIO_ReadPin(SELECT_1_GPIO_Port, SELECT_1_Pin) == GPIO_PIN_SET)
    {
      fixture_mode = REGULAR_MODE;
    }

    if (HAL_GPIO_ReadPin(SELECT_2_GPIO_Port, SELECT_2_Pin) == GPIO_PIN_SET)
    {
      //Option for NAV LED Sole Control Selection.
    }

    if (HAL_GPIO_ReadPin(SELECT_3_GPIO_Port, SELECT_3_Pin) == GPIO_PIN_RESET &&
        HAL_GPIO_ReadPin(SELECT_4_GPIO_Port, SELECT_4_Pin) == GPIO_PIN_RESET)
    {
      BUILD_TIME = 1500U; // Option 1: 00
    }
    else if (HAL_GPIO_ReadPin(SELECT_3_GPIO_Port, SELECT_3_Pin) == GPIO_PIN_RESET &&
            HAL_GPIO_ReadPin(SELECT_4_GPIO_Port, SELECT_4_Pin) == GPIO_PIN_SET)
    {
      BUILD_TIME = 2000U;// Option 2: 01
    }
    else if (HAL_GPIO_ReadPin(SELECT_3_GPIO_Port, SELECT_3_Pin) == GPIO_PIN_SET &&
            HAL_GPIO_ReadPin(SELECT_4_GPIO_Port, SELECT_4_Pin) == GPIO_PIN_RESET)
    {
      BUILD_TIME = 2500U;// Option 3: 10
    }
    else if (HAL_GPIO_ReadPin(SELECT_3_GPIO_Port, SELECT_3_Pin) == GPIO_PIN_SET &&
            HAL_GPIO_ReadPin(SELECT_4_GPIO_Port, SELECT_4_Pin) == GPIO_PIN_SET)
    {
      BUILD_TIME = 3000U;// Option 4: 11
    }
}

//new state logic
void test_logic(void)
{
    if ((IS_HW_RELEASE_PRESSED() == GPIO_PIN_SET) || ((next_state >= state_3) && (IS_CONNECTOR_PRESENT() == GPIO_PIN_RESET)))
      {               //safety reset path
          VACUUM_OFF();
          CLAMP_RELEASE();
          LEAK_TEST_STATUS_OFF(); 
         // red_led_set(GPIO_PIN_SET); //given control to NAV EXTI
          GREEN_LED_OFF(); 
        if (IS_CONNECTOR_PRESENT() == GPIO_PIN_RESET)
        {
          conn_removed = 1;
          fail_retry_count = 2; // reset retry count on release
        }
          next_state = state_1; // go back to connector absent stage
          return;
      }
    if (IS_CONNECTOR_PRESENT() == GPIO_PIN_RESET)// Track if connector has been removed without reset
        conn_removed = 1; 

  switch (next_state)//go through fsm to test
    {
      case state_1:   // initial state reset and waiting for connector
        VACUUM_OFF(); 
        CLAMP_RELEASE();

        //red_led_set(GPIO_PIN_SET);//given control to NAV EXTI
        pass_flag = 0; 
        next_state = state_2;
        break;

      case state_2:   // WAITING FOR CONNECTOR PRESENT
        if (IS_CONNECTOR_PRESENT() == GPIO_PIN_SET && conn_removed) // detect connector insertion
        {
          conn_removed = 0;
          next_state = state_3;
        }
      break;

      case state_3:   // connector inserted RED LED OFF
        //red_led_set(GPIO_PIN_RESET);//given control to NAV EXTI
        next_state = state_4; // proceed to clamp stage
      break;

      case state_4:   // PNEUMATIC LOCK ON 
        HAL_Delay(PRESS_TIME);// HOLD 0.5 SEC BEFORE CLAMPING(operator settle)
        CLAMP_LOCK();
        state_time = HAL_GetTick(); 
        if (fixture_mode == FCC_MODE)
          {
           next_state = state_5; // Tower fixture path: move to leak test
          }
        else
         {
           LEAK_TEST_STATUS_ON(); // Regular fixture path: send connector presence
           pass_flag = 1;
           next_state = state_10; // jump to monitoring/release flow
         }
      break;

      case state_5:   // vacuum ON
        HAL_Delay(HOLD_TIME);// HOLD 0.5 SEC BEFORE VACUUM COIL IS ON
        VACUUM_ON();
        state_time = HAL_GetTick(); 
        next_state = state_6; // go to settling stage
      break;

      case state_6:   // build time 1.5 SEC
        if (HAL_GetTick() - state_time >= BUILD_TIME) // wait until builds vacuum
        {
          state_time = HAL_GetTick(); 
          next_state = state_7;
        }
      break;
                        
      case state_7:   // wait for test resultn//START LEAK TEST AFTER SETTLING
        if (PRESSURE_SWITCH_INPUT() == GPIO_PIN_SET)
        {
          next_state = state_8;//pass
        }
        else if (HAL_GetTick() - state_time >= TEST_TIMEOUT)
        {
          next_state = state_9;//fail
        }
      break;

      case state_8:   // PASS
        VACUUM_OFF(); 
        LEAK_TEST_STATUS_ON(); 
        GREEN_LED_ON(); 
        pass_flag=1;
        next_state = state_10; // go to hold/result stage
      break;

      case state_9:   // FAIL
        VACUUM_OFF(); 
        LEAK_TEST_STATUS_OFF();
        pass_flag=0;
        if(fail_retry_count > 0)// if failed less than 3 times allow retry without reset
        {
          fail_retry_count--; 
          next_state = state_5; // retry from vacuum stage
        }
        else
        next_state = state_10; // go to hold/result stage
      break;

      case state_10:  // release / reset in either pass / fail if below is true
        if (IS_HW_RELEASE_PRESSED() == GPIO_PIN_SET) // button press connector released// need to insert a INPUT pin status to terminate testing
        {
          GREEN_LED_OFF(); 
          CLAMP_RELEASE(); // mechanically release connector
          LEAK_TEST_STATUS_OFF(); // reset external leak status
          fail_retry_count=2;
          next_state = state_1;
        }
      break;
    }
}
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART1_UART_Init();
  /* USER CODE BEGIN 2 */
  //send version info or startup message over UART for debugging
  char boot_msg[] = "Fixture Control Card Firmware Version v2.4.0 Initialized\r\n";
  HAL_UART_Transmit(&huart1, (uint8_t*)boot_msg, strlen(boot_msg), HAL_MAX_DELAY);

  /* USER CODE END 2 */
  read_dip_switch(); // read mode from DIP switches at startup
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
    // Debug: Check input status and print to UART (or toggle LEDs for visual check)
    while (1)
    {
        test_logic();
    }
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  if (GPIO_Pin == NAV_STATUS_PIN_Pin)
  {
    GPIO_PinState input_state = HAL_GPIO_ReadPin(NAV_STATUS_PIN_GPIO_Port, NAV_STATUS_PIN_Pin);

    nav_status_irq_override = 1U;
    nav_status_irq_last_tick = HAL_GetTick();
    HAL_GPIO_WritePin(GPIOB, _24V_DC_R_LED_Pin, input_state);
  }
}

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
