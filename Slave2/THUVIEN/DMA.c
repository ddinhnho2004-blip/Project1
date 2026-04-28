#include "DMA.h"

void DMA1_Channel1_Init(void) { // Cau hinh DMA doc ADC

     // 0. Enable DMA1 clock
    RCC->AHBENR |= (1 << 0); 

    // 1. Thiet lap dia chi thanh ghi ngoai vi
    DMA1_Channel1->CPAR  = (uint32_t)&ADC1->DR;
   
     // 2. Thiet lap dia chi bo nho
    DMA1_Channel1->CMAR  = (uint32_t)adc_value;  
    
     // 3. Cau hinh so luong du lieu can truyen
    DMA1_Channel1->CNDTR = 2;    // 2 samples (PA0, PA1)

    // 4. Reset thanh ghi CCR 
    DMA1_Channel1->CCR = 0;

    // 5. Cau hinh muc uu tien cua kenh
     DMA1_Channel1->CCR |= (0x1 << 12); // PL = 01 Medium 
   
    // 6. Cau hinh cac che do hoat dong
    DMA1_Channel1->CCR |= (1 << 5);   // CIRC=1
   
    DMA1_Channel1->CCR |= (1 << 7);   // MINC=1
      
    DMA1_Channel1->CCR |= (1 << 8);   // PSIZE=16-bit
      
    DMA1_Channel1->CCR |= (1 << 10);  // MSIZE=16-bit

    // 7. Kich hoat DMA 
    DMA1_Channel1->CCR |= (1 << 0);
}
