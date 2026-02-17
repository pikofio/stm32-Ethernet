/*
 * ethernet.h
 *
 *  Created on: Aug 14, 2025
 *      Author: Warch
 */

#ifndef ETHERNET_H_
#define ETHERNET_H_

typedef enum RMII_PIN {
	ETH_REF_CLK = PA1,
	ETH_MDIO 	= PA2,
	ETH_CRS_DV 	= PA7,
	ETH_TX_EN 	= PB11,
	ETH_TXD0 	= PB12,
	ETH_TXD1 	= PB13,
	ETH_MDC 	= PC1,
	ETH_RXD0 	= PC4,
	ETH_RXD1 	= PC5
}RMII_PIN;

static inline void RCC_setup(void);
static inline void PIN_setup(void);
static inline void SMI_setup(void);
static inline void MAC_setup(void);
static inline void DMA_setup(void);

static inline void ETH_setup(void){
	__disable_irq();

	RCC_setup();
	PIN_setup();
	SMI_setup();
	MAC_setup();
	DMA_setup();

	__enable_irq();
}

static inline void RCC_setup(void){
	RCC -> AHB1ENR |= RCC_AHB1ENR_GPIOAEN | RCC_AHB1ENR_GPIOBEN | RCC_AHB1ENR_GPIOCEN;	//enable clocks for required pins (ports A, B, C for RMII)
	RCC -> AHB1ENR |= RCC_AHB1ENR_ETHMACRXEN | RCC_AHB1ENR_ETHMACTXEN | RCC_AHB1ENR_ETHMACEN; //enable clocks for MAC, TX, and RX
	//RCC -> AHB1ENR |= RCC_AHB1ENR_ETHMACPTPEN; //enables PTP clock	//optional, only if using PTP comm
}

static inline void PIN_setup(void){
	pin_setup(ETH_REF_CLK, ALTERNATE, VERY_HIGH, 0, NO_PULL);
	pin_setup(ETH_MDIO, ALTERNATE, VERY_HIGH, PUSH_PULL, PULL_UP);
	pin_setup(ETH_CRS_DV, ALTERNATE, VERY_HIGH, PUSH_PULL, NO_PULL);
	pin_setup(ETH_TX_EN, ALTERNATE, VERY_HIGH, PUSH_PULL, PULL_DOWN);
	pin_setup(ETH_TXD0, ALTERNATE, VERY_HIGH, PUSH_PULL, PULL_DOWN);
	pin_setup(ETH_TXD1, ALTERNATE, VERY_HIGH, PUSH_PULL, PULL_DOWN);
	pin_setup(ETH_MDC, ALTERNATE, VERY_HIGH, PUSH_PULL, NO_PULL);
	pin_setup(ETH_RXD0, ALTERNATE, VERY_HIGH, PUSH_PULL, PULL_DOWN);
	pin_setup(ETH_RXD1, ALTERNATE, VERY_HIGH, PUSH_PULL, PULL_DOWN);

	GPIOA->AFR[0] |= (0 << 4) | (0 << 8) | (0 << 28);
	GPIOB->AFR[1] |= (0 << 12)| (0 << 16)| (0 << 20);
	GPIOC->AFR[0] |= (0 << 4) | (0 << 16)| (0 << 20);

	GPIOA->AFR[0] |= (11 << 4) | (11 << 8) | (11 << 28);
	GPIOB->AFR[1] |= (11 << 12)| (11 << 16)| (11 << 20);
	GPIOC->AFR[0] |= (11 << 4) | (11 << 16)| (11 << 20);
}


static inline void SMI_setup(void){
	ETH->MACMIIAR |= 0b100 << 2;						//sets clock divider from range
	ETH->MACMIIAR |= 1 << 11;							//PHY address selection
	//register desc at page 1200
}

static inline void MAC_setup(void){
	SYSCFG->PMC |= 1 << 23;								// select RMII  as preferred mode
}

static inline void DMA_setup(void){

}

static inline void SMI_write(uint8_t reg_offset,uint16_t data){
	while(ETH->MACMIIAR & ETH_MACMIIAR_MB);				//wait for MDIO line to empty

	ETH->MACMIIDR = data;								//load data into data register

	ETH->MACMIIAR |= reg_offset << 6;					//select desired register to write to

	ETH->MACMIIAR |= ETH_MACMIIAR_MW | ETH_MACMIIAR_MB;	//initiate write operation


}

static inline uint16_t SMI_read(uint8_t reg_offset){
	uint16_t buffer;

	while(ETH->MACMIIAR & ETH_MACMIIAR_MB);				//wait for MDIO line to empty

	ETH->MACMIIAR |= reg_offset << 6;					//select desired register to write to

	ETH->MACMIIAR |= !ETH_MACMIIAR_MW | ETH_MACMIIAR_MB;	//initiate read operation

	while(ETH->MACMIIAR & ETH_MACMIIAR_MB);

	buffer = ETH->MACMIIDR;

	return buffer;
}

#endif /* ETHERNET_H_ */
