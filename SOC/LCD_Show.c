#include "ti_msp_dl_config.h"
#include "LCD_Show.h"
#include "LCD_WordData.h"
#include "LCD_Image_data.h"
#include "LCD_Chinese_Font.h"

void delay_us(int __us) { delay_cycles( (CPUCLK_FREQ / 1000 / 1000)*__us); }
void delay_ms(int __ms) { delay_cycles( (CPUCLK_FREQ / 1000)*__ms); }

void SPI_SendData(uint8_t data)
{
	while (DL_SPI_isBusy(SPI_0_INST));
	DL_SPI_transmitData8(SPI_0_INST,data); 
	while (DL_SPI_isBusy(SPI_0_INST));
}

void SPI_SendmoreData(uint8_t *data , uint16_t len)
{
	while(len--)
	{
  		DL_SPI_transmitData8(SPI_0_INST,(*data++)); 
		while (DL_SPI_isBusy(SPI_0_INST));
	}
}

void LCD_SendCmd(uint8_t cmd)
{
	CS_GET;
	DC_CMD;
	SPI_SendData(cmd);
	CS_REALISE;
}

void LCD_SendmoreData(uint8_t *data, uint16_t len)
{
	DC_DATA;
	while (DL_SPI_isBusy(SPI_0_INST));
	SPI_SendmoreData(data,len);
}


void LCD_SendData(uint8_t data)
{
	CS_GET;
	DC_DATA;
	SPI_SendData(data);
	CS_REALISE;
}

void LCD_Init(void)
{
	RST_LOW;
	delay_ms(125);  
	RST_HIGH;
	delay_ms(100);
	BLK_ON;
	delay_ms(100);

	LCD_SendCmd(0x01);//软件复位
	delay_ms(120);

	LCD_SendCmd(0x11);//退出睡眠模式
	delay_ms(220);

	LCD_SendCmd(0x36);// MADCTL
	LCD_SendData(0x00);	

	LCD_SendCmd(0x3A);//COLMOD
	LCD_SendData(0x05); 	

	LCD_SendCmd(0xC6);			
	LCD_SendData(0x0F); //0x0F:60Hz        	

	LCD_SendCmd(0x21);

	LCD_REFRESH();
	delay_ms(20);
	
}
 
void LCD_REFRESH()
{
	LCD_SendCmd(0x29);
}

void LCD_SetWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{		
	CS_GET;
	DC_CMD;
    SPI_SendData(0x2A);
	DC_DATA	;
		SPI_SendData(x0 >> 8 & 0xFF);
		SPI_SendData(x0& 0xFF);
		SPI_SendData(x1 >> 8 & 0xFF);
		SPI_SendData(x1& 0xFF);
	CS_REALISE;

	CS_GET;
	DC_CMD;	
    SPI_SendData(0x2B);
	DC_DATA;
		SPI_SendData(y0 >> 8 & 0xFF);
		SPI_SendData(y0& 0xFF);
		SPI_SendData(y1 >> 8 & 0xFF);
		SPI_SendData(y1& 0xFF);
		CS_REALISE;
	LCD_SendCmd(0x2C);
}

void LCD_Full_Window(uint16_t x0,uint16_t y0,uint16_t x1,uint16_t y1,uint16_t color)
{
	uint16_t high,wide,i,j;

	wide=x1-x0+1;
	high=y1-y0+1;

	LCD_SetWindow(x0,y0,x1,y1);

	DC_DATA;
	CS_GET;
	for(i=0;i<high;i++)
	{
		for(j=0;j<wide;j++)
		{
			SPI_SendData(color>>8 & 0xFF);
			SPI_SendData(color & 0xFF);
		}
	}
	CS_REALISE;
}

void LCD_Clear(uint16_t color) 
{
	LCD_Full_Window(0,0,239,319,color);
}

void LCD_ShowNum(int num, uint16_t x, uint16_t y, uint16_t color,uint16_t bak_color)
{
	uint16_t nowx=x;
	uint16_t nowy=y;
	if(num<0)
	{
		num*=(-1);
		LCD_REFRESH();
		LCD_ShowSingleDigit(10,nowx,nowy,color,bak_color);
		nowx+=8;
	}
	
	int len = countDigits1(num);

	for(int i=0;i<len;i++)
	{
		if((nowx+7) >= 239) 
		{
			nowx=x;
			nowy+=16;
		}
		uint8_t printx= (num / power10(len-1-i))  % 10;
		LCD_REFRESH();
		LCD_ShowSingleDigit(printx,nowx,nowy,color,bak_color);
		nowx+=8;
	}
}

