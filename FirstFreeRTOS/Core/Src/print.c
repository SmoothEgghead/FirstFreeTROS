/*
 * print.c
 *
 *  Created on: Jul 27, 2026
 *      Author: smoot
 */

#include "print.h"
#include <stdio.h>
#include <stdarg.h>
#include "FreeRTOS.h"
#include "semphr.h"

static SemaphoreHandle_t uartMutex;

void print_init(){
	uartMutex = xSemaphoreCreateMutex();
}

void safe_printf(const char *fmt, ...){
	xSemaphoreTake(uartMutex, portMAX_DELAY);
	va_list args;
	va_start(args, fmt);
	vprintf(fmt, args);
	va_end(args);
	xSemaphoreGive(uartMutex);
}
