#include "SPI_drive.h"
#include "SysTick_time.h"

//==================== TRANSMIT / RECEIVE ====================//
void SPI_SendData(unsigned short spi,uint8_t *pTxBuffer,uint32_t len) 
{
	  uint32_t i;
	  if (spi == SPI_1) 
		{
		for(i=0;i<len;i++)
	  {
				 // 1. cho co TXE = 1
				 while( !(SPI1->SR & (1 << 1)) );
				 // 8 bit DFF
				 SPI1->DR = (uint8_t)(*pTxBuffer & 0xFF);
				 pTxBuffer++;  
				 while (SPI1->SR & (1 << 7)); // BSY = 1
		}
	  }else
		 {
		  for(i=0;i<len;i++)
		  {
				 // 1. cho co TXE = 1
				 while( !(SPI2->SR & (1 << 1)) );
				 // 8 bit DFF
			   SPI2->DR = (uint8_t)(*pTxBuffer & 0xFF);
				 pTxBuffer++;
				 while (SPI2->SR & (1 << 7)); // BSY = 1
			 }
	  }
}
void SPI_ReceiveData(unsigned short spi, uint8_t *pRxBuffer, uint32_t len) 
{
    SPI_TypeDef *SPIx = (spi == SPI_1) ? SPI1 : SPI2;

    while (len > 0)
    {
        while (!(SPIx->SR & (1 << 0))); // RXNE = 1

        if (SPIx->CR1 & (1 << 11)) // DFF = 1 (16-bit)
        {
            *((uint16_t*)pRxBuffer) = SPIx->DR;
            pRxBuffer = (uint8_t*)((uint16_t*)pRxBuffer + 1);
            len -= 2;
        }
        else // DFF = 0 (8-bit)
        {
            *pRxBuffer = SPIx->DR;
            pRxBuffer++;
            len--;
        }

        while (SPIx->SR & (1 << 7)); // Cho BSY = 0
    }
}
     
void SPI_Master_Init(unsigned short spi)
{
	if (spi == SPI_1) 
	{
		// 1. Bat clock cho SPI1, GPIOA
		RCC->APB2ENR |= (1 << 12); // SPI1EN
		RCC->APB2ENR |= (1 << 2);  // GPIOAEN
		
		// 2. Cau hinh chan SPI: PA3 (NSS), PA4 (NSS), PA5 (SCK), PA6 (MISO), PA7 (MOSI)
    
		// PA3 - NSS: output push-pull
    GPIOA->CRL &= ~(0xFu << (3 * 4));
    GPIOA->CRL |=  (0x3 << (3 * 4)); // MODE = 11, CNF = 00 (output push-pull)
	  
		// PA4 - NSS: output push-pull
    GPIOA->CRL &= ~(0xFu << (4 * 4));
    GPIOA->CRL |=  (0x3 << (4 * 4)); // MODE = 11, CNF = 00 (output push-pull)

    // PA5 - SCK: ouput alternate function push-pull
    GPIOA->CRL &= ~(0xFu << (5 * 4));
    GPIOA->CRL |=  (0xB << (5 * 4)); // MODE = 11, CNF = 10

    // PA6 - MISO: input floating
    GPIOA->CRL &= ~(0xFu << (6 * 4));
    GPIOA->CRL |=  (0x4 << (6 * 4)); // MODE = 00, CNF = 01

    // PA7 - MOSI: output alternate function push-pull
    GPIOA->CRL &= ~(0xFu << (7 * 4));
    GPIOA->CRL |=  (0xB << (7 * 4));
		
		// 3. Reset SPI1
    SPI1->CR1 = 0;
    SPI1->CR2 = 0;
		
		// 4. Cau hinh toc do Baud
		SPI1->CR1 |= (0x3 << 3);
		
	  // 5. Thiet lap canh lay mau CPOL, CPHA
		SPI1->CR1 &= ~(1 << 1);  // CPOL = 0
    SPI1->CR1 &= ~(1 << 0);  // CPHA = 0 
   	
		// 6. Thiet lap DFF
		SPI1->CR1 &= ~(1 << 11);  // DFF = 0, 8 bit
		
		// 7. Cau hinh LSBFIRST
    SPI1->CR1 &= ~(1 << 7); // MSB
		
		// 8. Cau hinh NSS sofware
		SPI1->CR1 |= (1 << 9); // SSM
    SPI1->CR1 |= (1 << 8); // SSI
		
		// 9. Cau hinh che do Master
    SPI1->CR1 |= (1 << 2); // MSTR = 1
		
		// 10. Cho phép ngat RXNE
    SPI1->CR2 |= (1 << 6);  // RXNEIE = 1

    // 11. Bat SPI2
    SPI1->CR1 |= (1 << 6);  // SPE = 1		
		
		// 12. Bat NVIC cho SPI2 ngat
    NVIC_EnableIRQ(SPI1_IRQn);
	} else
    {
    // 1. Bat clock cho SPI2 và GPIOB
    RCC->APB1ENR |= (1 << 14); // SPI2EN
    RCC->APB2ENR |= (1 << 3);  // GPIOBEN

    // 2. Cau hinh chan SPI2: PB12–PB15
    // PB12 - NSS: output push-pull
    GPIOB->CRH &= ~(0xF << (4 * 0));
    GPIOB->CRH |=  (0x3 << (4 * 0)); // MODE = 11, CNF = 00

    // PB13 - SCK: AF push-pull
    GPIOB->CRH &= ~(0xF << (4 * 1));
    GPIOB->CRH |=  (0xB << (4 * 1)); // MODE = 11, CNF = 10

    // PB14 - MISO: input floating
    GPIOB->CRH &= ~(0xF << (4 * 2));
    GPIOB->CRH |=  (0x4 << (4 * 2)); // MODE = 00, CNF = 01

    // PB15 - MOSI: AF push-pull
    GPIOB->CRH &= ~(0xF << (4 * 3));
    GPIOB->CRH |=  (0xB << (4 * 3)); // MODE = 11, CNF = 10

    // 3. Reset SPI2
    SPI2->CR1 = 0;
    SPI2->CR2 = 0;

    // 4. Cau hinh toc do BaudRate (fPCLK/16)
    SPI2->CR1 |= (0x3 << 3); // BR[2:0] = 011

    // 5. Thiet lap CPOL = 0, CPHA = 0
    SPI2->CR1 &= ~(1 << 1); // CPOL = 0
    SPI2->CR1 &= ~(1 << 0); // CPHA = 0

    // 6. Thiet lap DFF = 0 (8-bit)
    SPI2->CR1 &= ~(1 << 11);

    // 7. Thiet lap truyen MSB truoc
    SPI2->CR1 &= ~(1 << 7);

    // 8. Cau hinh NSS solfware
    SPI2->CR1 &= ~(1 << 9); // SSM = 0
    SPI2->CR2 |= (1 << 2);  // SSOE = 1

    // 9. Cau hinh che do Master
    SPI2->CR1 |= (1 << 2); // MSTR = 1

    // 10. Cho phep ngat RXNE
    SPI2->CR2 |= (1 << 6); // RXNEIE = 1

    // 11. Bat SPI2
    SPI2->CR1 |= (1 << 6); // SPE = 1

    // 12. Bat NVIC cho SPI2 ngat
    NVIC_EnableIRQ(SPI2_IRQn);
   }
}