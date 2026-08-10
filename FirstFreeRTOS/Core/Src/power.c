/*
 * power.c
 *
 *  Created on: Aug 1, 2026
 *      Author: smoot
 */

#include "power.h"
#include "main.h"
#include "print.h"

#define WAKEUP_HZ 2000u

extern RTC_HandleTypeDef hrtc;
extern TIM_HandleTypeDef htim2;
extern UART_HandleTypeDef huart2;

extern void SystemClock_Config(void);

void power_sleep_seconds(uint32_t secs){
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, 0);

	HAL_RTCEx_SetWakeUpTimer_IT(&hrtc, secs * WAKEUP_HZ, RTC_WAKEUPCLOCK_RTCCLK_DIV16);

	HAL_SuspendTick();

	HAL_PWREx_EnterSTOP2Mode(PWR_STOPENTRY_WFI);

	SystemClock_Config();
	HAL_ResumeTick();
	HAL_RTCEx_DeactivateWakeUpTimer(&hrtc);

}
