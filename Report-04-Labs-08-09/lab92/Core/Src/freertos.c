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
#include"usart.h"
#include <string.h>
#include "tim.h"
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
/* Definitions for ReceiveTask */
osThreadId_t ReceiveTaskHandle;
const osThreadAttr_t ReceiveTask_attributes = {
  .name = "ReceiveTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for ledTask */
osThreadId_t ledTaskHandle;
const osThreadAttr_t ledTask_attributes = {
  .name = "ledTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for gestureQueue */
osMessageQueueId_t gestureQueueHandle;
const osMessageQueueAttr_t gestureQueue_attributes = {
  .name = "gestureQueue"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void StartReceiveTask(void *argument);
void StartledTask(void *argument);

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

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of gestureQueue */
  gestureQueueHandle = osMessageQueueNew (4, sizeof(uint8_t), &gestureQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of ReceiveTask */
  ReceiveTaskHandle = osThreadNew(StartReceiveTask, NULL, &ReceiveTask_attributes);

  /* creation of ledTask */
  ledTaskHandle = osThreadNew(StartledTask, NULL, &ledTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartReceiveTask */
/**
  * @brief  Function implementing the ReceiveTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartReceiveTask */
void StartReceiveTask(void *argument)
{
  /* USER CODE BEGIN StartReceiveTask */
	char msg[64];
	    uint8_t ch, gesture;
	    int i;

  /* Infinite loop */
  for(;;)
  {
      i = 0;

      while (i < 63)
      {
          if (HAL_UART_Receive(&huart1, &ch, 1, 100) != HAL_OK)
          {
              i = 0;
              break;
          }

          if (ch == '\n') break;
          if (ch != '\r') msg[i++] = ch;
      }

      if (i == 0) continue;
      msg[i] = '\0';

      if (strstr(msg, "GESTURE:PALM,"))
          gesture = 1;
      else if (strstr(msg, "GESTURE:FIST,"))
          gesture = 2;
      else if (strstr(msg, "GESTURE:SCISSORS,"))
          gesture = 3;
      else
          gesture = 0;

      gesture=2;
      osMessageQueueReset(gestureQueueHandle);
      osMessageQueuePut(gestureQueueHandle , &gesture, 0, 0);
  }

  /* USER CODE END StartReceiveTask */
}

/* USER CODE BEGIN Header_StartledTask */
/**
* @brief Function implementing the ledTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartledTask */
void StartledTask(void *argument)
{
  /* USER CODE BEGIN StartledTask */
  /* Infinite loop */
	uint8_t gesture;
	int j =0;
	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);

	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);

	HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);



	for (;;)

	{

	  if (osMessageQueueGet(gestureQueueHandle, &gesture, NULL, 0) == osOK)

	  {

	    switch (gesture)

	    {

	      case 1: // PALM - Green

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 100);

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);

	        break;



	      case 2: // FIST - Red

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 100);

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);

	        break;



	      case 3: // SCISSORS - Blue

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 100);

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 1000);

	        break;



	      default: // Other - OFF

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0);

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, 0);

	        __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);

	        break;

	    }

	  }





	}



  /* USER CODE END StartledTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

