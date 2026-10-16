/**
 * Main header of the firmware.
 */

/* Libraries */

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <unistd.h>
#include <math.h>
#include <ctype.h>
#include <fcntl.h>
#include <signal.h>

#include "stm32f4xx_hal.h"

/* Global and general definitions */

#define BUFFER_SIZE			64

#define _FILE				__FILE__
#define _LINE				__LINE__

#define STATUS(status) 		((status == HAL_ERROR) ? "ERROR" : \
							 (status == HAL_BUSY) ? "BUSY" : \
							 (status == HAL_TIMEOUT) ? "TIMEOUT" : \
							 "UNDEFINED")

/* Peripheral handlers */

extern RCC_OscInitTypeDef iosc;
extern RCC_ClkInitTypeDef iclk;
extern GPIO_InitTypeDef igpio;
extern UART_HandleTypeDef husart2;

/*****************************************************************************/
/*****************************************************************************/

/**
 * Transmit the logs from MCU to PC over serial UART line.
 */
#define printLog(format, ...)												\
{																			\
	char buffer[BUFFER_SIZE];												\
																			\
	snprintf(buffer, BUFFER_SIZE, format "\r\n", ##__VA_ARGS__);			\
	HAL_UART_Transmit(&husart2, (uint8_t*)buffer, strlen(buffer), 			\
		HAL_MAX_DELAY);														\
}

/**
 * Transmit the HAL error from MCU to PC over serial UART line.
 */
#define printError(status, format, ...)										\
{																			\
	char buffer[BUFFER_SIZE];												\
																			\
	snprintf(buffer, BUFFER_SIZE, "*** " format 	" (STATUS = %s) "		\
		"(%s::%d) ***\r\n", ##__VA_ARGS__, STATUS(status), _FILE, _LINE);	\
	HAL_UART_Transmit(&husart2, (uint8_t*)buffer, strlen(buffer), 			\
		HAL_MAX_DELAY);														\
}

/*****************************************************************************/
/*****************************************************************************/

/* Function prototypes */

int _fstat(int, struct stat *);
int _read(int, char *, int);
int _write(int, char *, int);
int _lseek(int, int, int);
int _close(int);
pid_t _getpid(void);
int _isatty(int);
int _kill(pid_t, int);

void configOscClk(void);
void configDebugPort(void);

void SysTick_Handler(void);
