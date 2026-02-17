/*
 * leds.h
 *
 *  Created on: Aug 11, 2025
 *      Author: Warch
 *      PS: Legs
 */

#ifndef LEDS_H_
#define LEDS_H_

#include "gpio.h"
#include "delay.h"

typedef enum leds{
	LED_GREEN	=	PD12,
	LED_ORANGE	=	PD13,
	LED_RED		=	PD14,
	LED_BLUE	=	PD15
}leds;

static inline void LEDS_setup(void){

	RCC->AHB1ENR |= 1 << 3;				//enabling clock for GPIOD

	for(uint8_t i = 12 ; i < 16 ; i++){
		GPIOD->MODER |= OUTPUT << i * 2;
	};
};

static inline void set_led_on(leds led){
	GPIOD->ODR |= 1 << led%16;
};

static inline void set_led_off(leds led){
	GPIOD->BSRR |= 1 << ((led%16)+16);
};
static inline void led_toggle(leds led){
	GPIOD->ODR ^= 1 << led%16;
};
static inline void led_blink(leds led,uint32_t delay,int reps){
	for(uint8_t i = 0 ; i < reps ; i++)
	{
		set_led_on(led);
		delay_ms(delay);
		set_led_off(led);
		delay_ms(delay);
	}
};
#endif /* LEDS_H_ */
