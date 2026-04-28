#include "stm32f10x.h"
#include "GPIO.h"
#include "SPI_drive.h"
#include "SysTick_time.h"
#include "LCD.h"
#include "TIMER.h"
#include "UART.h"

#define ID_SLAVE1      0x01
#define ID_SLAVE2      0x02
#define CMD_READ_ADC0  0xA3
#define CMD_READ_ADC1  0xA4
#define ON             0xA1

void TIM1_UP_IRQHandler(void);
void ADC_Data_Receiver(void);
void SPI1_IRQHandler(void);
void USART1_IRQHandler(void);

uint16_t adc_result = 0;	
uint8_t pTxBuffer1[5];
uint8_t pTxBuffer2[5];
uint8_t pRxBuffer_SPI[5];
uint8_t pRxBuffer_UART[7];
uint8_t signal_spi=0,signal_uart=0;
uint8_t slave1=0,slave2=0;

int main(void)
{
	 systick_init();
		
	 SPI_Master_Init(SPI_1);   // Ham cau hinh SPI cho master
   TIM1_Init();
	 GPIOA->ODR |= (1 << 3);   // NSS keo len muc cao
	 GPIOA->ODR |= (1 << 4);   // NSS keo len muc cao
	 
	 UART_Init(1,9600);        // Ham cau hinh UART
	 // Cho phep ngat UART
	 USART1->CR1 |=(1<<5);     // Bit RXNEIE=1:RXNE interrupt enable
	 __disable_irq();
	 NVIC_EnableIRQ(USART1_IRQn);
	 __enable_irq();
	
	 lcd_init();
while (1) {
	
	 if(signal_uart==1)
 	 {  
      if (pRxBuffer_UART[0] == ON)                      // Kiem tra lenh nhap tu may tinh 
      {	
      lcd_set_cursor(0,0);
			lcd_send("SYSTEMS: ON");				
		  TIM1->CR1 |= (1 << 0);                            // Neu dung tao trigger gui lenh luan phien cho slave1, slave2			
			lcd_clear();
			}
      else                                               
			{
			lcd_clear();
			TIM1->CR1 &= ~(1 << 0);                           // Neu sai tat timer, ko gui lenh nua
			lcd_set_cursor(1,0);
			lcd_send("SYSTEMS: OFF"); 
			}
			signal_uart=0;
	 }
			   if(slave1==1)
         { 
					 GPIOA->ODR &= ~(1 << 3);                       // NSS idle LOW
           pTxBuffer1[0] = pRxBuffer_UART[1];             // gui lenh de doc ADC0 hoac ADC1
					 pTxBuffer1[1] = pRxBuffer_UART[2];             // gui gia tri nguong canh bao (4bit cao)
					 pTxBuffer1[2] = pRxBuffer_UART[3];             // gui gia tri nguong canh bao (8bit thap)
					 pTxBuffer1[3] = 0xFF;                          // gui dummy de nhan lai so lan lay mau
					 pTxBuffer1[4] = 0xFF;                          // gui dummy de nhan lai dia chi slave1
           SPI_SendData(SPI_1,pTxBuffer1,sizeof(pTxBuffer1));
					 GPIOA->ODR |= (1 << 3);                        // NSS idle HIGH
					 slave1=0;
         }

			   if(slave2==1)
			     {
				   GPIOA->ODR &= ~(1 << 4);                       // NSS idle LOW
           pTxBuffer2[0] = pRxBuffer_UART[4];             // gui lenh de doc ADC0 hoac ADC1
					 pTxBuffer2[1] = pRxBuffer_UART[5];             // gui gia tri nguong canh bao (4bit cao)
					 pTxBuffer2[2] = pRxBuffer_UART[6];             // gui gia tri nguong canh bao (8bit thap)
				   pTxBuffer2[3] = 0xFF;                          // gui dummy de nhan lai so lan lay mau
					 pTxBuffer2[4] = 0xFF;                          // gui dummy de nhan lai dia chi slave2
           SPI_SendData(SPI_1,pTxBuffer2,sizeof(pTxBuffer2));
				   GPIOA->ODR |= (1 << 4);                        // NSS idle HIGH
				   slave2=0;
           }
					 
				if(signal_spi == 1) {
		
					 if (pRxBuffer_SPI[4] == ID_SLAVE1)             // kiem tra dia chi nhan de hien thi len lcd
					 { 
					 lcd_set_cursor(0,0);                           // neu la dung dia chi slave 1
		       lcd_send("SL1:");                              // hien thi cac du lieu cua slave phan hoi ve
					 ADC_Data_Receiver();                           // goi ham de dua 4bit cao, 8bit thap ve adc 12bit
   			   lcd_set_cursor(0,4);
		       lcd_print_int(adc_result);                     // in gia tri adc nhan duoc
           lcd_set_cursor(0,9);
					 lcd_send("SP:");
					 lcd_set_cursor(0,13);
		       lcd_print_int(pRxBuffer_SPI[3]);               // in so lan lay mau cua adc                
					 }
					 if (pRxBuffer_SPI[4] == ID_SLAVE2)             // kiem tra dia chi nhan de hien thi len lcd        
					 {
					 lcd_set_cursor(1,0);                           // neu la dung dia chi slave 1
		       lcd_send("SL2:");                              // hien thi cac du lieu cua slave phan hoi ve
					 ADC_Data_Receiver();                           // goi ham de dua 4bit cao, 8bit thap ve adc 12bit
   			   lcd_set_cursor(1,4);
		       lcd_print_int(adc_result);                     // in gia tri adc nhan duoc
					 lcd_set_cursor(1,9);
					 lcd_send("SP:");
					 lcd_set_cursor(1,13);
		       lcd_print_int(pRxBuffer_SPI[3]);               // in so lan lay mau cua adc 
					 }
					 signal_spi=0;
				}  
		}
}
void SPI1_IRQHandler(void) {                     // Ham ngat SPI
    static uint8_t count = 0;
    if (SPI1->SR & (1 << 0)) {                   // Bit RXNE =1: DU LIEU SAN SANG DE DOC
        pRxBuffer_SPI[count] = SPI1->DR;         // Ghi gia tri phan hoi vao mang
        count++;
        if (count >= sizeof(pRxBuffer_SPI)) {
            count = 0;
            signal_spi = 1;                      // Set co thuc hien lenh trong main
        }
    }
}

void USART1_IRQHandler(void) {                   // Ham ngat USART
    static uint8_t count = 0;
    if (USART1->SR & (1<<5)) {                   // Bit RXNE =1: DU LIEU SAN SANG DE DOC
        pRxBuffer_UART[count] = USART1->DR;      // Ghi gia tri phan hoi vao mang
        count++;
        if (count >= sizeof(pRxBuffer_UART)) {
            count = 0;
            signal_uart = 1;                     // Set co thuc hien lenh trong main
        }
    }
}
 
void TIM1_UP_IRQHandler(void) {                  // Dung timer trigger luon phien slave 1 va slave 2
    if (TIM1->SR & (1 << 0)) {
        TIM1->SR &= ~(1 << 0);
        static uint8_t index = 0;
        if (index == 0) slave1 = 1;    
        else slave2 = 1;
        index ^= 1;                             
    }
}

void ADC_Data_Receiver(void) {                    // Ham gop du lieu 4 bit cao va 8 bit thap thanh adc 12 bit 
adc_result = ((pRxBuffer_SPI[1] & 0x0F) << 8) | pRxBuffer_SPI[2];
}