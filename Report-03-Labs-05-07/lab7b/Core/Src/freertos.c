/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "tim.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for clockwiseTask */
osThreadId_t clockwiseTaskHandle;
const osThreadAttr_t clockwiseTask_attributes = {
  .name = "clockwiseTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for counterclockwis */
osThreadId_t counterclockwisHandle;
const osThreadAttr_t counterclockwis_attributes = {
  .name = "counterclockwis",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for servoMutex */
osMutexId_t servoMutexHandle;
const osMutexAttr_t servoMutex_attributes = {
  .name = "servoMutex"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void Servo_WritePulseUS(uint16_t pulse_us)
{
    // Limit pulse width to 1000–2000 µs
    if (pulse_us < 1000) pulse_us = 1000;
    if (pulse_us > 2000) pulse_us = 2000;

    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, pulse_us);
}

/* USER CODE END FunctionPrototypes */

void StartclockwiseTask(void *argument);
void StartcounterclockwiseTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of servoMutex */
  servoMutexHandle = osMutexNew(&servoMutex_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of clockwiseTask */
  clockwiseTaskHandle = osThreadNew(StartclockwiseTask, NULL, &clockwiseTask_attributes);

  /* creation of counterclockwis */
  counterclockwisHandle = osThreadNew(StartcounterclockwiseTask, NULL, &counterclockwis_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartclockwiseTask */
/**
  * @brief  Function implementing the clockwiseTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartclockwiseTask */
void StartclockwiseTask(void *argument)
{
  /* USER CODE BEGIN StartclockwiseTask */
  /* Infinite loop */
  for(;;)
  {
	  if(osMutexAcquire(servoMutexHandle, osWaitForever)==osOK)
	  {
	  Servo_WritePulseUS(1000);
	  osDelay(3000);
	  Servo_WritePulseUS(1500);
	  osMutexRelease(servoMutexHandle);
	  osDelay(500);
	  }


	}

  }

  /* USER CODE END StartclockwiseTask */

/* USER CODE BEGIN Header_StartcounterclockwiseTask */
/**
* @brief Function implementing the counterclockwis thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartcounterclockwiseTask */
void StartcounterclockwiseTask(void *argument)
{
  /* USER CODE BEGIN StartcounterclockwiseTask */
  /* Infinite loop */
  for(;;)
  {
	 if(osMutexAcquire(servoMutexHandle, osWaitForever)==osOK)
		 {
	  Servo_WritePulseUS(2000);
	  osDelay(2000);
	  Servo_WritePulseUS(1500);
	  osMutexRelease(servoMutexHandle);
	  osDelay(500);
		 }



  }
  /* USER CODE END StartcounterclockwiseTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

