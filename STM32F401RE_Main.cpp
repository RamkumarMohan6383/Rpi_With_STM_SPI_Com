/* USER CODE BEGIN Header */
/** ****************************************************************************** *
 *
 *  @file : main.c * @brief : Main program body *************************************************
 *  ***************************** * @attention * * Copyright (c) 2025 STMicroelectronics. * All rights reserved. *
 *   * This software is licensed under terms that can be found in the LICENSE file *
 *   in the root directory of this software component. * If no LICENSE file comes with this software,
 *    it is provided AS-IS. * ****************************************************************************** */
/* USER CODE END Header */ /* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <string.h>
#include <stdio.h>
SPI_HandleTypeDef hspi1;
UART_HandleTypeDef huart2;
uint8_t rxBuf[6];
uint8_t txBuf[6]; /* Private function prototypes -----------------------------------------------*/
static uint16_t Read_Temperature(void); //
//static void Send_ACK(char cmd);
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_SPI1_Init(void);
int main(void)
{
	HAL_Init();
	SystemClock_Config();
	MX_GPIO_Init();
	MX_USART2_UART_Init();
	MX_SPI1_Init();

    // Initialize txBuf with dummy data
    memset(txBuf, 0, sizeof(txBuf));

	while (1)
	{
	    // Wait for one transaction from RPi
	    if (HAL_SPI_TransmitReceive(&hspi1, txBuf, rxBuf, sizeof(rxBuf), HAL_MAX_DELAY) == HAL_OK)
	    {
	        // Process only if new command
	        if (rxBuf[0] == 'A') {
	            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
	            txBuf[0] = 0xAC; txBuf[1] = 'A'; txBuf[2] = 'C'; txBuf[3] = 'K';
	            txBuf[4] = 'A';  txBuf[5] = 0x55;
	        }
	        else if (rxBuf[0] == 'B') {
	            HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
	            txBuf[0] = 0xAC; txBuf[1] = 'A'; txBuf[2] = 'C'; txBuf[3] = 'K';
	            txBuf[4] = 'B';  txBuf[5] = 0x55;
	        }
	        else if (rxBuf[0] == 'C') {
	            HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
	            txBuf[0] = 0xAC; txBuf[1] = 'A'; txBuf[2] = 'C'; txBuf[3] = 'K';
	            txBuf[4] = 'C';  txBuf[5] = 0x55;
	        }
	        else if (rxBuf[0] == 0x01) {
	            uint16_t t = Read_Temperature();
	            txBuf[0] = 0xAA; txBuf[1] = t & 0xFF; txBuf[2] = (t >> 8) & 0xFF;
	            txBuf[3] = 0x55; txBuf[4] = 0x00; txBuf[5] = 0x00;
	        }
	        else
	        {
	        	  // If unknown, just send 0s
	        	 memset(txBuf, 0, sizeof(txBuf));
	        }
	    }
}
}
static uint16_t Read_Temperature(void)
{ // 🔧 Replace with real ADC/sensor read
	static uint16_t fakeTemp = 250; // example = 25.0 °C
	fakeTemp++;
	if(fakeTemp==300)
		fakeTemp=250;
	return fakeTemp;
}
void SystemClock_Config(void)
{
	RCC_OscInitTypeDef RCC_OscInitStruct = {0};
	RCC_ClkInitTypeDef RCC_ClkInitStruct = {0}; /** Configure the main internal regulator output voltage */
	__HAL_RCC_PWR_CLK_ENABLE();
	__HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2); /** Initializes the RCC Oscillators according to the specified parameters * in the RCC_OscInitTypeDef structure. */
	RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
	RCC_OscInitStruct.HSIState = RCC_HSI_ON;
	RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
	RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
	RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
	RCC_OscInitStruct.PLL.PLLM = 16;
	RCC_OscInitStruct.PLL.PLLN = 336;
	RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
	RCC_OscInitStruct.PLL.PLLQ = 7;
	if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
	{
		Error_Handler();
	} /** Initializes the CPU, AHB and APB buses clocks */
	RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
	RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
	RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
	RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
	RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;
	if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
	{
		Error_Handler();
	}
} /** * @brief SPI1 Initialization Function * @param None * @retval None */
static void MX_SPI1_Init(void)
{ /* USER CODE BEGIN SPI1_Init 0 */ /* USER CODE END SPI1_Init 0 */ /* USER CODE BEGIN SPI1_Init 1 */ /* USER CODE END SPI1_Init 1 */ /* SPI1 parameter configuration*/
	hspi1.Instance = SPI1;
	hspi1.Init.Mode = SPI_MODE_SLAVE;
	hspi1.Init.Direction = SPI_DIRECTION_2LINES;
	hspi1.Init.DataSize = SPI_DATASIZE_8BIT;
	hspi1.Init.CLKPolarity = SPI_POLARITY_LOW;
	hspi1.Init.CLKPhase = SPI_PHASE_1EDGE;
	hspi1.Init.NSS = SPI_NSS_HARD_INPUT;
	hspi1.Init.FirstBit = SPI_FIRSTBIT_MSB;
	hspi1.Init.TIMode = SPI_TIMODE_DISABLE;
	hspi1.Init.CRCCalculation = SPI_CRCCALCULATION_DISABLE;
	hspi1.Init.CRCPolynomial = 10;
	if (HAL_SPI_Init(&hspi1) != HAL_OK)
	{
		Error_Handler();
	} /* USER CODE BEGIN SPI1_Init 2 */ /* USER CODE END SPI1_Init 2 */
} /** * @brief USART2 Initialization Function * @param None * @retval None */

