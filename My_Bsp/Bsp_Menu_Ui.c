/*
Bsp_Menu_Ui 只管显示
它只负责 3 件事：
清屏
在 x,y 位置画文字
刷新屏幕显示

靠这个结构体 接口：stType_MenuUiOps
*/

#include "Bsp_Menu_Ui.h"
#include "Oled_Driver.h"
#include "Menu_Core.h"

/**
 * @brief  MenuUi_Clear - 清屏
 * @note   直接调用 OLED 清屏函数
 * @param  None
 * @retval None
 */
static void MenuUi_Clear(void)
{
    OLED_Clear();
}

/**
 * @brief  MenuUi_DrawText - 在指定位置显示字符串
 * @note   这里的 x/y 是字符坐标，不是像素坐标
 * @param  x - x坐标
 * @param  y - y坐标
 * @param  pText - 字符串
 * @retval None
 */
static void MenuUi_DrawText(uint8_t x, uint8_t y, const char *pText)
{
    if (pText == NULL)
        return;

    uint8_t xx = x;
    uint8_t yy = y*2;
    //y是行 x是列
    OLED_PrintString(xx, yy, pText);
}

/**
 * @brief  MenuUi_Refresh - 刷新屏幕
 * @note   当前OLED 驱动是直接写屏风格，这里通常不需要额外刷新
 * @param  None
 * @retval None
 */
static void MenuUi_Refresh(void)
{
    /*
     * 如果你的 OLED_PrintString / OLED_Clear 内部已经直接写入显存并完成刷新，
     * 那这里可以留空。
     * 如果你后面改成“先写缓冲区，再统一刷新”的驱动，
     * 就把刷新函数放这里。
     */
}

static const stType_MenuUiLayout g_stMenuLayout =
{
        .title_x = 0,       /* 标题起始列 */
        .title_y = 0,       /* 标题起始行 */

        .item_text_x = 1,   /* 条目文本起始列 */
        .item_cursor_x = 0, /* 光标列 */
        .item_value_x = 9,  /* 右侧值列 */

        .item_start_y = 1,  /* 条目起始行 */
        .item_row_h = 1,    /* 一个数据所占 条目行高 */

        .hint_x = 0,        /* 提示文本列 */
        .hint_y = 4,        /* 提示文本行 */

        .visible_lines = 4  /* 可见行数 */
};

/* UI接口 */
const stType_MenuUiOps g_stMenuUiOps =
    {
        .Clear = MenuUi_Clear,
        .DrawText = MenuUi_DrawText,
        .Refresh = MenuUi_Refresh,
        .pLayout = &g_stMenuLayout
    };

/**
 * @brief  Bsp_MenuUi_Init - 菜单UI初始化
 * @param  None
 * @retval None
 */
void Bsp_MenuUi_Init(void)
{
    /* TODO: 如果需要，初始化LCD/OLED */
    OLED_Init();
    OLED_Clear();
}
