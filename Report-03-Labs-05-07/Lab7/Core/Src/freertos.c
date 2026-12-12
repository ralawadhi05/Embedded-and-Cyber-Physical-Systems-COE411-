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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "string.h"
#include <stdio.h>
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
/* Definitions for countdownTask */
osThreadId_t countdownTaskHandle;
const osThreadAttr_t countdownTask_attributes = {
  .name = "countdownTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for launchTask */
osThreadId_t launchTaskHandle;
const osThreadAttr_t launchTask_attributes = {
  .name = "launchTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for launchSemaphore */
osSemaphoreId_t launchSemaphoreHandle;
const osSemaphoreAttr_t launchSemaphore_attributes = {
  .name = "launchSemaphore"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartcountdownTask(void *argument);
void StartlaunchTask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of launchSemaphore */
  launchSemaphoreHandle = osSemaphoreNew(1, 1, &launchSemaphore_attributes);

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
  /* creation of countdownTask */
  countdownTaskHandle = osThreadNew(StartcountdownTask, NULL, &countdownTask_attributes);

  /* creation of launchTask */
  launchTaskHandle = osThreadNew(StartlaunchTask, NULL, &launchTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartcountdownTask */
/**
  * @brief  Function implementing the countdownTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartcountdownTask */
void StartcountdownTask(void *argument)
{
  /* USER CODE BEGIN StartcountdownTask */
  /* Infinite loop */
	char msg [100];
  for(;;)
  {
	  for (int i = 5; i >= 1; i--) {
		      snprintf(msg, sizeof(msg), "Countdown: %d\r\n", i);
		      HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);
		      osDelay(1000);
  }
	  osSemaphoreRelease(launchSemaphoreHandle);

	  osDelay(3000);
  /* USER CODE END StartcountdownTask */
}
}

/* USER CODE BEGIN Header_StartlaunchTask */
/**
* @brief Function implementing the launchTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartlaunchTask */
void StartlaunchTask(void *argument)
{
  /* USER CODE BEGIN StartlaunchTask */
  /* Infinite loop */
	char msg[] = "LAUNCH!\r\n";
  for(;;)
  {
	  osSemaphoreAcquire(launchSemaphoreHandle, osWaitForever);
	  HAL_UART_Transmit(&huart2, (uint8_t *)msg, strlen(msg), HAL_MAX_DELAY);

  }
  /* USER CODE END StartlaunchTask */
}


/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

