/*
 * keypad.h
 *
 *  Created on: Aug 13, 2025
 *      Author: Warch
 */

#ifndef KEYPAD_H_
#define KEYPAD_H_

#include "gpio.h"
#include "leds.h"
#include "delay.h"

#define row 4
#define col 4

typedef enum KEY_ROW{
	ROW1	=	PD0,
	ROW2	=	PD1,
	ROW3	=	PD2,
	ROW4	=	PD3
}KEY_ROW;

typedef enum KEY_COL{
	COL1	=	PD6,
	COL2	=	PD7,
	COL3	=	PD8,
	COL4	=	PD9
}KEY_COL;

uint8_t keypad[col][row]={
	{'7','8','9','d'},
	{'4','5','6','c'},
	{'1','2','3','b'},
	{'*','0','#','a'}
};

//ROW JE INPUT!!

static inline void KEYPAD_setup(){
__disable_irq();

for(uint8_t row_t = 0;row_t < row;row_t++)
{
	pin_setup(ROW1+row_t, INPUT, 0, PUSH_PULL, PULL_UP);
}

for(uint8_t col_t = 0;col_t < col;col_t++)
{
	pin_setup(COL1+col_t, OUTPUT, 0, PUSH_PULL,NO_PULL);
	set_output(COL1+col_t,1);
}

__enable_irq();
//GPIOD->ODR |= (0 << 6);
}

static inline uint8_t keypad_read(void){

for(uint8_t row_t = 0;row_t < 4;row_t++)
{
	for(uint8_t col_t = 0;col_t < 4;col_t++){

		set_output(COL1+col_t,0);

		if(get_input(ROW1+row_t)==0)
		{
			set_output(COL1+col_t,1);
			return keypad[col_t][row_t];
		}

		set_output(COL1+col_t,1);
	}
}
return 0;
}


#endif /* KEYPAD_H_ */
