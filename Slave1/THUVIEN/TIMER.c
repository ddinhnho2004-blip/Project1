#include "TIMER.h"

void TIM3_PWM_Init(void) {
	  RCC->APB2ENR |= (1 << 3);           // Bat clock cho PortB
    RCC->APB1ENR |= (1 << 1);           // Bat clock cho TIM3
    
	  // Cau hinh PB0 AFIO Push-Pull (Channel 3 cua TIM3)
    GPIOB->CRL &= ~(0xF << 0);
    GPIOB->CRL |=  (0xB << 0);

  	TIM3->PSC = 3599;                   
    TIM3->ARR = 499;                  
	  TIM3->CCR3 = 0;
    TIM3->CNT = 0;
    TIM3->CCMR2 = (6 << 4) | (1 << 3);  // PWM1, preload
    TIM3->CCER |= (1 << 8);             // Enable CH3
    TIM3->CCER &= ~(1 << 9);
	  TIM3->EGR = (1 << 0);             // UG
	  TIM3->CR1 |= (1 << 0);  // Enable counter
}

void PWM_SetDuty(uint8_t duty) {
	   if(duty > 100) duty=100;
	   TIM3->CCR3 = duty*(TIM3->ARR + 1)/100;
}