/*
 * display.h
 *
 *  Created on: Jan 6, 2026
 *      Author: Matija
 */

#ifndef INC_DISPLAY_H_
#define INC_DISPLAY_H_

#include "stm32f4xx_hal.h"

// Segmenti 7-segmentnog displeja
#define SEG_A GPIO_PIN_0
#define SEG_B GPIO_PIN_8
#define SEG_C GPIO_PIN_14 //PROMIJINJENO SA PA2 PB14
#define SEG_D GPIO_PIN_15 // PROMIJENJ PB15
#define SEG_E GPIO_PIN_4
#define SEG_F GPIO_PIN_5
#define SEG_G GPIO_PIN_6
#define SEG_PD GPIO_PIN_7
#define SEG_PORT_A GPIOA
#define SEG_PORT_B GPIOB

// Tipkala
#define BUTTON1 GPIO_PIN_5
#define BUTTON2 GPIO_PIN_6
#define BUTTON3 GPIO_PIN_8
#define BUTTON4 GPIO_PIN_9

// Buzzer
#define SPEAKER_PIN GPIO_PIN_1
#define SPEAKER_PORT GPIOA

//LED
#define GREEN_LED_PIN GPIO_PIN_2
#define GREEN_LED_PORT GPIOC

#define RED_LED_PIN   GPIO_PIN_3
#define RED_LED_PORT GPIOC

#define TIMER_PRESET_SECONDS 60 // pocetna vrijednost timera

void lightNumber(int numberToDisplay);
void digitsOff(void);
void switchDigit(int digit);


#endif /* INC_DISPLAY_H_ */