static void MX_USART2_UART_Init(void)
{ /* USER CODE BEGIN USART2_Init 0 */ /* USER CODE END USART2_Init 0 */ /* USER CODE BEGIN USART2_Init 1 */ /* USER CODE END USART2_Init 1 */
	huart2.Instance = USART2;
	huart2.Init.BaudRate = 115200;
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
}/* USER CODE BEGIN USART2_Init 2 */ /* USER CODE END USART2_Init 2 */
 /** * @brief GPIO Initialization Function * @param None * @retval None */
static void MX_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct = {0}; /* USER CODE BEGIN MX_GPIO_Init_1 */ /* USER CODE END MX_GPIO_Init_1 */ /* GPIO Ports Clock Enable */
	__HAL_RCC_GPIOC_CLK_ENABLE();
	__HAL_RCC_GPIOH_CLK_ENABLE();
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE(); /*Configure GPIO pin Output Level */
	HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET); /*Configure GPIO pin : PC13 */
	GPIO_InitStruct.Pin = GPIO_PIN_13;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
	HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);
	/*Configure GPIO pin : PB6 */
	GPIO_InitStruct.Pin = GPIO_PIN_6;
	GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	GPIO_InitStruct.Alternate = GPIO_AF4_I2C1;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct); /* USER CODE BEGIN MX_GPIO_Init_2 */ /* USER CODE END MX_GPIO_Init_2 */
} /* USER CODE BEGIN 4 */ /* USER CODE END 4 */ /** * @brief This function is executed in case of error occurrence. * @retval None */
void Error_Handler(void)
{ /* USER CODE BEGIN Error_Handler_Debug */ /* User can add his own implementation to report the HAL error return state */
	__disable_irq();
	while (1)
	{

	} /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/** * @brief Reports the name of the source file and the source line number * where the assert_param error has occurred. * @param file: pointer to the source file name * @param line: assert_param error line source number * @retval None */

void assert_failed(uint8_t *file, uint32_t line)
{
	/* USER CODE BEGIN 6 */ /* User can add his own implementation to report the file name and line number, ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */ /* USER CODE END 6 */
}
#endif
	/* USE_FULL_ASSERT */

