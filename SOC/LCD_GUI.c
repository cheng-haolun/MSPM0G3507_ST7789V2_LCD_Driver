#include "ti_msp_dl_config.h"
#include "LCD_GUI.h"
#include "LCD_Show.h"
#include "LCD_Chinese_Font.h"

/*UI字符串区*/
const char *str_pl[2]={pin_2_0,lv_4_0};
const char *str_xw[2]={xiang_4_0,wei_4_0};
const char *str_zt[2]={zhuang_4_0,tai_4_0};
const char *str_bx[2]={bo_1_0,xing_2_0};
const char *str_py[2]={pin_2_0,yu_4_0};
const char *str_sy[2]={shi_2_0,yu_4_0};
const char *str_yxsj[4]={yun_4_0,xing_2_1,shi_2_0,jian_1_0};
const char *str_xwc[3]={xiang_4_0,wei_4_0,cha_1_0};

/*状态字符串区*/
const char *str_zt_tcz[3]={tai_4_0,ce_4_0,zhong_1_0};
const char *str_zt_ywc[3]={yi_3_0,wan_2_0,cheng_2_0};

/*页码数组*/
Page_type Page[10]={page_init_UI_0,page_init_UI_1};

#define line_startx 10
#define line_starty 280

void UI_Init()
{
    /*LCD屏幕初始化*/
    LCD_Init();
    LCD_Refresh_Page(0);
}

void LCD_Refresh_pl1(uint16_t frequency)
{
    LCD_Full_Window(53,20,85,36,back);
    LCD_ShowNum(frequency,53,20,blue,back);
}

void LCD_Refresh_pl2(uint16_t frequency)
{
    LCD_Full_Window(53,40,85,56,back);
    LCD_ShowNum(frequency,53,40,red,back);
}

void LCD_Refresh_xw(uint16_t xw)
{
    LCD_Full_Window(45,60,69,76,back);
    LCD_ShowNum(xw,45,60,yellow,back);
}

void LCD_Refresh_zt(const char **zt)
{
    LCD_Full_Window(45,60,69,76,back);
    LCD_ShowChinese_String(zt,45,60,white,back,3);
}

void LCD_Clear_line()
{
    LCD_Full_Window(10,150,240,280,back);
}

void LCD_Refresh_Page(uint8_t page_id)
{
    if(page_id<=10)
    {
        Page[page_id]();
    }
    else 
    {
        LCD_Clear(back);

        LCD_ShowString("ID_ERROR",100,130,red,back);
    }
}

void LCD_choose_line_san(uint8_t line,uint16_t color,uint16_t back_color)
{
    uint8_t i,j,point;
    if(line>=1)
    {
        LCD_Full_Window(220,((line-1)*20)-3,240,(line*20)-3,back_color);
    }

    LCD_SetWindow(220,(line*20)-3,240,(line*20)+17);
    CS_GET;
    DC_DATA;
    for(j=0;j<20;j++)
    {
        if(j<10)
        {
            for(point=0;point<j+1;point++)
            {
                SPI_SendData(color>>8);
                SPI_SendData(color&0xFF);
            }
            for(i=0;i<19-j;i++)
            {
                SPI_SendData(back_color>>8);
                SPI_SendData(back_color&0xFF);
            }
        }
        else
        {
            for(point=0;point<19-j;point++)
            {
                SPI_SendData(color>>8);
                SPI_SendData(color&0xFF);
            }
            for(i=0;i<j+1;i++)
            {
                SPI_SendData(back_color>>8);
                SPI_SendData(back_color&0xFF);
            }
        }
    }
    CS_REALISE;
}

void LCD_choose_line_kuang(uint8_t line,uint16_t color,uint16_t back_color)
{
    LCD_clear_line_kuang(line-1,back_color);

    LCD_Draw_line_x(0,(line*20)-4,216,color);
    LCD_Draw_line_x(0,((line+1)*20)-4,216,color);
    LCD_Draw_line_y(0,line*20-4,20,color);
    LCD_Draw_line_y(216,line*20-4,20,color);
}

