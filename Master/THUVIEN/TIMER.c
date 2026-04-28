#include "stm32f10x.h"
#include "TIMER.h"

void TIM1_Init(void) {           // TIM1 dinh thoi 1s
   RCC->APB2ENR |= (1 << 11); 
   TIM1->PSC = 7299;              // Ttick = 0,1ms
   TIM1->ARR = 99;              // Tdelay = 1s   
   TIM1->CNT = 0;
   TIM1->EGR |= (1 << 0);         // UG = 1 tao su kien update
   TIM1->DIER |= (1 << 0);        // Cho phep ngat UIE = 1
   NVIC->ISER[0] |= ( 1 << 25);   // TI1 global interrupt
}

void TIM2_Init(void) {           // TIM2 dinh thoi 1s
   RCC->APB1ENR |= (1 << 0); 
   TIM2->PSC = 7199;              // Ttick = 0,1ms
   TIM2->ARR = 999;              // Tdelay = 1s   
   TIM2->CNT = 0;
   TIM2->EGR |= (1 << 0);         // UG = 1 tao su kien update
   TIM2->DIER |= (1 << 0);        // Cho phep ngat UIE = 1
   NVIC->ISER[0] |= ( 1 << 28);   // TIM2 global interrupt
}

void TIM3_Init(void) {           // TIM3 dinh thoi 1s
   RCC->APB1ENR |= (1 << 1); 
   TIM3->PSC = 7199;              // Ttick = 0,1ms
   TIM3->ARR = 9999;               // Tdelay = 1s   
   TIM3->CNT = 0;
   TIM3->EGR |= (1 << 0);         // UG = 1 tao su kien update
   TIM3->DIER |= (1 << 0);        // Cho phep ngat UIE = 1
   NVIC->ISER[0] |= ( 1 << 29);   // TIM3 global interrupt
}