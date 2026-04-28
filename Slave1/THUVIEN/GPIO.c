#include "GPIO.h"

void init_GP(unsigned short port,unsigned short pin,unsigned short dir,unsigned short opt)
{
 volatile unsigned long * CR;
 unsigned short tPIN = pin;
 unsigned short offset = 0x00;
	if(pin>7)
	{
	  tPIN -=8;
		offset = 0x01;
	}
//xac dinh CRH hay CRL
	if(port == 1)
		{
			RCC_APB2ENR |= 4; //// Enabling PORT A
			CR = (volatile unsigned long *) (&GPIO_A + offset);//dia chi cua thanh ghi CR
		}
		
	else if(port == 2)
		{
			RCC_APB2ENR |= 8; //// Enabling PORT B
			CR = (volatile unsigned long *) (&GPIO_B + offset);
		}
	else if(port == 3)
		{
			RCC_APB2ENR |= 16; //// Enabling PORT C
			CR = (volatile unsigned long *) (&GPIO_C + offset);
		}
	else if(port == 4)
		{
			RCC_APB2ENR |= 32; //// Enabling PORT D
			CR = (volatile unsigned long *) (&GPIO_D + offset);
		}
	 *CR &=~(0xF<<(tPIN)*4);//Reset the pin
	 *CR |=((dir<<(tPIN*4))| (opt <<(tPIN*4+2)));//Set up direction and option of pin
}
int read_GP(unsigned short port,unsigned short pin)
{
  volatile unsigned long * IDR;
  unsigned short offset = 0x02;//do IDR register co dia chi 0x40010802
	int state;//bien luu tru trang thai input
	if(port ==1)
	{
	  IDR=(volatile unsigned long *) (&GPIO_A + offset);//doc gia tri tai thanh ghi PORTA_IDR
	}
	else if(port == 2)
	{
	  IDR=(volatile unsigned long *) (&GPIO_B+ offset);//doc gia tri tai thanh ghi PORTB_IDR
	}
	else if(port == 3)
	{
	  IDR=(volatile unsigned long *) (&GPIO_C + offset);//doc gia tri tai thanh ghi PORTC_IDR
	}
	else if(port == 4)
	{
	  IDR=(volatile unsigned long *) (&GPIO_D + offset);//doc gia tri tai thanh ghi PORTD_IDR
	}
	state=((*IDR &(1<<pin))>>pin);//kiem tra gia tri tai bit trong thanh ghi IDR co bang 1 hay khong
	return state;
}
void write_GP(unsigned short port,unsigned short pin,unsigned state)
{
  volatile unsigned long * ODR;
  unsigned short offset = 0x03;//do ODR register co dia chi 0x40010803
	if(port ==1)
	{
	  ODR=(volatile unsigned long *) (&GPIO_A + offset);//doc gia tri tai thanh ghi PORTA_IDR
	}
	else if(port == 2)
	{
	  ODR=(volatile unsigned long *) (&GPIO_B+ offset);//doc gia tri tai thanh ghi PORTB_IDR
	}
	else if(port == 3)
	{
	  ODR=(volatile unsigned long *) (&GPIO_C + offset);//doc gia tri tai thanh ghi PORTC_IDR
	}
	else if(port == 4)
	{
	  ODR=(volatile unsigned long *) (&GPIO_D + offset);//doc gia tri tai thanh ghi PORTD_IDR
	}
	
 state ? (*ODR |= (state<<pin)) : (*ODR &= ~(1<<pin));//toan tu dieu kien
}
void toggle_GP(unsigned short port,unsigned short pin)
{
  if(read_GP(port,pin))//khi chua nhan nut
	{
	   write_GP(port,pin,0);
	}else
	{
	  write_GP(port,pin,1);
	}
}
void Digital_Input(unsigned short port,unsigned short pin)
{
	init_GP(port, pin,IN,I_PP);
}

void Digital_Output(unsigned short port,unsigned short pin)
{
	init_GP(port, pin,OUT50,O_GP_PP);
}

void Analog_Input(unsigned short port,unsigned short pin)
{
	init_GP(port, pin, IN, I_AN);
}