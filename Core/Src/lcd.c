/* Minimal LCD driver for the STM32F429I-DISC1.
 * ILI9341 start-up values follow ST's BSP driver. */
#include "lcd.h"
#include "main.h"

extern SPI_HandleTypeDef hspi5;

/* Must match the LTDC layer 0 frame buffer address */
static volatile uint16_t *const framebuffer = (volatile uint16_t *)0xD0000000;

static void send(uint8_t byte, GPIO_PinState is_data)
{
  HAL_GPIO_WritePin(WRX_DCX_GPIO_Port, WRX_DCX_Pin, is_data);
  HAL_GPIO_WritePin(CSX_GPIO_Port, CSX_Pin, GPIO_PIN_RESET);
  if (HAL_SPI_Transmit(&hspi5, &byte, 1, 100) != HAL_OK)
  {
    Error_Handler();
  }
  HAL_GPIO_WritePin(CSX_GPIO_Port, CSX_Pin, GPIO_PIN_SET);
}

/* Send one command byte followed by its parameters */
#define CMD(reg, ...)                                          \
  do {                                                         \
    static const uint8_t args[] = { __VA_ARGS__ };             \
    send((reg), GPIO_PIN_RESET);                               \
    for (unsigned i = 0; i < sizeof args; i++)                 \
      send(args[i], GPIO_PIN_SET);                             \
  } while (0)

void LCD_Init(void)
{
  /* Deselect the gyro (shares SPI5) and idle the LCD control lines */
  HAL_GPIO_WritePin(NCS_MEMS_SPI_GPIO_Port, NCS_MEMS_SPI_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(CSX_GPIO_Port, CSX_Pin, GPIO_PIN_SET);
  HAL_GPIO_WritePin(RDX_GPIO_Port, RDX_Pin, GPIO_PIN_SET);

  LCD_Fill(LCD_BLACK);

  CMD(0xCA, 0xC3, 0x08, 0x50);
  CMD(0xCF, 0x00, 0xC1, 0x30);
  CMD(0xED, 0x64, 0x03, 0x12, 0x81);
  CMD(0xE8, 0x85, 0x00, 0x78);
  CMD(0xCB, 0x39, 0x2C, 0x00, 0x34, 0x02);
  CMD(0xF7, 0x20);
  CMD(0xEA, 0x00, 0x00);
  CMD(0xB1, 0x00, 0x1B);
  CMD(0xB6, 0x0A, 0xA2);
  CMD(0xC0, 0x10);
  CMD(0xC1, 0x10);
  CMD(0xC5, 0x45, 0x15);
  CMD(0xC7, 0x90);
  CMD(0x36, 0xC8);                    /* orientation and colour order */
  CMD(0xF2, 0x00);
  CMD(0xB0, 0xC2);                    /* use the RGB (LTDC) interface */
  CMD(0xB6, 0x0A, 0xA7, 0x27, 0x04);
  CMD(0x2A, 0x00, 0x00, 0x00, 0xEF);  /* columns 0-239 */
  CMD(0x2B, 0x00, 0x00, 0x01, 0x3F);  /* rows 0-319 */
  CMD(0xF6, 0x01, 0x00, 0x06);
  send(0x2C, GPIO_PIN_RESET);
  HAL_Delay(200);

  CMD(0x26, 0x01);
  CMD(0xE0, 0x0F, 0x29, 0x24, 0x0C, 0x0E, 0x09, 0x4E, 0x78,
            0x3C, 0x09, 0x13, 0x05, 0x17, 0x11, 0x00);
  CMD(0xE1, 0x00, 0x16, 0x1B, 0x04, 0x11, 0x07, 0x31, 0x33,
            0x42, 0x05, 0x0C, 0x0A, 0x28, 0x2F, 0x0F);

  send(0x11, GPIO_PIN_RESET);         /* sleep out */
  HAL_Delay(200);
  send(0x29, GPIO_PIN_RESET);         /* display on */
  send(0x2C, GPIO_PIN_RESET);
}

void LCD_FillRect(int x, int y, int w, int h, uint16_t colour)
{
  /* Clip to the screen */
  if (x < 0) { w += x; x = 0; }
  if (y < 0) { h += y; y = 0; }
  if (x + w > LCD_WIDTH)  w = LCD_WIDTH - x;
  if (y + h > LCD_HEIGHT) h = LCD_HEIGHT - y;

  for (int row = y; row < y + h; row++)
    for (int col = x; col < x + w; col++)
      framebuffer[row * LCD_WIDTH + col] = colour;
}

void LCD_Fill(uint16_t colour)
{
  LCD_FillRect(0, 0, LCD_WIDTH, LCD_HEIGHT, colour);
}
