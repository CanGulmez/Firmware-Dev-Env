/**
 * Main source of the firmware.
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
