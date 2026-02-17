/*
 * uart.h
 *
 *  Created on: Aug 14, 2025
 *      Author: Warch
 */

#ifndef UART_H_
#define UART_H_

#include "gpio.h"
static inline uint16_t baudrate_calculate(uint16_t desired_speed);

static inline void UART_setup(void){
	__disable_irq();

	RCC->APB2ENR |= 1 << 4;	//enable clock for USART1
	RCC->AHB1ENR |= 1 << 1;	//enable APIOB

	pin_setup(PB6, ALTERNATE, VERY_HIGH, 0, 0);		//TX
	pin_setup(PB7, ALTERNATE, 0, 0,0);				//RX

	GPIOB->AFR[0] |= 7 << 24;
	GPIOB->AFR[0] |= 7 << 28;

	USART1->CR1 |= 1 << 13;		//enable USART

	USART1->CR1	|= 0 << 12;		//M bit for defining word length
	USART1->CR2 |= 0 << 12;		//stop bits selection on bits 12,13, 1,2,0.5,1.5

	USART1->CR1 |= USART_CR1_TE | USART_CR1_RE;

	USART1->BRR |= baudrate_calculate(9600);

	__enable_irq();
}

static inline uint16_t baudrate_calculate(uint16_t desired_speed){
	uint16_t BRR = (SystemCoreClock + (desired_speed/2)) / desired_speed;
	return BRR;
}

static inline uint8_t UART_write_char(char ch){

	while((USART1->SR & (1 << 7))==0);	//TXE
	USART1->DR = ch;				//write data into data register
	while((USART1->SR & (1 << 6))==0);	//TC

	return 0;
}

static inline uint8_t UART_write(char * ch){
	while((USART1->SR & (1 << 7))==0);	//TXE
	for(uint8_t i = 0; *(ch+i)!='\0';i++)
	{
		USART1->DR = *(ch+i);	//write data into data register
		while((USART1->SR & (1 << 6))==0);	//TC
	}

	USART1->DR = '\n';	//write data into data register
	while((USART1->SR & (1 << 6))==0);	//TC
	USART1->DR = '\r';	//write data into data register
	while((USART1->SR & (1 << 6))==0);	//TC

	return 0;
}

static inline uint8_t UART_read_char(){
	char buffer;

	while((USART1->SR & (1 << 5))==0);	//RXNE
	buffer = USART1->DR;
	return buffer;
}

#endif /* UART_H_ */
