#include "stm32f10x.h"
#include "GPIO.h"
#include "SysTick_time.h"


void pin_output(unsigned char start, unsigned char end);
void lcd_rs(unsigned char LOW_HIGH);
void lcd_e(unsigned char LOW_HIGH);
void lcd_data(unsigned char data);
void lcd_cmd(unsigned char data);
void lcd_init(void);
void lcd_send( char str[]);
void lcd_msg(unsigned char line_1_2, unsigned char pos_0_16, char msg[]);
void lcd_clear(void);
void lcd_set_cursor(uint8_t row, uint8_t col);
void lcd_clear_pos(uint8_t line, uint8_t pos, uint8_t length);
void lcd_print_int(int num);