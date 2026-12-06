/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body - B2ZS Encoding with MCP4725 DAC & UART Debug
  ******************************************************************************
  */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
UART_HandleTypeDef huart2;

/* Private define ------------------------------------------------------------*/
#define INPUT_SIZE 10

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART2_UART_Init(void);

/* Retarget printf to UART */
int __io_putchar(int ch) {
    HAL_UART_Transmit(&huart2, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
    return ch;
}

void B2ZS_coding(uint8_t input[], int8_t output[], uint8_t size) {
    int8_t last_polarity = 1;  // Start with positive polarity

    for (uint8_t i = 0; i < size; i++) {
        if (input[i] == 1) {
            last_polarity = -last_polarity;
            output[i] = last_polarity;
        } else if (i < size - 1 && input[i] == 0 && input[i + 1] == 0) {
            output[i] = 0;
            output[i + 1] = last_polarity;
            i++;
        } else {
            output[i] = 0;
        }
    }
}

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_I2C1_Init();
    MX_USART2_UART_Init();

    uint8_t input[INPUT_SIZE] = {1, 0, 1, 1, 0, 0, 0, 0, 1, 1};
    int8_t output[INPUT_SIZE] = {0};

    B2ZS_coding(input, output, INPUT_SIZE);

    printf("Input Sequence: ");
    for (uint8_t i = 0; i < INPUT_SIZE; i++) {
        printf("%d ", input[i]);
    }
    printf("\r\n");

    printf("B2ZS Encoded Output: ");
    for (uint8_t i = 0; i < INPUT_SIZE; i++) {
        printf("%d ", output[i]);
    }
    printf("\r\n");

    while (1)
    {
        HAL_Delay(1000);
    }
}

/* UART Initialization */
static void MX_USART2_UART_Init(void)
{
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
}

/* Other peripheral initialization functions (I2C, GPIO, Clock) stay the same */

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}

#ifdef  USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
    printf("Assert failed: file %s, line %ld\r\n", file, line);
}
#endif
