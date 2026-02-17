/*
 * gpio.h
 *
 *  Created on: Aug 8, 2025
 *      Author: Warch
 *      PS: My mastrpies
 */

#ifndef GPIO_H_
#define GPIO_H_

#include "stm32f407vg-disc1-pins.h"

static inline uint32_t get_pin_GPIO_offset(pins pin);
static inline void set_output(pins pin,uint8_t output);
static inline uint32_t get_input(pins pin);


typedef enum MODE {
	INPUT	 	= 	0,
	OUTPUT 	 	= 	1,
	ALTERNATE	=  	2,
	ANALOG	 	=  	3
}MODE;

typedef enum OSPEED {
	LOW			=	0,
	MEDIUM		=	1,
	HIGH		=	2,
	VERY_HIGH	=	3
}OSPEED;

typedef enum OTYPE {
	PUSH_PULL 	=	0,
	OPEN_DRAIN  =	1
}OTYPE;

typedef enum PULLTYPE {
	NO_PULL		=	0,
	PULL_UP		=	1,
	PULL_DOWN	=	2,
	RESERVED	=	3
}PULLTYPE;



static inline void pin_setup(pins pin, MODE mode, OSPEED output_speed, OTYPE output_type, PULLTYPE pull_type){
uint32_t offset = get_pin_GPIO_offset(pin);
GPIO_TypeDef* GPIOx = ((GPIO_TypeDef*) (GPIOA_BASE + offset));
pin = pin%16;

	GPIOx->MODER	 |= mode		 << pin * 2;
	GPIOx->OSPEEDR	 |= output_speed << pin * 2;
	GPIOx->OTYPER	 |= output_type	 << pin;
	GPIOx->PUPDR 	 |= pull_type	 << pin * 2;
};

static inline void set_output(pins pin,uint8_t output){

uint32_t offset = get_pin_GPIO_offset(pin);
GPIO_TypeDef* GPIOx = ((GPIO_TypeDef*) (GPIOA_BASE + offset));

if (output)
    GPIOx->BSRR = 1 << (pin % 16);       // Set bit
else
    GPIOx->BSRR = 1 << ((pin % 16) + 16); // Reset bit
};

static inline uint32_t get_input(pins pin){

uint32_t offset = get_pin_GPIO_offset(pin);
GPIO_TypeDef* GPIOx = ((GPIO_TypeDef*) (GPIOA_BASE + offset));

return (GPIOx->IDR >> (pin % 16)) & 0x1;
};

static inline uint32_t get_pin_GPIO_offset(pins pin){
	return (pin/16)*0x0400UL;
};


#endif /* GPIO_H_ */
