/**
 * Main source of the firmware.
 */

#include "main.h"

static int32_t i = 0;

int main(void)
{
	HAL_Init();

	configOscClk();
	configDebugPort();

	printLog("\nThe firmware is running...");
	printLog("System clock is set to %ld HZ.", SystemCoreClock);
	
	while (1)
	{
		printLog("Hello from STM32! (#%ld)", i++);
		HAL_Delay(2000);
	}

	return EXIT_SUCCESS;
}
