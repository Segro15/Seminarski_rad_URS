/*
 * interrupt.c
 *
 *  Created on: Jan 29, 2026
 *      Author: Matija
 */
#include "interrupt.h"
#include "display.h"
#include "main.h"
#include "tim.h"

extern volatile uint8_t display_digits[3];
extern volatile uint16_t timer_seconds;
extern volatile uint8_t countdown_running;
extern volatile uint8_t alarm_active;
extern volatile uint16_t alarm_ticks;

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
	if(htim->Instance == TIM3){  //provjera prekida
		static uint8_t current = 0; //trenutna znamenka
		static uint16_t tick1s = 0; //programski timer za brojanje 1s
		digitsOff();                        // gasenje svih znamenki
		lightNumber(display_digits[current]);   // postavljanje segmenata za trenutnu znamenku
		if (current == 0) {
		         HAL_GPIO_WritePin(GPIOA, SEG_PD, GPIO_PIN_SET); // upali tocku
		 } else {
		         HAL_GPIO_WritePin(GPIOA, SEG_PD, GPIO_PIN_RESET);
		          }
		__NOP(); __NOP(); //kratka pauza
	    switchDigit(current);               // upali trenutnu znamenku
	    current = (current + 1) % 3;   //pomakni se na sljedecu 0->1->2->0
		tick1s++; //povecaj programski timer
		if (tick1s >= 1000) {   // kada prode jedna sekunda, kreni ispocetka brojati
		tick1s = 0;
		if (countdown_running && timer_seconds > 0) {
		     timer_seconds--;//ako vrijeme tece i ima sekundi na brojacu, smanji sekunde na timeru
		    }}
		uint8_t minutes = timer_seconds / 60;  //minute
		uint8_t seconds = timer_seconds % 60; //sekunde
		display_digits[0] = minutes;       // prva znamenka, znamenka za minute
		display_digits[1] = seconds / 10;  // druge znamenka, desetice
		display_digits[2] = seconds % 10;  // treca znamenka, jedinice
		if (countdown_running) {
		HAL_GPIO_WritePin(RED_LED_PORT, RED_LED_PIN, GPIO_PIN_SET); //kada tece timer,pecnica radi
		HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED_PIN , GPIO_PIN_RESET);
		} else {
		HAL_GPIO_WritePin(GREEN_LED_PORT, GREEN_LED_PIN, GPIO_PIN_SET); //kada ne tece timer, pecnica ne radi
		HAL_GPIO_WritePin(RED_LED_PORT, RED_LED_PIN, GPIO_PIN_RESET);
		 }
		// Alarm
		if (timer_seconds == 0 && countdown_running) {
		countdown_running = 0;
		alarm_active = 1;
		alarm_ticks = 0;
		__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, 100);
		HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
		 }
		if (alarm_active) {
		   alarm_ticks++;
		if (alarm_ticks >= 3000) { // 3 seconds
		 HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_2);
	     alarm_active = 0;
		}}
	}
}
