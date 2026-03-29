/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "lcd.h"
#include "stdio.h"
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
char lcd_buf[21];
uint32_t KEY_TIME = 0;
uint8_t ucled = 0x00;
uint8_t lcd_page = 0;
uint8_t data_mode = 0;
int32_t Fre_passA = 0,FA = 0;
int32_t Fre_passB = 0,FB = 0;
int32_t Cyc_passA = 0;
int32_t Cyc_passB = 0;
uint16_t PD = 1000,PH = 5000;
int16_t PX = 0;
uint8_t NDA,NDB,NHA,NHB = 0;
uint8_t raw = 0;
uint8_t clear_flag = 0;


uint32_t led_uwtick = 0, lcd_uwtick = 0 , key_uwtick = 0;
uint32_t cul_uwtick = 0;
uint32_t wait_uwtick = 0;
uint32_t key_uwtick3  = 0;
uint32_t FA_MAX = 0 , FA_MIN = 50000;
uint32_t FB_MAX = 0 , FB_MIN = 50000;
uint32_t cap_time_a = 0;
uint32_t cap_time_b = 0;
uint8_t status1 = 1, status2 = 1;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
void lcd_proc(void);
uint8_t key_scan(void);
void key_proc(void);
void led_disp(uint8_t ucled);
void led_proc(void);
void cul_proc(void);
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void lcd_proc(void)
{
  if(HAL_GetTick() - lcd_uwtick  < 100 ) return ;
  lcd_uwtick = HAL_GetTick();
if(lcd_page == 0)
{
  raw = 0;
  LCD_DisplayStringLine(Line1,(uint8_t *)"        DATA        ");
  if(data_mode == 0)
  {
    if(FA < 0)
    {
        LCD_DisplayStringLine(Line3,(uint8_t *)"     A=NULL        ");   
   }
   else{
    if(FA <= 1000)
    sprintf(lcd_buf ,"     A=%dHz        ",(int)FA);
    else{
        sprintf(lcd_buf ,"     A=%.2lfKHz        ",(float)FA/1000);
    }
    LCD_DisplayStringLine(Line3,(uint8_t *)lcd_buf);
   }
   if(FB < 0)
    {
        LCD_DisplayStringLine(Line4,(uint8_t *)"     B=NULL        ");   
   }
   else{
    if(FB <= 1000)
    sprintf(lcd_buf ,"     B=%dHz        ",(int)FB);
    else{
        sprintf(lcd_buf ,"     B=%.2lfKHz        ",(float)FB/1000);
    }
    LCD_DisplayStringLine(Line4,(uint8_t *)lcd_buf);
   }
  }

else if(data_mode == 1)
{

if(FA > 0) Cyc_passA = 1000000 / FA ; else Cyc_passA = -1;
if(FB > 0) Cyc_passB = 1000000 / FB ; else Cyc_passB = -1;

if(Cyc_passA <0)
{
LCD_DisplayStringLine(Line3,(uint8_t *)"     A=NULL        ");
}
else{
  if(Cyc_passA  <=1000)
{
  sprintf(lcd_buf,"     A=%duS        ",(int)Cyc_passA);
}
else{
  sprintf(lcd_buf,"     A=%.2lfmS        ",(float)Cyc_passA/1000);
}
       LCD_DisplayStringLine(Line3,(uint8_t *)lcd_buf);
}

if(Cyc_passB <0)
{
LCD_DisplayStringLine(Line3,(uint8_t *)"     B=NULL        ");
}
else{
  if(Cyc_passB  <=1000)
{
  sprintf(lcd_buf,"     B=%duS        ",(int)Cyc_passB);
}
else{
  sprintf(lcd_buf,"     B=%.2lfm S        ",(float)Cyc_passB/1000);
}
       LCD_DisplayStringLine(Line4,(uint8_t *)lcd_buf);
}
}

}

 else if(lcd_page == 1)
  {
  data_mode = 0;
   
  sprintf(lcd_buf,"        PARA        ");
  LCD_DisplayStringLine(Line1,(uint8_t *)lcd_buf);

  if(raw == 0 )LCD_SetBackColor(Green);
  else LCD_SetBackColor(Black);
  sprintf(lcd_buf,"     PD=%dHz      ",PD);
  LCD_DisplayStringLine(Line3,(uint8_t *)lcd_buf);

  if(raw == 1)LCD_SetBackColor(Green);
  else LCD_SetBackColor(Black);
  sprintf(lcd_buf,"     PH=%dHz      ",PH);
  LCD_DisplayStringLine(Line4,(uint8_t *)lcd_buf);

  if(raw == 2)LCD_SetBackColor(Green);
  else LCD_SetBackColor(Black);
  sprintf(lcd_buf,"     PX=%dHz       ",PX);
  LCD_DisplayStringLine(Line5,(uint8_t *)lcd_buf);

  LCD_SetBackColor(Black);
  }

  else if(lcd_page == 2)
  {
    raw = 0,data_mode = 0;
    if(clear_flag == 1)
    {
      NDA = NDB = NHA = NHB = 0;
        clear_flag = 0;
    }

  sprintf(lcd_buf,"        RECD:        ");
  LCD_DisplayStringLine(Line1,(uint8_t *)lcd_buf);

  sprintf(lcd_buf,"     NDA=%d           ",NDA);
  LCD_DisplayStringLine(Line3,(uint8_t *)lcd_buf);

  sprintf(lcd_buf,"     NDB=%d           ",NDB);
  LCD_DisplayStringLine(Line4,(uint8_t *)lcd_buf);
  
  sprintf(lcd_buf,"     NHA=%d           ",NHA);
  LCD_DisplayStringLine(Line5,(uint8_t *)lcd_buf);

  sprintf(lcd_buf,"     NHB=%d           ",NHB);
  LCD_DisplayStringLine(Line6,(uint8_t *)lcd_buf);
  }

}

