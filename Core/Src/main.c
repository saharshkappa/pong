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
#include "main.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include <stdlib.h>
#include <math.h>
I2C_HandleTypeDef hi2c1;

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);

  volatile int paddle1y=0;
  int paddleHeight=11;
  int paddleErrorRate=15,error;
int main(void){
  int paddle2y=SSD1306_HEIGHT-1-paddleHeight;
  int score1=0,score2=0;
  static int lastFrame=0;
  int gameStarted=0;
  char s1[5],s2[5];

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_I2C1_Init(); 
  
   srand(HAL_GetTick());
  float VEL=4;
  float velX,velY;
  float ballX=64,ballY=32;

    ssd1306_Init();
    ssd1306_Fill(Black);
    ssd1306_UpdateScreen();
    ssd1306_FillRectangle(0,paddle1y,1,paddle1y+paddleHeight, White);
    ssd1306_FillRectangle(SSD1306_WIDTH-2,paddle2y,SSD1306_WIDTH-1,paddle2y+paddleHeight,White);
    ssd1306_DrawCircle((int)ballX,(int)ballY,1,White);
    itoa(score1,s1,10);
    itoa(score2,s2,10);
    ssd1306_SetCursor(52,16);
     ssd1306_WriteString(s1, Font_6x8, White);
     ssd1306_SetCursor(76,16);
     ssd1306_WriteString(s2, Font_6x8, White);
     ssd1306_SetCursor(24,16);
     ssd1306_WriteString("Press to Start", Font_6x8, White);
    ssd1306_UpdateScreen();
    
  while (1)
  {
    /* USER CODE END WHILE */
     // HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
    // HAL_Delay(100);
    HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_RESET);
    HAL_Delay(100);
    if(gameStarted==0){
      if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_8)==GPIO_PIN_SET||HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_9)==GPIO_PIN_SET){
         srand(HAL_GetTick());
        velX=-VEL*((float)(rand()%(100-50+1)+50)/100.0f);
        velY=sqrt(VEL*VEL-velX*velX); 
        if(rand()% 2==0) 
          velY=-velY; 
        ssd1306_Fill(Black);
        ssd1306_UpdateScreen();
        gameStarted=1;
      }
    }
    else{
    ssd1306_Fill(Black);
    if(HAL_GetTick()-lastFrame>=33){
        lastFrame=HAL_GetTick();
        ballX+=velX;//time is constant
        ballY+=velY;//time is constant
        error=((rand()%101)>=paddleErrorRate)?1:0;
        if(velX>0&&ballX>48){
        if(ballY<paddle2y&&error){
            if(paddle2y>4){
              paddle2y-=3;
            }
            else if(paddle2y>0){
              paddle2y=0;
             }
        }
        if(ballY>paddle2y+paddleHeight&&error){
            if(paddle2y<SSD1306_HEIGHT-1-paddleHeight-3){
              paddle2y+=3;
             }
             else if(paddle2y<SSD1306_HEIGHT-1-paddleHeight){
              paddle2y=SSD1306_HEIGHT-paddleHeight-1;
            }
        }
      }
        

        if(ballY<2){
            ballY=3;
            velY=-velY;
        }
        if(ballY>62){
            ballY=61;
            velY=-velY;
        }

          if (ballX<=4){
            if(ballY>=paddle1y-2&&ballY<=paddle1y+paddleHeight+2){
              ballX=5;
              velX=-velX;
            }
          else{
           score2++;
            ballX=64;
            ballY=32;
            HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
            velX=VEL*((float)(rand()%(100-50+1)+50)/100.0f);
            velY=sqrt(VEL*VEL-velX*velX);
            if(rand()%2==0) 
                velY=-velY;
          }
        }
        if(ballX>=124){
          if(ballY>=paddle2y-2&&ballY<=paddle2y+paddleHeight+2){
            ballX=123;  
            velX=-velX;
          }
          else{
          HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
            score1++;
            ballX=64;
            ballY=32;
            velX=-VEL*((float)(rand()%(100-50+1)+50)/100.0f);
            velY=sqrt(VEL*VEL-velX*velX);
            if(rand()%2==0) 
              velY=-velY;
          }
        }
   }
    ssd1306_FillRectangle(0,paddle1y,1,paddle1y+paddleHeight, White);
    ssd1306_FillRectangle(SSD1306_WIDTH-2,paddle2y,SSD1306_WIDTH-1,paddle2y+paddleHeight,White);
    ssd1306_DrawCircle((int)ballX,(int)ballY,1,White);
    itoa(score1,s1,10);
    itoa(score2,s2,10);
    ssd1306_SetCursor(52,16);
     ssd1306_WriteString(s1, Font_6x8, White);
     ssd1306_SetCursor(76,16);
     ssd1306_WriteString(s2, Font_6x8, White);
    ssd1306_UpdateScreen();
  }
    /* USER CODE BEGIN 3 */
}
  /* USER CODE END 3 */
}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin){
    uint32_t currentTime = HAL_GetTick();
    if (GPIO_Pin==GPIO_PIN_8){
        static uint32_t last8 = 0;
        if (currentTime-last8>100) {
            HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
             if(paddle1y>5){
              paddle1y-=6;
            }
              else if(paddle1y>0){
              paddle1y=0;
             }
            last8=currentTime;
        }
    }

    if (GPIO_Pin==GPIO_PIN_9){        
        static uint32_t last9=0;
        if (currentTime-last9>100) {
          HAL_GPIO_WritePin(GPIOC,GPIO_PIN_13,GPIO_PIN_SET);
            if(paddle1y<SSD1306_HEIGHT-1-paddleHeight-6){
              paddle1y+=6;
             }
             else if(paddle1y<SSD1306_HEIGHT-paddleHeight-1){
              paddle1y=SSD1306_HEIGHT-paddleHeight-1;
            }
            last9=currentTime;
        }
    }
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
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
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
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{
  /* USER CODE BEGIN I2C1_Init 0 */
  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */
  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */
  /* USER CODE END I2C1_Init 2 */

}
/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */
  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin : PC13 */
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA8 PA9 */
  GPIO_InitStruct.Pin = GPIO_PIN_8|GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */
  /* USER CODE END MX_GPIO_Init_2 */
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
