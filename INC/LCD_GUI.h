#ifndef __LCD_GUI_H
#define __LCD_GUI_H


#define back black

/*UI字符串区*/
extern const char *str_pl[2];//频率
extern const char *str_xw[2];//相位
extern const char *str_zt[2];//状态
extern const char *str_bx[2];//波形
extern const char *str_py[2];//频域
extern const char *str_sy[2];//时域
extern const char *str_yxsj[4];//运行时间

/*状态字符串区*/
extern const char *str_zt_tcz[3];//探测中
extern const char *str_zt_ywc[3];//已完成

typedef void (*Page_type)(void);//指针数组

/*页数刷新函数*/
void page_init_UI_0();//page0
void page_init_UI_1();//page1

/*功能函数*/
void UI_Init();//初始化UI
void LCD_Refresh_zt(const char **zt);//状态更新,值填str_zt_tcz/str_zt_ywc
void LCD_Refresh_xw(uint16_t xw);//更新相位
void LCD_Refresh_pl2(uint16_t frequency);//更新频率2
void LCD_Refresh_pl1(uint16_t frequency);//更新频率1
void LCD_Clear_line();//刷新重置波形区
void LCD_Refresh_Page(uint8_t page_id);//刷新到指定页
void LCD_choose_line_san(uint8_t line,uint16_t color,uint16_t back_color);//选择行标注三角
void LCD_choose_line_kuang(uint8_t line,uint16_t color,uint16_t back_color);//选择行标注方框
void LCD_clear_line_kuang(uint8_t line,uint16_t color);//清理UI选中框
void LCD_clear_line_san(uint8_t line,uint16_t color);//清理UI选中三角形
void LCD_Choose_Line(uint8_t line,uint16_t color);//选中行

#endif // !__LCD_GUI_H