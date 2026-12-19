#include "stdint.h"
#define GPIOE_BASE						0x40021000UL
#define RCC_BASE 							0x40023800UL

#define RCC_AHB1ENR_OFFSET		0x30UL

#define RCC_AHB1ENR						(*((volatile uint32_t*)(RCC_BASE + RCC_AHB1ENR_OFFSET)))

#define GPIO_MODER_OFFSET			0x00UL
#define GPIO_OTYPER_OFFSET  	0x04UL
#define GPIO_OSPEEDR_OFFSET 	0x08UL
#define GPIO_PUPDR_OFFSET			0x0CUL
#define GPIO_IDR_OFFSET				0x10UL
#define GPIO_ODR_OFFSET 			0x14UL
#define GPIO_LCKR_OFFSET			0x1CUL
#define GPIO_BSRR_OFFSET			0x18UL
#define GPIO_AFRL_OFFSET			0x20UL
#define GPIO_AFRH_OFFSET			0x24UL



#define GPIOE_MODER			(*((volatile uint32_t*)(GPIOE_BASE + GPIO_MODER_OFFSET)))
#define GPIOE_OTYPER		(*((volatile uint32_t*)(GPIOE_BASE + GPIO_OTYPER_OFFSET)))
#define GPIOE_OSPEEDR		(*((volatile uint32_t*)(GPIOE_BASE + GPIO_OSPEEDR_OFFSET)))
#define GPIOE_PUPDR			(*((volatile uint32_t*)(GPIOE_BASE + GPIO_PUPDR_OFFSET)))
#define GPIOE_IDR				(*((volatile uint32_t*)(GPIOE_BASE + GPIO_IDR_OFFSET)))
#define GPIOE_ODR				(*((volatile uint32_t*)(GPIOE_BASE + GPIO_ODR_OFFSET)))
#define GPIOE_BSRR			(*((volatile uint32_t*)(GPIOE_BASE + GPIO_BSRR_OFFSET)))

int main(){
	
	RCC_AHB1ENR |= (1UL << 4); // initialization of GPIOE port clock
	
	//led1 - PE13
	GPIOE_MODER &= ~(3 << (13 * 2)); // clear register
	GPIOE_MODER |= (1 << (13 * 2)); // 01 - output
	
	GPIOE_OTYPER &= ~(1 << 13); // 0 - push-pull
	
	GPIOE_OSPEEDR &= ~(3 << (13 * 2)); // clear register
	GPIOE_OSPEEDR |= (2 << (13 * 2)); // 10 - high speed
	
	GPIOE_PUPDR &= ~(3 << (13 * 2)); // clear and initial nopull
	
	//sw1 - PE10
	GPIOE_MODER &= ~(3 << (10 * 2)); // clear register and initial input mode
	GPIOE_PUPDR &= ~(3 << (10 * 2)); // clear register and initial nopull
	
	while(1){
		if(GPIOE_IDR &= (1 << 10))
			GPIOE_ODR |= (1 << 13);
		else
			GPIOE_ODR &= ~(1 << 13);
	}
	


}