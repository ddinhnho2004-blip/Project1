#include "stm32f10x.h"
#include "GPIO.h"
#include "SPI_drive.h"
#include "SysTick_time.h"
#include "LCD.h"
#include "ADC.h"
#include "TIMER.h"

#define ID_SLAVE1 0x01
#define ID_SLAVE2 0x02
#define CMD_READ_ADC0 0xA3
#define CMD_READ_ADC1 0xA4

void SPI1_IRQHandler(void);
void DMA1_Channel1_Init(void);

volatile uint16_t adc_value[2];
volatile uint16_t adc = 0;
volatile uint8_t pTxBuffer[2];
uint8_t pRxBuffer[4];
uint8_t signal_spi=0;
uint16_t set_adc_alarm=0;

int main(void)
{    
	  systick_init();
    SPI_Slave_Init(SPI_1);   // Ham cau hinh SPI cho Slave
	  ADC_Init();              // Cau hinh ADC
	  DMA1_Channel1_Init();    // DMA cho ADC
	  TIM3_PWM_Init();         // PWM nhay led
	  lcd_init();              
    while (1) {
		  if (signal_spi == 1)
				{
				// Gia tri nguong canh bao adc 
				set_adc_alarm = ( ((pRxBuffer[1] & 0x0F) << 8) | pRxBuffer[2] ) ;
				
			  if (adc >= set_adc_alarm)           // Neu vuot qua nguong
        { 
					PWM_SetDuty(50);                  // Bat den nhay canh bao
				}
				else                                // Ko vuot nguong
  			{
					PWM_SetDuty(0);                   // Tat den canh bao       
				}
				
				if (pRxBuffer[0] == CMD_READ_ADC0)  // Kiem tra lenh can hien thi LCD
				{
          lcd_set_cursor(0,0);
    		  lcd_send("ADC0: ");
					lcd_set_cursor(0,6);
    		  lcd_print_int(adc_value[0]);      // In gia tri adc0 len lcd
					lcd_set_cursor(1,0);
    		  lcd_send("ADC_ALARM: ");          
					lcd_set_cursor(1,10);
    		  lcd_print_int(set_adc_alarm);     // In gia tri nguong canh bao len lcd
				}
				else if(pRxBuffer[0] == CMD_READ_ADC1)
				{
					lcd_set_cursor(0,0);
    		  lcd_send("ADC1: ");
					lcd_set_cursor(0,6);
    		  lcd_print_int(adc_value[1]);      // In gia tri adc1 len lcd
					lcd_set_cursor(1,0);
    		  lcd_send("ADC_ALARM: ");
					lcd_set_cursor(1,10);
    		  lcd_print_int(set_adc_alarm);     // In gia tri nguong canh bao len lcd
				}
		  }	
	 }	
}

void SPI1_IRQHandler(void) {
    static uint8_t count = 0; 
	  static uint8_t sample_adc_0 = 0;
	  static uint8_t sample_adc_1 = 0;
	  uint8_t receivedata;
    if (SPI1->SR & (1 << 0)) {  // RXNE flag
        receivedata = SPI1->DR; // Doc de xoa co RXNE

        switch (count) 
				{
				case 0:
              if (receivedata == CMD_READ_ADC0) {      // kiem tra master gui lenh doc adc0
								  adc = adc_value[0] & 0x0FFF;
						  }
							else if (receivedata == CMD_READ_ADC1) { // kiem tra master gui lenh doc adc1
                  adc = adc_value[1] & 0x0FFF;
							}
							else{
                  // CMD khong hop le tra ve 0x00
                  SPI1->DR = 0x00;           
                  count = 0;
                  return;
					        }
              SPI1->DR = (adc >> 8) & 0x0F;            // chuan bi byte adc_high
              pRxBuffer[count] = receivedata;          // ghi gia tri nhan duoc vao mang
              count++;									
							break;
				case 1:
					    SPI1->DR = adc & 0xFF;                   // chuan bi byte adc_low
              pRxBuffer[count] = receivedata;          // ghi gia tri nhan duoc vao mang
				      count++;
				      break;
				case 2:
				     if(pRxBuffer[0] == CMD_READ_ADC0)  
						 SPI1->DR = sample_adc_0++;                // chuan bi gia tri lay mau adc0
						 else if (pRxBuffer[0] == CMD_READ_ADC1)
						 SPI1->DR = sample_adc_1++;                // chuan bi gia tri lay mau adc1
             pRxBuffer[count] = receivedata;	         // ghi gia tri nhan duoc vao mang		  
             count++;
				     break;
				case 3:
				     SPI1->DR = ID_SLAVE1;	                   // gui dia chi slave o dummy byte cuoi 
             pRxBuffer[count] = receivedata;	         // ghi gia tri nhan duoc vao mang		  
             count++;
				     break;
				case 4:
				     SPI1->DR = 0x00;                          // ghi lai byte rac
				     pRxBuffer[count] = receivedata;	         // ghi gia tri nhan duoc vao mang
				     signal_spi = 1;  
             count=0;
				     break;
        }        
    }
}