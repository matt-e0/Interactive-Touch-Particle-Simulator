#ifndef LCD_H
#define LCD_H

#include <stdint.h>

#define LCD_WIDTH   240
#define LCD_HEIGHT  320

/* RGB565 colours */
#define LCD_BLACK   0x0000
#define LCD_WHITE   0xFFFF
#define LCD_RED     0xF800
#define LCD_GREEN   0x07E0
#define LCD_BLUE    0x001F

void LCD_Init(void);   /* call after the SDRAM, LTDC and SPI5 are set up */
void LCD_Fill(uint16_t colour);
void LCD_FillRect(int x, int y, int w, int h, uint16_t colour);

#endif