void LCD_ShowSingleDigit(uint8_t digit, uint16_t x, uint16_t y, uint16_t color,uint16_t bak_color)
{
	uint8_t piexl_data[16];
    LCD_SetWindow(x, y, x+7, y+15);
    for (int row = 0; row < 16; row++) 
    {
      uint8_t line = num_data[digit][row];  // 当前行的8列数据 
		for (int col = 0; col < 8; col++) 
       { 
          uint8_t bit = (line >> (7 - col)) & 1;
          uint16_t pixel = bit ? color : bak_color;
          piexl_data[col*2] = pixel >> 8; 
					piexl_data[col*2+1] = pixel & 0xFF;
       }
			CS_GET;
			LCD_SendmoreData(piexl_data,16);
			while (DL_SPI_isBusy(SPI_0_INST));
			CS_REALISE;
    }
}

void LCD_ShowWord(char word,uint16_t x,uint16_t y,uint16_t color,uint16_t bak_color)
{
	int val = (int)word;
	int numornot=0;
	LCD_SetWindow(x, y, x+7, y+15);
	uint8_t send_data[16];
	uint8_t line[16];
	if(val>=65 && val<=90)//large
	{
		val-=65;
		for(int row=0;row < 16;row++)
		{
			line[row] = word_large[val][row];
		}
	}
	else if(val>=97 && val<= 122)//little
	{
		val-=97;
		for(int row=0;row < 16;row++)
		{
			line[row] = word_little[val][row];
		}
	}
	else if(val>=48 && val<=57)//num
	{
		val-=48;
		LCD_ShowNum(val,x,y,color,bak_color);
		numornot = 1;
	}
	else
	{
		val = find_speical(word);
		for(int row=0;row < 16;row++)
		{
			line[row] = word_special[val][row];
		}
	}
	if(numornot!=1)
	{
		for(int row=0;row < 16;row++)
		{
			for(int col=0;col<8;col++)
			{
				uint8_t have_or_not = (line[row] >> (7-col)) & 1;
				uint16_t send = have_or_not ? color : bak_color;
				send_data[col*2] = send >> 8;
				send_data[col*2+1] = send & 0xFF;
			}
			CS_GET;
			LCD_SendmoreData(send_data,16);
			while (DL_SPI_isBusy(SPI_0_INST));
			CS_REALISE;
		}
	}
}

void LCD_ShowString(char str[],uint16_t x,uint16_t y,uint16_t color,uint16_t bak_color)
{
	int len=stringlen(str);
	uint16_t nowx=x;
	uint16_t nowy=y;
	
	for(int i = 0;i < len;i++)
	{
		if((nowx+7) >= 239) 
		{
			nowx=x;
			nowy+=16;
		}
		LCD_REFRESH();
		LCD_ShowWord(str[i],nowx,nowy,color,bak_color);
		nowx+=8;
	}
}

void LCD_ShowImage(const uint8_t img_data[],uint16_t x,uint16_t y,uint16_t wide,uint16_t high)
{
	LCD_SetWindow(x,y,x+wide-1,y+high-1);
	CS_GET;
	DC_DATA;
	LCD_SendmoreData((uint8_t *)img_data,wide*high*2);
	while (DL_SPI_isBusy(SPI_0_INST));
	CS_REALISE;
}

void LCD_Draw_one_point(uint16_t x,uint16_t y,uint16_t color)
{
	LCD_SetWindow(x,y,x+1,y+1);
	uint8_t data[2]={color>>8,color&0xFF};
	CS_GET;
	LCD_SendmoreData(data,2);
	CS_REALISE;
}

