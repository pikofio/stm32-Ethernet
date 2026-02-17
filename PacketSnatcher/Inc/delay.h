/*
 * delay.h
 *
 *  Created on: Aug 11, 2025
 *      Author: Warch
 *      PS: What took you so long?
 */

#ifndef DELAY_H_
#define DELAY_H_

volatile uint32_t Ticks;							//this is equivalent for i in for loop

void SysTick_Handler(void) { Ticks++; }			//SysTick Interupt handler, happens everytime SysTick gets to 0 (i think)

static inline void delay_ms(uint32_t time)		//creates delay in ms base on inputted time(1 time == 1 ms)
{
	uint32_t start = Ticks;

	while ((Ticks - start) < time);
}

#endif /* DELAY_H_ */
