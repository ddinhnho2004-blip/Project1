#include "stm32f10x.h"

//==================== ENUMS ====================//
typedef enum {
    SPI_1 = 1,
    SPI_2 = 2,
    SPI_3 = 3
} SPI_ID_t;

void SPI_SendData(unsigned short spi,uint8_t *pTxBuffer,uint32_t len);
void SPI_ReceiveData(unsigned short spi, uint8_t *pRxBuffer, uint32_t len);
void SPI_Master_Init(unsigned short spi);