void LCD_ShowChinese_Single(const char *py_sd_id,uint16_t x,uint16_t y,uint16_t color,uint16_t back_color)
{
	uint8_t i,j,have_or_none;
	uint16_t send;
	LCD_SetWindow(x,y,x+15,y+15);

	for(j=0;j<16;j++)
	{
		for(i=0;i<8;i++)
		{
			have_or_none = ((*py_sd_id)>>i) & 1;
			send = have_or_none ? color:back_color;
			LCD_SendData(send>>8);
			LCD_SendData(send & 0xFF);
		}
		py_sd_id++;
	}
	for(j=0;j<16;j++)
	{
		for(i=0;i<8;i++)
		{
			have_or_none = ((*py_sd_id)>>i) & 1;
			send = have_or_none ? color:back_color;
			LCD_SendData(send>>8);
			LCD_SendData(send & 0xFF);
		}
		py_sd_id++;
	}
}

void LCD_ShowChinese_String(const char **str,uint16_t x,uint16_t y,uint16_t color,uint16_t back_color,uint16_t len)
{
	uint16_t i,nowx,nowy;

	nowx=x;
	nowy=y;

	if(nowx >= 240)
	{
		nowx=0;
	}
	if(nowy >= 320)
	{
		nowy=0;
	}

	for(i=0;i<len;i++)
	{
		LCD_ShowChinese_Single(str[i],nowx,nowy,color,back_color);
		nowx += 16;
		if(nowx >= wideth)
		{
			nowx=x;
			nowy+=16;
		}
	}	
}

void LCD_Draw_line(uint16_t line_x,uint16_t line_y,uint16_t *x_data,uint16_t *y_data,uint16_t len,uint16_t color,uint8_t mode)
{
	uint16_t x_draw,y_draw,x_old,y_old;

	if(len>=240)
	{
		len=240;
	}
	x_draw=(*x_data)+line_x;
	x_old=x_draw;
	if(mode==0)
	{
		while(len--)
		{
			y_draw=line_y-(*y_data++);
			LCD_Draw_one_point(x_old++,y_draw,color);
		}
	}
	else
	{
		while(len--)
		{
			y_draw=line_y-(*y_data++);
			x_draw=(*x_data++)+line_x;
			LCD_Draw_one_point(x_draw,y_draw,color);
		}
	}
}

void LCD_Draw_line_x(uint16_t start_x,uint16_t start_y,uint16_t line,uint16_t color)
{
	LCD_Full_Window(start_x,start_y,start_x+line,start_y+1,color);
}

void LCD_Draw_line_y(uint16_t start_x,uint16_t start_y,uint16_t line,uint16_t color)
{
	LCD_Full_Window(start_x,start_y,start_x+1,start_y+line,color);
}

int countDigits1(int num)
{
	if (num == 0) return 1;
    int count = 0;
    while (num > 0) {
        num = num / 10;
        count++;
    }
    return count;
}

int power10(int n) 
{
    int result = 1;
    for (int i = 0; i < n; i++) {
        result *= 10;
    }
    return result;
}

int stringlen(char string[])
{
	int len = 0;
	int i = 0;
	while(string[i]!= '\0')
	{
		len++;
		i++;
	}
	return len;
}

int find_speical(char speical_word)
{
	int flag=-1;
	switch((int)speical_word)
	{
		case 96  :flag=0;break;
		case 126 :flag=1;break;
		case 33  :flag=2;break;
		case 64  :flag=3;break;
		case 35  :flag=4;break;
		case 36  :flag=5;break;
		case 37  :flag=6;break;
		case 94  :flag=7;break;
		case 38  :flag=8;break;
		case 42  :flag=9;break;
		case 40  :flag=10;break;
		case 41  :flag=11;break;
		case 45  :flag=12;break;
		case 95  :flag=13;break;
		case 61  :flag=14;break;
		case 43  :flag=15;break;
		case 91  :flag=16;break;
		case 93  :flag=17;break;
		case 123 :flag=18;break;
		case 125 :flag=19;break;
		case 92  :flag=20;break;
		case 124 :flag=21;break;
		case 59  :flag=22;break;
		case 58  :flag=23;break;
		case 39  :flag=24;break;
		case 34  :flag=25;break;
		case 44  :flag=26;break;
		case 46  :flag=27;break;
		case 60  :flag=28;break;
		case 62  :flag=29;break;
		case 47  :flag=30;break;
		case 63  :flag=31;break;
		case 32  :flag=32;break;
	}
	return flag;
}