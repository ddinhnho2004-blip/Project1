#include "ADC.h"
#include "GPIO.h"

void pin_analog(unsigned char start, unsigned char end)
{
    char i;
    for (i = start; i <= end; i++)  // sua lai <= de bao gom chan cuoi
    {
       Analog_Input(PA, i);
    }
}

void ADC_Init(void) {
	  pin_analog(0,1);
    RCC->APB2ENR |= (1 << 9);   // Enable ADC1 clock

    // ADC clock = PCLK2 / 6 = 12MHz
    RCC->CFGR &= ~(3u << 14);
    RCC->CFGR |=  (2 << 14);

    // STEP 1: Bat ADC lan 1 (wake-up)
    ADC1->CR2 |= (1 << 0);
    DelayMs(10);

    // STEP 2: Hieu chuan 
    ADC1->CR2 |= (1 << 3);           // RSTCAL
    while (ADC1->CR2 & (1 << 3));
    ADC1->CR2 |= (1 << 2);           // CAL
    while (ADC1->CR2 & (1 << 2));

    // STEP 3: Cau hinh ADC 
    ADC1->CR1 |= (1 << 8);           // SCAN mode
    ADC1->CR2 |= (1 << 1);           // CONT mode
    ADC1->CR2 |= (1 << 8);           // DMA enable

    // Sample time = 55.5 cycles for CH0, CH1
    ADC1->SMPR2 &= ~((7u << 0) | (7u << 3));
    ADC1->SMPR2 |=  (6 << 0) | (6 << 3);

    // Sequence: 2 kênh CH0, CH1
    ADC1->SQR1 &= ~(0xFu << 20);
    ADC1->SQR1 |=  (1 << 20);
    ADC1->SQR3  =  (0) | (1 << 5);
		
    // STEP 4: Bat ADC lai sau cau hinh 
    ADC1->CR2 |= (1 << 0);

    // STEP 5: Start conversion 
    ADC1->CR2 |= (1 << 22);  // SWSTART
}


