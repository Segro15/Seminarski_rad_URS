/*
 * display.c
 *
 *  Created on: Jan 6, 2026
 *      Author: Matija
 */
#include "display.h"

// Digit pinovi
uint16_t digit_pin[3] = {GPIO_PIN_0, GPIO_PIN_1, GPIO_PIN_2};
GPIO_TypeDef* digit_port[3] = {GPIOB, GPIOB, GPIOB};

//tipkala
GPIO_TypeDef* button_port[4] = {GPIOB, GPIOB, GPIOB, GPIOB};

void lightNumber(int numberToDisplay) { /*ukljucivanje segmenata ovisno o broju koji zelimo*/
    #define SEGMENT_ON GPIO_PIN_SET
    #define SEGMENT_OFF GPIO_PIN_RESET

    HAL_GPIO_WritePin(SEG_PORT_A, SEG_A|SEG_B|SEG_E|SEG_F|SEG_G|SEG_PD, SEGMENT_OFF);
    HAL_GPIO_WritePin(SEG_PORT_B, SEG_C|SEG_D, SEGMENT_OFF); /*postavljanje svega u 0*/

    switch(numberToDisplay) {
          case 0:
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_A|SEG_B|SEG_E|SEG_F, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_C|SEG_D, SEGMENT_ON);
              break;
          case 1:
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_C, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_D, SEGMENT_OFF);
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_B, SEGMENT_ON);
              break;
          case 2:
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_A|SEG_B|SEG_E|SEG_G, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_D, SEGMENT_ON);
              break;
          case 3:
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_A|SEG_B|SEG_G, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_C|SEG_D, SEGMENT_ON);
              break;
          case 4:
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_F|SEG_B|SEG_G, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_C, SEGMENT_ON);
              break;
          case 5:
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_A|SEG_F|SEG_G, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_C|SEG_D, SEGMENT_ON);
              break;
          case 6:
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_A|SEG_F|SEG_E|SEG_G, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_C|SEG_D, SEGMENT_ON);
              break;
          case 7:
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_A|SEG_B, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_C, SEGMENT_ON);
              break;
          case 8:
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_A|SEG_B|SEG_E|SEG_F|SEG_G, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_C|SEG_D, SEGMENT_ON);
              break;
          case 9:
              HAL_GPIO_WritePin(SEG_PORT_A, SEG_A|SEG_B|SEG_F|SEG_G, SEGMENT_ON);
              HAL_GPIO_WritePin(SEG_PORT_B, SEG_C|SEG_D, SEGMENT_ON);
              break;
          case 10: /* ne postoji */ break;
      }
}

void digitsOff(void) { /*iskljucivanje svih znamenki*/
  HAL_GPIO_WritePin(digit_port[0],digit_pin[0],GPIO_PIN_RESET);
  HAL_GPIO_WritePin(digit_port[1],digit_pin[1], GPIO_PIN_RESET);
  HAL_GPIO_WritePin(digit_port[2],digit_pin[2], GPIO_PIN_RESET);
}

void switchDigit(int digit) { /*algoritam za ukljucivanje znamenke*/
	digitsOff();
    switch(digit){
    case 0: HAL_GPIO_WritePin(digit_port[0],digit_pin[0],GPIO_PIN_SET); break;
    case 1: HAL_GPIO_WritePin(digit_port[1],digit_pin[1],GPIO_PIN_SET); break;
    case 2: HAL_GPIO_WritePin(digit_port[2],digit_pin[2],GPIO_PIN_SET); break;
    }
}



