/*
 * button.h
 *
 *  Created on: Aug 11, 2025
 *      Author: Warch
 *      PS: It works, but at what cost :(
 */

#ifndef BUTTON_H_
#define BUTTON_H_

#include "stm32f407vg-disc1-pins.h"
#include "gpio.h"
#include "delay.h"

static volatile uint8_t btn_flag = 0;
static uint32_t last_press = 0;

static inline void BUTTON_setup(void){
	__disable_irq();
	RCC->AHB1ENR |= 1;	//enables clock for GPIOA where user button is located on pin PA0
//irq settings
	RCC->APB2ENR |= 1 << 14;	//enables clock for SYSCFG
	SYSCFG->EXTICR[0] |= 0;		//maps PA0 to EXTIO

	EXTI->IMR |= 1 << 0;		//unmasks line0
	EXTI->RTSR |= 1 << 0;		//rising trigger (detection on rising edge)

	NVIC_EnableIRQ(EXTI0_IRQn);

	__enable_irq();
}

void EXTI0_IRQHandler(void) {
    if (EXTI->PR & (1 << 0)) {
    	last_press = Ticks;
    	btn_flag = 1;
        EXTI->PR |= (1 << 0);
    }
}


static inline uint8_t button_read(void){
    if ((Ticks - last_press) < 20UL && btn_flag){
    	return 0;
    }

    if(btn_flag){
    	btn_flag = 0;
    	return 1;
    }
    return 0;
}

#endif /* BUTTON_H_ */
