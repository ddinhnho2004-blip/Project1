#include "SPI_drive.h"

//==================== TRANSMIT / RECEIVE ====================//
void SPI_SendData(unsigned short spi,uint8_t *pTxBuffer,uint32_t len) 
{
	  if (spi == SPI_1) 
		{
		  while(len > 0)
		  {
				 // 1. cho co TXE = 1
				 while( !(SPI1->SR & (1 << 1)) );
				 
				 // 2. Check the DFF bit in CR1
				 if (SPI1->CR1 & (1 << 11)) 
				 {
					 // DFF = 1 16-bit
					 // 1. load the data in to the DR
					 if (SPI1->CR1 & (1 << 11)) // DFF = 1 (16-bit)
           {
           SPI1->DR = *((uint16_t*)pTxBuffer); // Ep kieu con tro
           pTxBuffer += 2;
           len--;
					 len--;
           }
				 }else
				 {
					  // 8 bit DFF
					 SPI1->DR = (uint8_t)(*pTxBuffer & 0xFF);
					 len--;
					 pTxBuffer++; 
				 }
				 while (SPI1->SR & (1 << 7)); // BSY = 1
			 }
	  }else
		 {
		  while(len > 0)
		  {
				 // 1. cho co TXE = 1
				 while( !(SPI2->SR & (1 << 1)) );
				 
				 // 2. Check the DFF bit in CR1
				 if (SPI2->CR1 & (1 << 11)) 
				 {
					 // DFF = 1 16-bit
					 // 1. load the data in to the DR
					 if (SPI2->CR1 & (1 << 11)) // DFF = 1 (16-bit)
           {
           SPI2->DR = *((uint16_t*)pTxBuffer); // Ep kieu con tro
           pTxBuffer += 2;
           len--;
					 len--;
           }
				 }else
				 {
					  // 8 bit DFF
					 SPI2->DR = (uint8_t)(*pTxBuffer & 0xFF);
					 len--;
					 pTxBuffer++;
				 }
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

void SPI_Slave_Init(unsigned short spi)
{
	if (spi == SPI_1) 
	{
		// 1. Bat clock cho SPI1, GPIOA
		RCC->APB2ENR |= (1 << 12); // SPI1EN
		RCC->APB2ENR |= (1 << 2);  // GPIOAEN
		
		// 2. Cau hinh chan SPI: PA4 (NSS), PA5 (SCK), PA6 (MISO), PA7 (MOSI)
		
    // PA4 - NSS: input floating
    GPIOA->CRL &= ~(0xFu << (4 * 4));
    GPIOA->CRL |=  (0x4 << (4 * 4)); // MODE = 00, CNF = 01 (input floating)
		

    // PA5 - SCK: input floating
    GPIOA->CRL &= ~(0xFu << (5 * 4));
    GPIOA->CRL |=  (0x4 << (5 * 4));

    // PA6 - MISO: alternate function push-pull
    GPIOA->CRL &= ~(0xFu << (6 * 4));
    GPIOA->CRL |=  (0xB << (6 * 4)); // MODE = 11, CNF = 10

    // PA7 - MOSI: input floating
    GPIOA->CRL &= ~(0xFu << (7 * 4));
    GPIOA->CRL |=  (0x4 << (7 * 4));
		
    // 3. Reset SPI1
    SPI1->CR1 = 0;
    SPI1->CR2 = 0;
		
		// 4. Thiet lap DFF
		SPI1->CR1 &= ~(1 << 11);  // DFF = 0, 8 bit
		
		// 5. Thiet lap canh lay mau CPOL, CPHA
		SPI1->CR1 &= ~(1 << 1);  // CPOL = 0
    SPI1->CR1 &= ~(1 << 0);  // CPHA = 0
		
		// 6. Cau hinh LSBFIRST
		SPI1->CR1 &= ~(1 << 7);  // MSB
		
		// 7. Cau hinh NSS hardware
		SPI1->CR1 &= ~(1 << 9); // SSM = 0
		SPI1->CR2 &= ~(1 << 2); // SSOE = 0
		
		// 8. Cau hinh SPI o che do slave
		SPI1->CR1 &= ~(1 << 2); // MSTR = 0 (Slave)
		
		// 9. Cho phep ngat RXNE
    SPI1->CR2 |= (1 << 6); // RXNEIE = 1

    // 10. Bat SPI1
    SPI1->CR1 |= (1 << 6); // SPE = 1
		
		// 11. Bat NVIC cho SPI1 ngat
    NVIC_EnableIRQ(SPI1_IRQn);
	} else
	{
    // 1. Bat clock cho SPI2 và GPIOB
    RCC->APB1ENR |= (1 << 14); // SPI2EN (nam tren APB1)
    RCC->APB2ENR |= (1 << 3);  // GPIOBEN (nam tren APB2)

    // 2. Cau hinh chan SPI2:
    // PB12 = NSS, PB13 = SCK, PB14 = MISO, PB15 = MOSI

    // PB12 (NSS) - input floating
    GPIOB->CRH &= ~(0xFu << ((12 - 8) * 4));
    GPIOB->CRH |=  (0x4u << ((12 - 8) * 4));  // MODE=00, CNF=01

    // PB13 (SCK) - input floating
    GPIOB->CRH &= ~(0xFu << ((13 - 8) * 4));
    GPIOB->CRH |=  (0x4u << ((13 - 8) * 4));  // MODE=00, CNF=01

    // PB14 (MISO) - alternate function push-pull
    GPIOB->CRH &= ~(0xFu << ((14 - 8) * 4));
    GPIOB->CRH |=  (0xBu << ((14 - 8) * 4));  // MODE=11, CNF=10

    // PB15 (MOSI) - input floating
    GPIOB->CRH &= ~(0xFu << ((15 - 8) * 4));
    GPIOB->CRH |=  (0x4u << ((15 - 8) * 4));  // MODE=00, CNF=01

    // 3. Reset SPI2
    SPI2->CR1 = 0;
    SPI2->CR2 = 0;

    // 4. Thiet lap DFF = 8-bit
    SPI2->CR1 &= ~(1 << 11);

    // 5. Thiet lap CPOL, CPHA (theo master)
    SPI2->CR1 &= ~(1 << 1); // CPOL = 0
    SPI2->CR1 &= ~(1 << 0); // CPHA = 0

    // 6. Cau hinh LSBFIRST
    SPI2->CR1 &= ~(1 << 7); // MSB

    // 7. Cau hinh NSS phan cung
    SPI2->CR1 &= ~(1 << 9); // SSM = 0
    SPI2->CR2 &= ~(1 << 2); // SSOE = 0

    // 8. Cau hinh che do Slave
    SPI2->CR1 &= ~(1 << 2); // MSTR = 0

    // 9. Cho phép ngat RXNE
    SPI2->CR2 |= (1 << 6);  // RXNEIE = 1

    // 10. Bat SPI2
    SPI2->CR1 |= (1 << 6);  // SPE = 1

    // 11. Bat NVIC cho SPI2 ngat
    NVIC_EnableIRQ(SPI2_IRQn);
   }
}
				
		
			
	