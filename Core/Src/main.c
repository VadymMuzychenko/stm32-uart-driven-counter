/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2023 STMicroelectronics.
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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "scheduler.h"
#include "stm32_tm1637.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define CMD_GET "GET -"
#define CMD_GET_LEN 5
#define CMD_SET "SET -"
#define CMD_SET_LEN 5
#define CMD_RESET "RESET -"
#define CMD_RESET_LEN 7
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
int counter = 0;
int isAdding = 1;
int step = 1;

#define UART_DATA_SIZE 20
uint8_t uartDataArray[UART_DATA_SIZE];
int uartDataIdx = 0;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);
void Task1_Сhange_sign (void);
void Task2_Change_Counter (void);
void Task_DisplayCounter (void);
void SendResponseToUART(char* response);
void Task_ProcessUARTCommand(void);
void ProcessUARTGetCommand(char* command);
void sendFormattedValueToUART(const char* label, int value);
void ProcessUARTSetCommand(char* command);
void ProcessUARTResetCommand(char* command);
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
void convertToUppercase(char *str);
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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */

  tm1637Init();
  tm1637SetBrightness(3);

  InitScheduler();
  SetTask(Task2_Change_Counter);

  HAL_UART_Receive_IT(&huart2, (uint8_t*)&uartDataArray[uartDataIdx], 1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  HAL_Delay(500);
	  TaskManager();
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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI_DIV2;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 9600;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1, GPIO_PIN_RESET);

  /*Configure GPIO pins : PB0 PB1 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pin : Button_Pin */
  GPIO_InitStruct.Pin = Button_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(Button_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI3_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI3_IRQn);

}

/* USER CODE BEGIN 4 */
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
    if (GPIO_Pin == Button_Pin) {
		SetTask(Task1_Сhange_sign);
	}

}


void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart == &huart2) {
    	uint8_t receivedChar = uartDataArray[uartDataIdx];
        if (receivedChar == '\n' || receivedChar == '\r' || uartDataIdx == UART_DATA_SIZE - 1) {
        	uartDataArray[uartDataIdx] = '\0';
        	SetTask(Task_ProcessUARTCommand);
            uartDataIdx = 0;
        } else {
        	uartDataArray[uartDataIdx] = receivedChar;
        	uartDataIdx++;
            if (uartDataIdx >= UART_DATA_SIZE) {
            	uartDataIdx = 0;
            }
        }
        HAL_UART_Receive_IT(&huart2, (uint8_t*)&uartDataArray[uartDataIdx], 1);
    }
}


void Task1_Сhange_sign(void) {
	if (isAdding == 1) {
		isAdding = 0;
	}
	else if (isAdding == 0) {
		isAdding = 1;
	}
}


void Task2_Change_Counter(void) {
	if (isAdding == 1) {
		if (counter != 9999)
			counter = counter + step;
		else
			counter = 0;
	}
	else {
		if (counter != 0)
			counter = counter - step;
		else
			counter = 9999;
	}
	SetTask(Task_DisplayCounter);
}


void Task_DisplayCounter (void) {
	tm1637DisplayDecimal(counter, 0);
	SetTask(Task2_Change_Counter);
}


void Task_ProcessUARTCommand(void) {
	char* command = (char*)uartDataArray;
	convertToUppercase(command);
	if(strncasecmp(command, CMD_GET, CMD_GET_LEN) == 0){
		ProcessUARTGetCommand(command);
	}
	else if (strncasecmp(command, "SET -", 5) == 0) {
		ProcessUARTSetCommand(command);
	}
	else if (strncasecmp(command, CMD_RESET, CMD_RESET_LEN) == 0) {
    	ProcessUARTResetCommand(command);
    }
}


void ProcessUARTGetCommand(char* command) {
	char flag = command[CMD_GET_LEN];
	switch (flag) {
		case 'C':
			sendFormattedValueToUART("Counter: ", counter);
			break;
		case 'D':
			sendFormattedValueToUART("isAdding: ", isAdding);
			break;
		case 'S':
			sendFormattedValueToUART("Step: ", step);
			break;
		case 'A':
			sendFormattedValueToUART("Counter: ", counter);
			sendFormattedValueToUART("isAdding: ", isAdding);
			sendFormattedValueToUART("Step: ", step);
			break;
		default:
			SendResponseToUART("Unknown flag\n\r");
			break;
	}
}


void sendFormattedValueToUART(const char* label, int value) {
    char buffer[16];
    snprintf(buffer, sizeof(buffer), "%s: %d\n\r", label, value);
    SendResponseToUART(buffer);
}


void ProcessUARTSetCommand(char* command) {
	char flag = command[CMD_SET_LEN];
	int value = atoi(command + CMD_SET_LEN + 2);
	switch (flag) {
		case 'C':
			if (value >= 0 && value <= 9999) {
				counter = value;
			}
			break;
		case 'D':
			if (value>= 0 && value <= 1) {
				isAdding = value;
			}
			break;
		case 'S':
			if (value>= 1 && value <= 99) {
				step = value;
			}
			break;
		default:
			SendResponseToUART("Unknown flag\n\r");
			break;
	}
}


void ProcessUARTResetCommand(char* command) {
	char flag = command[CMD_RESET_LEN];
	switch (flag) {
		case 'C':
			counter = 0;
			break;
		case 'D':
			isAdding = 1;
			break;
		case 'S':
			step = 1;
			break;
		case 'A':
    		counter = 0;
    		isAdding = 1;
    		step = 1;
			break;
		default:
			SendResponseToUART("Unknown flag\n\r");
			break;
	}
}


void SendResponseToUART(char* response) {
    HAL_UART_Transmit(&huart2, (uint8_t*)response, strlen(response), HAL_MAX_DELAY);
}


void convertToUppercase(char *str) {
    while (*str) {
        *str = toupper(*str);
        str++;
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
