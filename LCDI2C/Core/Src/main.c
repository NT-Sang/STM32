/* USER CODE BEGIN Header */ 
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body – Gi?i di?u ch? NRZ và hi?n th? chu?i bit trên LCD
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
#include "string.h"
#include "stdio.h"
/* N?u h? th?ng c?a b?n yêu c?u include adc.h ho?c stm32xxx_hal_adc.h, vui lòng include thêm ? dây */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
ADC_HandleTypeDef hadc1;

/* Private define ------------------------------------------------------------*/
#define Address_device    (0x27<<1)
#define BACKLIGHT         0x08  // Ð?nh nghia bit dèn n?n

// Các tham s? gi?i di?u ch? NRZ
#define BIT_RATE          10                    // S? bit/giây (demo v?i 10 bit/s)
#define BIT_PERIOD_MS     (1000 / BIT_RATE)       // Th?i gian c?a 1 bit tính b?ng ms (100ms n?u BIT_RATE=10)
#define SAMPLES_PER_BIT   10                    // S? m?u l?y trên m?i bit (do dùng HAL_Delay nên d? tính toán)
#define NUM_BITS          5                     // S? bit c?n gi?i di?u ch? (ví d?: chu?i 5 bit)

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_ADC1_Init(void);

/* USER CODE BEGIN PFP */
// Các hàm di?u khi?n LCD qua I2C
void LCD_I2C_Write_CMD(uint8_t data)
{
    uint8_t buff[4] = { (data & 0xF0) | 0x0C | BACKLIGHT,  
                         (data & 0xF0) | 0x08 | BACKLIGHT,  
                         ((data << 4) & 0xF0) | 0x0C | BACKLIGHT,  
                         ((data << 4) & 0xF0) | 0x08 | BACKLIGHT };
    HAL_I2C_Master_Transmit(&hi2c1, Address_device, buff, 4, HAL_MAX_DELAY);
}
void LCD_I2C_Write_DATA(uint8_t data)
{
    uint8_t buff[4] = { (data & 0xF0) | 0x05 | BACKLIGHT, 
                        (data & 0xF0) | 0x01 | BACKLIGHT, 
                        ((data << 4) & 0xF0) | 0x05 | BACKLIGHT, 
                        ((data << 4) & 0xF0) | 0x01 | BACKLIGHT };
    HAL_I2C_Master_Transmit(&hi2c1, Address_device, buff, 4, HAL_MAX_DELAY);
}
void LCD_I2C_Init()
{
    LCD_I2C_Write_CMD(0x33); // l?nh kh?i t?o
    LCD_I2C_Write_CMD(0x32); // l?nh kh?i t?o
    LCD_I2C_Write_CMD(0x28); // ch? d? 4 bit, 2 hàng, 5x7
    LCD_I2C_Write_CMD(0x0C); // hi?n th? màn hình và t?t con tr?
    LCD_I2C_Write_CMD(0x06); // tang con tr?
    LCD_I2C_Write_CMD(0x01); // xóa toàn màn hình
    HAL_Delay(2);
}
void LCD_I2C_Clear (void)
{
    LCD_I2C_Write_CMD(0x01);
    HAL_Delay(2);
}
void LCD_I2C_Location (uint8_t row, uint8_t col)
{
    if (row == 0)
        LCD_I2C_Write_CMD(0x80 + col);
    else if (row == 1)
        LCD_I2C_Write_CMD(0xC0 + col);
}
void LCD_I2C_Write_String (char* string)
{
    for(uint8_t i = 0; i < strlen(string); i++)
    {
        LCD_I2C_Write_DATA(string[i]);
    }
}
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
  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* Configure the system clock */
  SystemClock_Config();

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_I2C1_Init();
  MX_ADC1_Init();  // Kh?i t?o ADC

  /* USER CODE BEGIN 2 */
  LCD_I2C_Init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
      // M?ng luu các m?u ADC và chu?i bit gi?i di?u ch?
      uint16_t adcBuffer[SAMPLES_PER_BIT * NUM_BITS] = {0};
      char recoveredBits[NUM_BITS + 1] = {0};

      // L?y m?u tín hi?u t? ADC cho toàn b? chu?i bit (ví d?: 5 bit)
      for (int i = 0; i < SAMPLES_PER_BIT * NUM_BITS; i++)
      {
          HAL_ADC_Start(&hadc1);
          if (HAL_ADC_PollForConversion(&hadc1, 10) == HAL_OK)
          {
              adcBuffer[i] = HAL_ADC_GetValue(&hadc1);
          }
          HAL_ADC_Stop(&hadc1);
          // Chia d?u th?i gian l?y m?u trên m?i bit
          HAL_Delay(BIT_PERIOD_MS / SAMPLES_PER_BIT);
      }

      // Gi?i di?u ch? NRZ: chia m?i nhóm m?u ?ng v?i 1 bit, tính trung bình và so sánh ngu?ng
      for (int bit = 0; bit < NUM_BITS; bit++) {
          uint32_t sum = 0;
          for (int j = 0; j < SAMPLES_PER_BIT; j++) {
              sum += adcBuffer[bit * SAMPLES_PER_BIT + j];
          }
          uint32_t avg = sum / SAMPLES_PER_BIT;
          // Ngu?ng 2048 gi? s? trung di?m ADC (n?u 12-bit: 0-4095)
          if (avg > 2048)
              recoveredBits[bit] = '1';
          else
              recoveredBits[bit] = '0';
      }
      recoveredBits[NUM_BITS] = '\0';

      // Hi?n th? chu?i bit thu du?c trên LCD
      LCD_I2C_Clear();
      LCD_I2C_Location(0, 0);
      LCD_I2C_Write_String("Received:");
      LCD_I2C_Location(1, 0);
      LCD_I2C_Write_String(recoveredBits);

      HAL_Delay(1000000000000); // ch? 1 giây tru?c l?n l?y m?u ti?p theo
  }
  /* USER CODE END WHILE */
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState       = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState       = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState   = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource  = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL     = RCC_PLL_MUL9;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
      Error_Handler();
  }
  /** Initializes the CPU, AHB and APB buses clocks
    */
  RCC_ClkInitStruct.ClockType      = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                                     | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource   = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider  = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
      Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{
  ADC_ChannelConfTypeDef sConfig = {0};

  hadc1.Instance                   = ADC1;
  hadc1.Init.ScanConvMode          = ADC_SCAN_DISABLE;
  hadc1.Init.ContinuousConvMode    = DISABLE;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv      = ADC_SOFTWARE_START;
  hadc1.Init.DataAlign             = ADC_DATAALIGN_RIGHT;
  hadc1.Init.NbrOfConversion       = 1;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
      Error_Handler();
  }
  // C?u hình kênh ADC, ví d?: s? d?ng kênh 0 (PA0)
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank    = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_1CYCLE_5;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
      Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  hi2c1.Instance             = I2C1;
  hi2c1.Init.ClockSpeed      = 100000;
  hi2c1.Init.DutyCycle       = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1     = 0;
  hi2c1.Init.AddressingMode  = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2     = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode   = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
      Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  __disable_irq();
  while (1)
  {
  }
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
  /* User can add his own implementation to report the file name and line number */
}
#endif /* USE_FULL_ASSERT */