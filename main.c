#include "ti_msp_dl_config.h"
#include "LCD_Show.h"
#include "LCD_GUI.h"

int main()
{
    SYSCFG_DL_init();
    UI_Init();
        LCD_Choose_Line(1,red);
        delay_ms(1000);
        LCD_Choose_Line(2,red);
        delay_ms(1000);
        LCD_Choose_Line(3,red);
        delay_ms(1000);
        LCD_clear_line_kuang(3,black);
        LCD_clear_line_san(3,back);
    while(1)
    {
        if(DL_GPIO_readPins(GPIO_INPUT_PORT,GPIO_INPUT_TEST_PIN))
        {
            LCD_Clear(black);
        }
    }
}