void LCD_clear_line_kuang(uint8_t line,uint16_t color)
{
    LCD_Draw_line_x(0,(line*20)-4,216,color);
    LCD_Draw_line_x(0,((line+1)*20)-4,216,color);
    LCD_Draw_line_y(0,line*20-4,20,color);
    LCD_Draw_line_y(216,line*20-4,20,color);
}

void LCD_clear_line_san(uint8_t line,uint16_t color)
{
    uint16_t i;
    LCD_SetWindow(220,(line*20)-3,240,(line*20)+16);

    DC_DATA;
    CS_GET;
    for(i=0;i<400;i++)
    {
        SPI_SendData(color>>8);
        SPI_SendData(color&0xFF);
    }
    CS_REALISE;
}

void LCD_Choose_Line(uint8_t line,uint16_t color)
{
    if(line>20)
    {
        LCD_choose_line_kuang(1,color,back);
        LCD_choose_line_san(1,color,back);
    }
    LCD_choose_line_kuang(line,color,back);
    LCD_choose_line_san(line,color,back);
}

void page_init_UI_0()
{
    LCD_Clear(back);
    /*UI初始化区*/
    LCD_ShowString("ADC-Detect-System",50,0,white,back);//标题展示
    //UI第一行  频率1
    LCD_ShowChinese_String(str_pl,5,20,blue,back,2);
    LCD_ShowWord('1',37,20,blue,back);
    LCD_ShowString("Hz",93,20,blue,back);
    LCD_ShowNum(1000,53,20,blue,back);
    //UI第二行  频率2
    LCD_ShowChinese_String(str_pl,5,40,red,back,2);
    LCD_ShowWord('2',37,40,red,back);
    LCD_ShowString("Hz",93,40,red,back);
    LCD_ShowNum(1000,53,40,red,back);
    //UI第三行  相位
    LCD_ShowChinese_String(str_xw,5,60,yellow,back,2);
    LCD_ShowChinese_Single(du,70,60,yellow,back);
    LCD_ShowNum(180,45,60,yellow,back);
    //UI第四行  状态
    LCD_ShowChinese_String(str_zt,5,80,white,back,2);
    LCD_ShowChinese_String(str_zt_ywc,45,80,white,back,3);
    //UI第五行  波形
    LCD_ShowChinese_String(str_bx,37,100,pink,back,2);
    LCD_ShowChinese_Single(down,69,100,pink,back);
    LCD_ShowChinese_String(str_sy,5,100,pink,back,2);
    //UI最后一行 运行时间
    LCD_ShowChinese_String(str_yxsj,10,300,white,back,4);
    LCD_ShowString("00",82,300,white,back);
    LCD_ShowString("00",106,300,white,back);
    LCD_ShowString("00",130,300,white,back);

    //显示冒号
    LCD_ShowWord(':',45,20,blue,back);
    LCD_ShowWord(':',45,40,red,back);
    LCD_ShowWord(':',37,60,yellow,back);
    LCD_ShowWord(':',37,80,white,back);
    LCD_ShowWord(':',74,300,white,back);
    LCD_ShowWord(':',98,300,white,back);
    LCD_ShowWord(':',122,300,white,back);

    //绘制坐标系
    LCD_Draw_line_x(0,280,240,orange);
    LCD_Draw_line_y(10,160,130,orange);

    //释放CS
    CS_REALISE;
}

void page_init_UI_1()
{
    LCD_Clear(back);
    //UI前三行，相位1,2,差;
    LCD_ShowChinese_String(str_xw,30,60,blue,back,2);
    LCD_ShowChinese_String(str_xw,30,80,red,back,2);
    LCD_ShowChinese_String(str_xwc,30,100,gold,back,3);
    //相位数字
    LCD_ShowNum(1,62,60,blue,back);
    LCD_ShowNum(2,62,80,red,back);
    //冒号
    LCD_ShowWord(':',70,60,blue,back);
    LCD_ShowWord(':',70,80,red,back);
    LCD_ShowWord(':',78,100,gold,back);
    //释放CS
    CS_REALISE;
}
