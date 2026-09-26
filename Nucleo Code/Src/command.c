/*
 * command.c
 *
 *  Created on: Sep 26, 2026
 *      Author: owenn
 */

#include "command.h"
#include "usart.h"

void Process_cmd(const char *cmd) {
	if (strcmp(cmd, "*IDN?") == 0) {
		USART3_WriteStr("STM32Microelectronics, Nucleo-144, STM32F767ZIx, v1.0\r\n");
	}
	else if (strncmp(cmd, "OUTP:LED ", 9) == 0) {
		const char *param=cmd+9;
		if (strcmp(param,"1")==0 || strcmp(param,"ON")==0) {
			GPIO_WritePin(GPIOB, P7, 1);
		} else if (strcmp(param,"0") == 0 || strcmp(param,"OFF") == 0) {
			GPIO_WritePin(GPIOB, P7, 0);
		} else {
			USART3_WriteStr("ERROR: Invalid Parameter\r\n");
		}
	} else if (strcmp(cmd, "MEAS:LED?") == 0) {
		if (GPIO_ReadPin(GPIOB, P7)) {
			USART3_WriteStr("1\r\n");
		} else {
			USART3_WriteStr("0\r\n");
		}
	} else {
		USART3_WriteStr("UNKNOWN COMMAND\r\n");
	}
}
