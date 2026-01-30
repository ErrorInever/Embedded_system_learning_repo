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
#include <stdint.h>

// LED2: port PA5 (22pin). Bus AHB1.
//  RCC address: 0x4002 3800 - 0x4002 3BFF. AHB1ENR register offset: 0x30
#define RCC_AHB1ENR_ADDR 0x40023830UL
// GPIO address: 0x4002 0000 - 0x4002 03FF. 
// GPIOA MODER offset: 0x00
#define GPIOA_MODER_ADDR 0x40020000UL
// GPIOA ODR offset: 0x14
#define GPIOx_ODR_ADDR 0x40020014UL

int main(void) {
  volatile uint32_t *RCC_AHB1ENR = (volatile uint32_t *)RCC_AHB1ENR_ADDR;
  volatile uint32_t *GPIOA_MODER = (volatile uint32_t *)GPIOA_MODER_ADDR;
  volatile uint32_t *GPIOx_ODR = (volatile uint32_t *)GPIOx_ODR_ADDR;
  // RCC on
  *RCC_AHB1ENR |= (1 << 0);
  // Reset MODER
  *GPIOA_MODER &= ~(3 << 10);
  // Set output mode 0b01
  *GPIOA_MODER |= (1 << 10);

  while (1) {
    // switching log state
    *GPIOx_ODR ^= (1 << 5);
    // delay ~ .5 sec
    for(volatile uint32_t i = 0; i<500000; i++);
  }
}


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