uint8_t key_scan(void)
{

  uint8_t key_val = 0;
  if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0) == GPIO_PIN_RESET)
  {
    key_val = 1;
  }

   if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1) == GPIO_PIN_RESET)
  {
    key_val = 2;
  }

   if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_2) == GPIO_PIN_RESET)
  {
    key_val = 3;
  }

   if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0) == GPIO_PIN_RESET)
  {
    key_val = 4;
  }

  return key_val;
}

void key_proc(void)
{

    if(HAL_GetTick() - key_uwtick < 20) return ;
  key_uwtick = HAL_GetTick();

  static uint8_t key_old = 0;
    uint8_t key_down, key_val,key_up;

    key_val = key_scan();
    key_down = key_val & (key_val ^ key_old);
    key_up =  ~key_val & (key_val ^ key_old);
    key_old = key_val;

  if(key_down == 1)
  {
    if(lcd_page == 1)
    {
      if(raw == 0)
      {
        PD += 100; 
       
        if (PD>1000)
        {
          PD = 1000;
        }
        
      }
      if(raw == 1)
      {
        PH += 100; 
       
        if (PH>10000)
        {
          PH = 10000;
        }
        
      }
      if(raw == 2)
      {
        PX += 100; 
        if (PX>1000)
        {
          PX = 1000;
        }

      }
    }
  }  

    if(key_down == 2)
  {
    if(lcd_page == 1)
    {
      if(raw == 0)
      {
        PD -= 100; 
         if(PD <100)
        {
          PD = 100;
        }
      }
      if(raw == 1)
      {
        PH -= 100; 
         if(PH<1000)
        {
          PH = 1000;
        }
      }
      if(raw == 2)
      {
        PX -= 100; 
        if (PX<-1000)
        {
          PX = -1000;
        }
        
      }
    }
  }  

  
  if(key_down == 3 )
  {
    if(lcd_page == 0)
    {
      data_mode ^= 1; 
    } 
    
    if(lcd_page == 1)
    {
      raw++;
      if(raw > 2)
      {
        raw = 0;
      }

    }

    if(lcd_page == 2){
      key_uwtick3 = HAL_GetTick();
    }


  }

  if(key_down == 4)
  {
    lcd_page ++;
    if(lcd_page > 2 )
    {
    lcd_page = 0;
    }
    LCD_Clear(Black);
  } 

  if(key_up == 3)
  {
     if(lcd_page == 2 && (HAL_GetTick() - key_uwtick3 > 1000))
     {
       clear_flag = 1;

     }
     else clear_flag = 0;

  }

}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim)
{
if(htim == &htim2)//passA
{
  static uint32_t capture_val_old_A = 0;
  uint32_t capture_val_now_A = HAL_TIM_ReadCapturedValue(&htim2, TIM_CHANNEL_1);
  uint32_t capture_val_diff_A = capture_val_now_A - capture_val_old_A;
 
  capture_val_old_A = capture_val_now_A;

cap_time_a = HAL_GetTick();

  if(capture_val_diff_A != 0)
  {
    Fre_passA = (80000000/(80*capture_val_diff_A)) ;
  }
  else Fre_passA = 0 ;

HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
}

if(htim == &htim16)//passB
{
  static uint32_t capture_val_old_B = 0;
  uint32_t capture_val_now_B = HAL_TIM_ReadCapturedValue(&htim16, TIM_CHANNEL_1);
  uint32_t capture_val_diff_B =(uint16_t)(capture_val_now_B - capture_val_old_B);
 
  capture_val_old_B = capture_val_now_B;
cap_time_b = HAL_GetTick();
  if(capture_val_diff_B != 0)
  {
    Fre_passB = (80000000/(80*capture_val_diff_B));
  }
  else Fre_passB = 0 ;

HAL_TIM_IC_Start_IT(&htim16, TIM_CHANNEL_1);
}
}

