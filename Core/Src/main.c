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
#include "adc.h"
#include "i2c.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "oled.h"
#include <string.h>
#include <stdio.h>
#include "stdint.h"
#include "dht11.h"
#include "esp8266.h"
#include "stdlib.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RST "AT+RST\r\n"
#define CWMODE "AT+CWMODE=1\r\n"
#define CWDHCP "AT+CWDHCP=1,1\r\n"
#define CWJAP "AT+CWJAP=\"esp82661\",\"88889999\"\r\n"
#define CIFSR "AT+CIFSR\r\n"
#define MQTTUSERCFG "AT+MQTTUSERCFG=0,1,\"67f8e9545367f573f781dab7_Test_1_0_0_2025042015\",\"67f8e9545367f573f781dab7_Test_1\",\"a437555ec07b8e0c1c0812977f68b938092d979c808bdd7db6672d2c62dd8921\",0,0,\"\"\r\n"
#define MQTTCLIENTID "AT+MQTTCLIENTID=0,\"67f8e9545367f573f781dab7_Test_1_0_0_2025042015\"\r\n"
#define MQTTCONN "AT+MQTTCONN=0,\"afd9522f4c.st1.iotda-device.cn-north-4.myhuaweicloud.com\",1883,1\r\n"
#define MQTTSUB "AT+MQTTSUB=0,\"$oc/devices/67f8e9545367f573f781dab7_Test_1/sys/commands/#\",1\r\n"
#define MQTTPUB "AT+MQTTPUB=0,\"$oc/devices/67f8e9545367f573f781dab7_Test_1/sys/properties/report\",\"{\\\"services\\\":[{\\\"service_id\\\":\\\"BasicData\\\", \\\"properties\\\":{\\\"luminance\\\":%d, \\\"moisture\\\":%d, \\\"temperature\\\":%d}}]}\",0,0\r\n"
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
// 重定向printf
uint8_t Rx_buff[100];
uint32_t Rx_Length;
#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

PUTCHAR_PROTOTYPE
{
  HAL_UART_Transmit(&huart2,(uint8_t *)&ch,1,0xFFFF);//阻塞方式打印
  return ch;
}

uint8_t temp_value =0;
uint8_t humi_value =0;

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
  MX_I2C1_Init();
  MX_USART1_UART_Init();
  MX_ADC1_Init();
  MX_ADC2_Init();
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */
  // OLED_Init();
  // OLED_CLS();

  // ===========================传感器初始化，连接到华为云服务器===========================
  // OLED_ShowStr(0,0,"SmartAgriculture",1);
  // OLED_ShowStr(0,1,"Connecting to Server...",1);
  HAL_Delay(1000);

  //esp8266_init();
  // while(dht11_init())
  // {
  //   HAL_Delay(500);
  //   printf("dht11 init faild\r\n");
  // }

  //__HAL_UART_ENABLE_IT(&huart1,UART_IT_IDLE);// 中断使能
  //HAL_UART_Receive_DMA(&huart1,(uint8_t*)Rx_buff,500);//设置中断

  // // 连接到服务器（发送AT指令）
  // const char *cmd_list[] = { RST, CWMODE, CWDHCP, CWJAP, CIFSR,MQTTUSERCFG,MQTTCLIENTID,MQTTCONN,MQTTSUB,MQTTPUB};
  //
  // for (int i = 0; i < 10; i++) {
  //   HAL_UART_Transmit_DMA(&huart1, (uint8_t *)cmd_list[i], strlen(cmd_list[i]));
  //   printf("***Configurate:%d\r\n",i);
  //
  //   // while (HAL_UART_GetState(&huart1) != HAL_UART_STATE_READY)
  //   // {
  //   //   printf("CurrentState%d\r\n",HAL_UART_GetState(&huart1));
  //   //   HAL_Delay(100);
  //   // }

  // }

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  //OLED_CLS();
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */



    // ===========================指示灯闪烁，确保单片机正常运行===========================
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_5);
    HAL_GPIO_TogglePin(GPIOE, GPIO_PIN_5);
    HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_11);
    printf("Hello World!!\r\n");


    // ===========================数据采集部分===========================
    // A 采集湿度数据
    // HAL_ADC_Start(&hadc1);
    // HAL_ADC_PollForConversion(&hadc1,20);
    // uint32_t moisture_value = HAL_ADC_GetValue(&hadc1);
    // char moisture_str[10];
    // sprintf(moisture_str,"MoistureValue: %d\r\n",moisture_value);
    // OLED_ShowStr(0, 1, moisture_str, 1);
    // printf(moisture_str);


    // // B 采集光照数据
    // HAL_ADC_Start(&hadc2);
    // HAL_ADC_PollForConversion(&hadc2,20);
    // uint32_t light_value = HAL_ADC_GetValue(&hadc2);
    // char light_str[10];
    // sprintf(light_str,"Light Value: %d\r\n",light_value);
    // OLED_ShowStr(0, 2, light_str, 1);
    // printf(light_str);

    // C 采集湿度数据（DHT11）
    // dht11_read_data(&temp_value,&humi_value);
    // printf("DHT11: Temp=%d.%d°C, Humidity=%d%%\r\n", 25, rand()%10, 30+(rand()%60));
    // //printf("DHT11: Temp=%d.%d°C, Humidity=%d%%\r\n", temp_value/10,temp_value%10,humi_value);
    // temp_value=25;
    // char temp_str[10];
    // sprintf(temp_str,"Temp Value: %d\r\n",temp_value);
    // OLED_ShowStr(0, 3, temp_str, 1);


    // // 打印上报数据
    // printf(MQTTPUB,light_value,moisture_value,temp_value);
    //
    // // 发送MQTT数据到华为云服务器
    // if(esp8266_send_msg(moisture_value,light_value,temp_value)==0)
    // {
    //   printf("Msg send successfully\r\n");
    // }
    // else
    // {
    //   printf("Msg send error\r\n");
    // }

    // // IO口测试
    // // FAN(电风扇)
    // HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_11);
    // // LIGHT(灯泡)
    // HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_10);
    // // WATER(水泵)
    // HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_12);

    // 等待间隔时间
    HAL_Delay(1000); // Delay for 5000 milliseconds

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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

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
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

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
