#include "stm32f10x.h"
#include "GPIO.h"
void UART_Init(unsigned short usart,unsigned long BR);//BR:baud rate
unsigned long USART_BRR(unsigned short usart,unsigned long BR);
void USART_Init(unsigned short usart,unsigned long BR);
char UART_RX(unsigned short uart);
void UART_TX(unsigned short uart,char c);

void UART_SEND(unsigned long uart,char str[]);
void UART_ISR(unsigned short uart,unsigned short bridge, unsigned short * signal, unsigned short * counter, char str[]);

void str_empty(char str[]);//neu string rong;
void UART_String(unsigned short uart,char *string);
void UART_SendData(unsigned short usart,uint8_t *pTxBuffer,uint32_t len);
void UART_ReceiveData(unsigned short usart,uint8_t *pRxBuffer,uint32_t len);

