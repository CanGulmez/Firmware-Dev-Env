/**
 ******************************************************************************
 * @file 	main.c
 * @author 	Can Gulmez
 * @brief 	The main implementation of the firmware
 * 
 ******************************************************************************
 * @attention
 * 
 * Copyright (c) 2026 Can Gulmez.
 * All rights reserved.
 * 
 * This software is licensed under the MIT License.
 * 
 ******************************************************************************
 */
#include "main.h"

int main(void)
{
	int32_t i = 0;

	HAL_Init();

	config_osc_clk();
	config_debug();

	println("\nThe firmware is running...");
	println("System clock is set to %ld MHz.", SystemCoreClock / 1000000);

	while (1)
	{
		println("Hello from STM32! (#%ld)", i++);
		HAL_Delay(2000);
	}

	return EXIT_SUCCESS;
}
