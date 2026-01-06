/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32f4xx_hal.h"
#include <math.h>
#include <stdbool.h>
#include "display.h"

volatile uint8_t display_digits[3] = {0};
volatile uint16_t timer_seconds=60;
volatile uint8_t countdown_running = 0; // 0 pauze 1 radi
/* ----- POMOCNE FUNKCIJE ----- */
volatile uint8_t alarm_active = 0;
volatile uint16_t alarm_ticks = 0;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim->Instance == TIM3){  //provjera prekida
		static uint8_t current = 0; //trenutna znamenka
		static uint16_t tick1s = 0; //programski timer za brojanje 1s

		        digitsOff();                        // gasenje svih znamenki
		        lightNumber(display_digits[current]);   // postavljanje segmenata za trenutnu znamenku
		        if (current == 0) {
		              HAL_GPIO_WritePin(GPIOA, SEG_PD, GPIO_PIN_SET); // upali tocku
		          } else {
		              HAL_GPIO_WritePin(GPIOA, SEG_PD, GPIO_PIN_RESET);
		          }
		        __NOP(); __NOP(); //kratka pauza
		        switchDigit(current);               // upali trenutnu znamenku
		        current = (current + 1) % 3;   //pomakni se na sljedecu 0->1->2->0
		        tick1s++; //povecaj programski timer
		                if (tick1s >= 1000) {   // kada prode jedna sekunda, kreni ispocetka brojati
		                    tick1s = 0;
		                    if (countdown_running && timer_seconds > 0) {
		                        timer_seconds--;//ako vrijeme tece i ima sekundi na brojacu, smanji sekunde na timeru
		                    }
		                }
		                uint8_t minutes = timer_seconds / 60;  //minute
		                        uint8_t seconds = timer_seconds % 60; //sekunde

		                        display_digits[0] = minutes;       // prva znamenka, znamenka za minute
		                        display_digits[1] = seconds / 10;  // druge znamenka, desetice
		                        display_digits[2] = seconds % 10;  // treca znamenka, jedinice
		                        if (countdown_running) {
		                                    HAL_GPIO_WritePin(RED_LED_PORT, RED_LED_PIN, GPIO_PIN_SET); //kada tece timer,pecnica radi
		                                    HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED_PIN , GPIO_PIN_RESET);
		                                } else {
		                                    HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED_PIN, GPIO_PIN_SET); //kada ne tece timer, pecnica ne radi
		                                    HAL_GPIO_WritePin(RED_LED_PORT, RED_LED_PIN, GPIO_PIN_RESET);
		                                }
		                        // Alarm trigger
		                                if (timer_seconds == 0 && countdown_running) {
		                                    countdown_running = 0;
		                                    alarm_active = 1;
		                                    alarm_ticks = 0;
		                                    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 100);
		                                    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
		                                }

		                                // Alarm duration control
		                                if (alarm_active) {
		                                    alarm_ticks++;
		                                    if (alarm_ticks >= 3000) { // 3 seconds
		                                        HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2);
		                                        alarm_active = 0;
		                                    }
		                                }
	}
}






/* ----- LOOP ----- */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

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
  MX_TIM2_Init();
  MX_TIM3_Init();
  /* USER CODE BEGIN 2 */
  CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
      DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;

        HAL_TIM_Base_Start_IT(&htim3);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {



    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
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

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);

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
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
	static uint32_t last_press_ms=0;
	uint32_t now=HAL_GetTick();
	if(now-last_press_ms<200)return;
	last_press_ms = now;
	if (GPIO_Pin == BUTTON1) {
	        countdown_running = !countdown_running;
	    }
	    else if (GPIO_Pin == BUTTON2) {
	        timer_seconds = TIMER_PRESET_SECONDS;
	        countdown_running = 0;
	    }
	    else if (GPIO_Pin == BUTTON3) {
	        timer_seconds += 10;
	    }
	    else if (GPIO_Pin == BUTTON4) {
	        if (timer_seconds >= 10) timer_seconds -= 10;
	        else timer_seconds = 0;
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

#ifdef  USE_FULL_ASSERT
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