// ==================== 底层驱动：LED 显示 ====================
void led_disp(uint8_t ucled)
{
  // 1. 熄灭所有 LED (注意：PC8~PC15 拉高是熄灭)
  HAL_GPIO_WritePin(GPIOC, 0xFF << 8, GPIO_PIN_SET);
  // 锁存动作：先拉高，再拉低！把全灭的状态锁死
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET); 

  // 2. 点亮需要亮的 LED (拉低对应引脚)
  HAL_GPIO_WritePin(GPIOC, ucled << 8, GPIO_PIN_RESET);
  // 锁存动作：先拉高，再拉低！把新状态锁死
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);
  HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET);
}

// ==================== 业务逻辑：LED 处理 ====================
void led_proc(void) // 改为 void，不需要外部传参
{

    if(HAL_GetTick() - led_uwtick < 100) return;
  led_uwtick = HAL_GetTick();

  uint8_t ucled = 0x00;
  // 条件1：处于数据界面 (点亮 LD1)
  if(lcd_page == 0)
  {
    ucled |= 0x01; // 使用 |= 叠加状态，下同
  }

  // 条件2：通道 A 标志位 (点亮 LD2)
  if(status1 == 2)
  {
    ucled |= 0x02;
  }

  // 条件3：通道 B 标志位 (点亮 LD3)
  if(status2 == 2)
  {
    ucled |= 0x04;
  }

  // 条件4：任意一个记录值大于等于 3 (点亮 LD8)
  if(NDA >= 3 || NDB >= 3) // 改为逻辑或 ||
  {
    ucled |= 0x80;
  }

  // 综合判定完毕，一次性发给底层去点亮
  led_disp(ucled);
}

void cul_proc(void)
{

if(HAL_GetTick() - cul_uwtick < 10) return;
cul_uwtick = HAL_GetTick();

  if(HAL_GetTick() - cap_time_a > 500) Fre_passA = 0;
  if(HAL_GetTick() - cap_time_b > 500) Fre_passB = 0;


FA = Fre_passA + PX; 
FB = Fre_passB + PX; 

wait_uwtick++;
if(wait_uwtick < 300)
{
  if(FA_MAX < FA)  FA_MAX = FA;
  if(FA_MIN > FA)  FA_MIN = FA;
  if(FB_MAX < FB)  FB_MAX = FB;
  if(FB_MIN > FB)  FB_MIN = FB;
}
else
{
  if(FA_MAX - FA_MIN > PD)NDA++;
  if(FB_MAX - FB_MIN > PD)NDB++;
  wait_uwtick = 0;
  FA_MAX = 0;
  FA_MIN = 50000;
  FB_MAX = 0;
  FB_MIN = 50000;
}




if(FA > PH && status1 == 1) {NHA ++;} 
if(FB > PH && status2 == 1) {NHB ++;} 

if(FA < PH) {status1 = 1;}
else if (FA > PH) {status1 = 2;}
if(FB < PH) {status2 = 1;}
else if (FB > PH) {status2 = 2;}



}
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
  MX_TIM16_Init();
  /* USER CODE BEGIN 2 */
LCD_Init();
LCD_Clear(Black);
LCD_SetTextColor(White);
LCD_SetBackColor(Black);
HAL_TIM_IC_Start_IT(&htim2, TIM_CHANNEL_1);
HAL_TIM_IC_Start_IT(&htim16, TIM_CHANNEL_1);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    key_proc();
    lcd_proc();
    cul_proc();
    led_proc();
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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV2;
  RCC_OscInitStruct.PLL.PLLN = 20;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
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
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  * where the assert_param error has occurred.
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
