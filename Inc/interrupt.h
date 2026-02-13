/*
 * interrupt.h
 *
 *  Created on: Jan 29, 2026
 *      Author: Matija
 */

#ifndef INC_INTERRUPT_H_
#define INC_INTERRUPT_H_

#include "stm32f4xx_hal.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);

#endif /* INC_INTERRUPT_H_ */
