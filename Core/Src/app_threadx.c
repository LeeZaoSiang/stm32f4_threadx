/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_threadx.c
  * @author  MCD Application Team
  * @brief   ThreadX applicative file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2021 STMicroelectronics.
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
#include "app_threadx.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "main.h"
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
TX_THREAD MainThread;
TX_THREAD SubThread_1;
TX_THREAD SubThread_2;
TX_TIMER HeartBeat_Timer;

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN PFP */
static void Periodic_HeartBeat(ULONG thread_input);
static void MainThread_Entry(ULONG thread_input);
static void SubThread_1_Entry(ULONG thread_input);
static void SubThread_2_Entry(ULONG thread_input);

/* USER CODE END PFP */

/**
  * @brief  Application ThreadX Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
  */
UINT App_ThreadX_Init(VOID *memory_ptr)
{
  UINT ret = TX_SUCCESS;
  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;

  /* USER CODE BEGIN App_ThreadX_Init */
  (void)byte_pool;
  CHAR *pointer;

  /* Create a periodic timer that expires every 50 ticks (e.g., 500ms) */
  if (tx_timer_create(&HeartBeat_Timer, "Heartbeat", Periodic_HeartBeat, 0, 50, 50, TX_AUTO_START))
  {
    return TX_TIMER_ERROR;
  }

  /* Allocate the stack for MainThread.  */
  if (tx_byte_allocate(byte_pool, (void **) &pointer, THREAD_STACK_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  } 

  /* Create MainThread  */
  if (tx_thread_create(&MainThread, "Main Thread", MainThread_Entry, 0, 
                       pointer, THREAD_STACK_SIZE, 
                       MAIN_THREAD_PRIO, MAIN_THREAD_PREEMPTION_THRESHOLD, 
                       TX_NO_TIME_SLICE, TX_AUTO_START) != TX_SUCCESS)
  {
    return TX_THREAD_ERROR;
  }
  
  /* Allocate the stack for SubThread_1  */
  if (tx_byte_allocate(byte_pool, (void **) &pointer, THREAD_STACK_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }
  
  /* Create SubThread_1  */
  if (tx_thread_create(&SubThread_1, "Sub Thread 1", SubThread_1_Entry, 0,  
                       pointer, THREAD_STACK_SIZE, 
                       SUBTHREAD_1_PRIO, SUBTHREAD_1_PREEMPTION_THRESHOLD,
                       TX_NO_TIME_SLICE, TX_AUTO_START) != TX_SUCCESS)
  {
    return TX_THREAD_ERROR;
  }

  /* Allocate the stack for SubThread_2  */
  if (tx_byte_allocate(byte_pool, (void **) &pointer, THREAD_STACK_SIZE, TX_NO_WAIT) != TX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }
  
  /* Create SubThread_2  */
  if (tx_thread_create(&SubThread_2, "Sub Thread 2", SubThread_2_Entry, 0,  
                       pointer, THREAD_STACK_SIZE, 
                       SUBTHREAD_2_PRIO, SUBTHREAD_2_PREEMPTION_THRESHOLD,
                       TX_NO_TIME_SLICE, TX_AUTO_START) != TX_SUCCESS)
  {
    return TX_THREAD_ERROR;
  }

  /* USER CODE END App_ThreadX_Init */

  return ret;
}

/**
  * @brief  MX_ThreadX_Init
  * @param  None
  * @retval None
  */
void MX_ThreadX_Init(void)
{
  /* USER CODE BEGIN  Before_Kernel_Start */

  /* USER CODE END  Before_Kernel_Start */

  tx_kernel_enter();

  /* USER CODE BEGIN  Kernel_Start_Error */

  /* USER CODE END  Kernel_Start_Error */
}

/* USER CODE BEGIN 1 */



static void MainThread_Entry(ULONG thread_input)
{
  while (1)
  {
    HAL_GPIO_TogglePin(GPIOD, LD6_Pin);  // Blink Blue LED
    tx_thread_sleep(150);
  }
}

static void SubThread_1_Entry(ULONG thread_input)
{
  while (1)
  {
    HAL_GPIO_TogglePin(GPIOD, LD4_Pin);  // Blink Green LED
    tx_thread_sleep(200);
  }
}

static void SubThread_2_Entry(ULONG thread_input)
{
  while (1)
  {
    HAL_GPIO_TogglePin(GPIOD, LD3_Pin);  // Blink Orange LED
    tx_thread_sleep(100);
  }
}

static void Periodic_HeartBeat(ULONG thread_input)
{
   HAL_GPIO_TogglePin(GPIOD, LD5_Pin);  // Red LED as heartbeat
}

/* USER CODE END 1 */
