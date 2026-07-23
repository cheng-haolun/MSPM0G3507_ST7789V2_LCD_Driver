#ifndef __LCD_SHOW_H
#define __LCD_SHOW_H

//引脚定义
#define RST_HIGH DL_GPIO_setPins(LCD_PIN_PORT,LCD_PIN_RES_PIN)
#define RST_LOW DL_GPIO_clearPins(LCD_PIN_PORT,LCD_PIN_RES_PIN)
#define DC_DATA DL_GPIO_setPins(LCD_PIN_PORT,LCD_PIN_DC_PIN)
#define DC_CMD DL_GPIO_clearPins(LCD_PIN_PORT,LCD_PIN_DC_PIN)
#define CS_GET DL_GPIO_clearPins(LCD_PIN_PORT,LCD_PIN_CS_PIN)
#define CS_REALISE DL_GPIO_setPins(LCD_PIN_PORT,LCD_PIN_CS_PIN)
#define BLK_ON DL_GPIO_setPins(LCD_PIN_PORT,LCD_PIN_BLK_PIN)
#define BLK_OFF DL_GPIO_clearPins(LCD_PIN_PORT,LCD_PIN_BLK_PIN)

//颜色定义
#define black  0x0000
#define white  0xFFFF
#define red    0xF800
#define green  0x07E0
#define blue   0x001F
#define yellow 0xFFE0
#define purple 0x8010
#define gold   0xFE40
#define pink   0xF81F
#define orange 0xFD20

#define wideth 240
#define highth 320

#include "stdint.h"
#include "math.h"

/*字符库中，汉字为16*16，数字字母等均为8*16 */

void LCD_ShowNum(int num, uint16_t x, uint16_t y, uint16_t color,uint16_t bak_color);//显示数字串
void LCD_ShowSingleDigit(uint8_t digit, uint16_t x, uint16_t y, uint16_t color,uint16_t bak_color);//显示单个数字
void LCD_ShowWord(char word,uint16_t x,uint16_t y,uint16_t color,uint16_t bak_color);//显示单个字符
void LCD_ShowString(char str[],uint16_t x,uint16_t y,uint16_t color,uint16_t bak_color);//显示字符串
void LCD_ShowImage(const uint8_t img_data[],uint16_t x,uint16_t y,uint16_t wide,uint16_t high);//显示图像
void LCD_Draw_one_point(uint16_t x,uint16_t y,uint16_t color);//绘制点
void LCD_Draw_line(uint16_t line_x,uint16_t line_y,uint16_t *x_data,uint16_t *y_data,uint16_t len,uint16_t color,uint8_t mode);//绘制波形线
void LCD_Full_Window(uint16_t x0,uint16_t y0,uint16_t x1,uint16_t y1,uint16_t color);//填充指定窗口
void LCD_ShowChinese_Single(const char *py_sd_id,uint16_t x,uint16_t y,uint16_t color,uint16_t back_color);//显示单个汉字
void LCD_ShowChinese_String(const char **str,uint16_t x,uint16_t y,uint16_t color,uint16_t back_color,uint16_t len);//显示汉字字符串
void LCD_Draw_line_x(uint16_t start_x,uint16_t start_y,uint16_t line,uint16_t color);//绘制一条x轴的线
void LCD_Draw_line_y(uint16_t start_x,uint16_t start_y,uint16_t line,uint16_t color);//绘制一条y轴的线
//延时函数
void delay_ms(int __ms);
void delay_us(int __us);

void LCD_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1);//创建窗口
void LCD_SendData(uint8_t data);
void SPI_SendData(uint8_t data);
void SPI_SendmoreData(uint8_t *data , uint16_t len);
void LCD_SendmoreData(uint8_t *data, uint16_t len);
void LCD_Clear(uint16_t color);//填充整个屏幕
void LCD_SendCmd(uint8_t cmd);
void LCD_Init(void);
void LCD_REFRESH();

int countDigits1(int num);
int power10(int n);
int stringlen(char string[]);
int find_speical(char word_speical);

#endif