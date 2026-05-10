#include "hal_display.h"

static uint8 text[20] = {0};

void hal_display_init(void)
{
    tft180_set_dir(TFT180_CROSSWISE);
    tft180_set_font(TFT180_6X8_FONT);
    tft180_init();
    tft180_set_color(RGB565_WHITE, RGB565_BLACK);
}

void hal_menu_display(void)
{
    tft180_show_string(0, 0, "Menu");

    sprintf(text, "task : %d", g_sys_state.task_num + 1);
    tft180_show_string(0, 20, text);
    
    
}
