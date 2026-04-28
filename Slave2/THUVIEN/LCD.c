#include "LCD.h"

// ======== Cau hinh cac chan tu PB6 den PB15 la output ========
void pin_output(unsigned char start, unsigned char end)
{
    char i;
    for (i = start; i <= end; i++)  // sua lai <= de bao gom chan cuoi
    {
        Digital_Output(PB, i);
    }
}

// ======== Dieu khien chan RS ========
void lcd_rs(unsigned char LOW_HIGH)
{
    write_GP(PB, 6, LOW_HIGH);  // PB6 -> RS
}

// ======== Dieu khien chan EN ========
void lcd_e(unsigned char LOW_HIGH)
{
    write_GP(PB, 7, LOW_HIGH);  // PB7 -> EN
}

// ======== Gui 1 byte du lieu len LCD ========
void lcd_data(unsigned char data)
{
    // Cau hinh cac chan can thiet
    pin_output(6, 15);

    lcd_rs(HIGH);   // Che do gui du lieu
    DelayUs(10);
    lcd_e(HIGH);
    DelayUs(5);

    // Xoa cac bit PB8..PB15 truoc khi ghi
    GPIOB->ODR &= 0x00FF;

    // Dich 8 bit du lieu len PB8..PB15
    GPIOB->ODR |= (data << 8);

    DelayUs(10);
    lcd_e(LOW);
}

// ======== Gui lenh dieu khien LCD ========
void lcd_cmd(unsigned char data)
{
    pin_output(6, 15);

    lcd_rs(LOW);   // Che do gui lenh
    DelayUs(10);
    lcd_e(HIGH);
    DelayUs(5);

    GPIOB->ODR &= 0x00FF;
    GPIOB->ODR |= (data << 8);

    DelayUs(10);
    lcd_e(LOW);
}

// ======== Dat con tro hien thi tai vi tri (dong, cot) ========
void lcd_set_cursor(uint8_t row, uint8_t col)
{
    uint8_t addr = (row == 0) ? (0x80 + col) : (0xC0 + col);
    lcd_cmd(addr);
}

// ======== Khoi tao LCD o che do 8-bit ========
void lcd_init(void)
{
    pin_output(6, 15);
    DelayMs(20);

    lcd_cmd(0x38); // 8-bit mode, 2 lines, font 5x8 (nen dung 0x38 thay 0x3C)
    DelayMs(5);

    lcd_cmd(0x0C); // Display ON, Cursor OFF
    DelayMs(5);

    lcd_cmd(0x01); // Xoa man hinh
    DelayMs(5);

    lcd_cmd(0x02); // Dua con tro ve vi tri dau
    DelayMs(5);
}

// ======== Gui chuoi ky tu len LCD ========
void lcd_send(char* str)
{
    while (*str)
        lcd_data(*str++);
}

// ======== Xoa toan bo man hinh ========
void lcd_clear(void)
{
    lcd_cmd(0x01);
    DelayMs(2);
}

// ======== Xoa mot doan ky tu tai vi tri chi dinh ========
void lcd_clear_pos(uint8_t line, uint8_t pos, uint8_t length)
{
    uint8_t i;
    uint8_t address = 0;

    // Tinh dia chi DDRAM
    if (line == 1)
        address = 0x00 + pos; // Dong 1
    else if (line == 2)
        address = 0x40 + pos; // Dong 2
    else
        return;

    lcd_cmd(0x80 | address);
    DelayUs(50);

    for (i = 0; i < length; i++)
    {
        lcd_data(' ');
        DelayUs(50);
    }

    lcd_cmd(0x80 | address);
}

// ====== HAM IN SO NGUYEN ======
void lcd_print_int(int num)
{
    char buf[12];
    int i = 0;

    // In so 0
    if (num == 0) {
        lcd_data('0');
        lcd_data(' ');
        lcd_data(' ');
        lcd_data(' ');
        return;
    }

    // Neu la so am
    if (num < 0) {
        lcd_data('-');
        num = -num;
    }

    // Tach tung chu so (dao nguoc)
    while (num > 0 && i < sizeof(buf) - 1) {
        buf[i++] = (num % 10) + '0';
        num /= 10;
    }

    // In nguoc lai
    while (i > 0) {
        lcd_data(buf[--i]);
    }

    // Chen khoang trang de xoa ky tu thua cu
    lcd_data(' ');
    lcd_data(' ');
} 
