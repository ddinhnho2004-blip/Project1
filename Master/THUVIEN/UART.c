#include "UART.h"
#include "GPIO.h"
#include "SysTick_time.h"

void UART_Init(unsigned short usart,unsigned long BR)//BR:baud rate
{
  //USART1:clock speed 72MHZ(PA9:TX,PA10:RX)
	//USART2:clock speed 36MHZ(PA2:TX,PA3:RX)
	//USART3:clock speed 36MHZ(PB10:TX,PB11:RX)
	
	unsigned long BRR_Cal;
	BRR_Cal=USART_BRR	(usart,BR);
	
	//Enable the Alternative Function for PINs
	RCC->APB2ENR |=(1<<0);//bit AFIOEN set 1
	
	if(usart==1)
	{

		//B1:Enable USART1
	RCC->APB2ENR |=(1<<14);//Cap clock cho USART1
	
	//B2:Enable the related Pins
	/*init_GP(PA,9,OUT50,O_AF_PP);//PA9:TX-->output
	init_GP(PA,10,IN,I_PP);//PA10:RX-->input
		*/
		
    // PA9, PA10  TX, RX 
   GPIOA->CRH &= ~((0xF << (1 * 4)) | (0xF << (2 * 4)));
   GPIOA->CRH |=  ((0xB << (1 * 4)) | (0x4 << (2 * 4)));  // PA9=0xB, PA10=0x4

	//B3:Setup the baud rate:9600 bíts/s
  USART1->BRR =BRR_Cal;//9600
	//B4:Define the word length
	USART1->CR1 &=~(1<<12);//bit M=0:
	//B5:Config the number of stop bíts
	USART1->CR2 &=~(1<<12);// 1 stop bit
	USART1->CR2 &=~(1<<13);
  //B5:enable USART
	USART1->CR1 |=(1<<13);//bit UE=1
	//B6:Enable UART transmit
	USART1->CR1 |=(1<<3);//bit TE=1
	//B7:Enable UART receive
	USART1->CR1 |=(1<<2);//bit RE=1
  
	}else if(usart==2)
  {
	
	//B1:Enable USART2
	RCC->APB1ENR |=(1<<17);//Cap clock cho USART2
	
	//B2:Enable the related Pins
	init_GP(PA,2,OUT50,O_AF_PP);//PA2:TX-->output
	init_GP(PA,3,IN,I_PP);//PA3:RX-->input
		
	//B3:Setup the baud rate:9600 bíts/s
  USART2->BRR =BRR_Cal;//9600
	//B4:Define the word length
	USART2->CR1 &=~(1<<12);//bit M=0:
	//B5:Config the number of stop bíts
	USART2->CR2 &=~(1<<12);// 1 stop bit
	USART2->CR2 &=~(1<<13);
  //B5:enable USART
	USART2->CR1 |=(1<<13);//bit UE=1
	//B6:Enable UART transmit
	USART2->CR1 |=(1<<3);//bit TE=1
	//B7:Enable UART receive
	USART2->CR1 |=(1<<2);//bit RE=1	

	}
}
unsigned long USART_BRR(unsigned short usart,unsigned long BR)
{
  unsigned long div = 36000000;//fclk
	unsigned long dec;
	unsigned long final;
	double frac = 36000000.00;//phan thap phan
	double frac2 = 1.00;
	
	if(usart == 1)
	{
	div = 72000000;
	frac = 72000000.00;
	}
	div = div / (BR*16);
	frac = 16*((frac / (BR*16))-div);
	dec = frac;
	frac2 = 100*(frac-dec);
	if(frac2>50)//lam tron phan nguyen(>0.5)
	{
		dec ++;
		if(dec == 16)
		{
			dec = 0;
			div ++;
		}
	}
	
	final = (div<<4);//do div phan nguyen la bat dau tu bit 4 
	final += dec;
	
	return final;
}


void UART_SendData(unsigned short usart,uint8_t *pTxBuffer,uint32_t len)//do ban chat la truyen tung byte 1 nen can vong lap for
{
   uint32_t i;
	if(usart==1)
	{
	for(i=0;i<len;i++)
	{
	  while((USART1->SR &(1<<7))==0){}//cho cho bit TXE=1
		USART1->DR = (uint8_t)(*pTxBuffer & 0xFF);
	  pTxBuffer++;//moi lan truyen 1 byte ki tu-->sau khi truyen dc 1 ki tu can tang con tro len 1
	}
	  while((USART1->SR &(1<<6))==0){}//sau khi truyen xong cho bit TC=1-->qua trinh truyen hoan thanh
	}else if(usart==2)
	{
		for(i=0;i<len;i++)
	{
	  while((USART2->SR &(1<<7))==0){}//cho cho bit TXE=1
		USART2->DR = (uint8_t)(*pTxBuffer & 0xFF);
	  pTxBuffer++;//moi lan truyen 1 byte ki tu-->sau khi truyen dc 1 ki tu can tang con tro len 1
	}
	  while((USART2->SR &(1<<6))==0){}//sau khi truyen xong cho bit TC=1-->qua trinh truyen hoan thanh
	}
}
void UART_ReceiveData(unsigned short usart,uint8_t *pRxBuffer,uint32_t len)//do ban chat la truyen tung byte 1 nen can vong lap for
{
	
   uint32_t i;
	if(usart==1)
	{
	 for(i=0;i<len;i++)
	  {
	    while((USART1->SR &(1<<5))==0){}//cho cho bit RNXE=1
			*pRxBuffer = (uint8_t)(USART1->DR & (uint8_t)0xFF);
	    pRxBuffer++;//moi lan truyen 1 byte ki tu-->sau khi truyen dc 1 ki tu can tang con tro len 1
	  }
	}else if(usart ==2)
	{
	  for(i=0;i<len;i++)
	  {
	    while((USART2->SR &(1<<5))==0){}//cho cho bit RNXE=1
			*pRxBuffer = (uint8_t)(USART2->DR & (uint8_t)0xFF);
	    pRxBuffer++;//moi lan truyen 1 byte ki tu-->sau khi truyen dc 1 ki tu can tang con tro len 1
	  }
   }
}	