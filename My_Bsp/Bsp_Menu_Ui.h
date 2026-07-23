#ifndef BSP_MENU_UI_H_
#define BSP_MENU_UI_H_

#include "Menu_Core.h"

/* UI接口 */
extern const stType_MenuUiOps g_stMenuUiOps;

/**
 * @brief  Bsp_MenuUi_Init - 菜单UI初始化
 * @param  None
 * @retval None
 */
void Bsp_MenuUi_Init(void);

#endif
