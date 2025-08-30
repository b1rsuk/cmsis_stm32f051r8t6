#include "stm32f051x8.h"

#define TIM6_T_CLOCK_ENABLE 1 << 4
#define TIM6_INTERRUPT_ENABLE 0b1
#define TIM6_PRESCALER 10000 - 1
#define TIM6_RELOAD 800 - 1
#define TIM6_COUNTER_ENABLE 0b1

#define GPIO_PORT_C_ENABLE 1 << 19
#define GPIO_PC_9_MODE_OUTPUT 0b01 << 18

#define GPIO_PC_9_ODR_STATUS 1 << 9


void timer_6_init(void);
void gpio_init(void);

int main(void)
{
	timer_6_init();
	gpio_init();

  while (1)
  {

	}
}

void TIM6_DAC_IRQHandler(void) {
	TIM6->SR = 0; // Clear update interrupt flag
	GPIOC->ODR ^= GPIO_PC_9_ODR_STATUS; // Toggle PC9 output state
}

// Timer 6 initialization (1 Hz update event)
void timer_6_init(void) {
	RCC->APB1ENR |= TIM6_T_CLOCK_ENABLE; // Enable clock for TIM6
	TIM6->DIER |= TIM6_INTERRUPT_ENABLE; // Enable update interrupt request from TIM6 
	
	TIM6->PSC = TIM6_PRESCALER; 
	TIM6->ARR = TIM6_RELOAD; // f_update = 8 MHz (HSI) / (10 000 * 800) = 1 Hz (timer update event)
	
	TIM6->CR1 |= TIM6_COUNTER_ENABLE; // Start TIM6 
	NVIC_EnableIRQ(TIM6_DAC_IRQn); // Enable TIM6 interrupt  
}	

void gpio_init(void) {
	RCC->AHBENR |= GPIO_PORT_C_ENABLE;
	
	GPIOC->MODER |= GPIO_PC_9_MODE_OUTPUT;
}	
