/**
  * @file    menu.c
  * @brief   任务选择菜单（OLED 4行16列）
  * @note    KEY1(PC4)切换光标，KEY2(PC3)确认选择
  *          光标状态：">" 选中中，"*" 已确认
  *          调用方式：在主循环中反复调用 menu_select_task()
  */

#include "menu.h"
#include "oled.h"
#include "key.h"

/* 任务列表定义，修改这里即可增删任务 */
static const char *task_name[] = {
    "Task1",
    "Task2",
    "Task3",
};

#define TASK_NUM  (sizeof(task_name) / sizeof(task_name[0]))

/* 菜单状态 */
#define STATE_SELECTING  0   /* 正在选择 */
#define STATE_CONFIRMED  1   /* 已确认 */

static uint8_t menu_state = STATE_SELECTING;  /* 当前状态 */
static uint8_t cursor     = 0;                /* 光标位置（0 ~ TASK_NUM-1） */
static uint8_t confirmed_task = 0;            /* 已确认的任务编号 */

/**
  * @brief  菜单任务选择函数（主循环中反复调用）
  * @retval 0: 未确认（还在选择中）
  *         1~N: 已确认的任务编号（持续返回，直到按KEY1重新选择）
  * @note   显示格式：
  *         Select Task:
  *         > Task1        ← 选中中（可移动）
  *         * Task2        ← 已确认（光标变*）
  *           Task3        ← 未选中
  */
uint8_t menu_select_task(void)
{
    uint8_t key;
    uint8_t i;

    /* ---- 处理按键 ---- */
    key = key_getnum();

    if (menu_state == STATE_SELECTING)
    {
        if (key == 1)  /* KEY1: 移动光标 */
        {
            cursor++;
            if (cursor >= TASK_NUM) cursor = 0;  /* 循环滚动 */
        }
        else if (key == 2)  /* KEY2: 确认 */
        {
            menu_state = STATE_CONFIRMED;
            confirmed_task = cursor + 1;  /* 返回1~N */
        }
    }
    else if (menu_state == STATE_CONFIRMED)
    {
        if (key == 1)  /* KEY1: 重新选择 */
        {
            menu_state = STATE_SELECTING;
            confirmed_task = 0;
        }
    }

    /* ---- 刷新显示 ---- */
    oled_clear();

    /* 标题行 */
    oled_show_string(1, 1, "Select Task:");

    /* 任务列表，每行一个任务，带光标 */
    for (i = 0; i < TASK_NUM; i++)
    {
        if (menu_state == STATE_CONFIRMED && i == cursor)
        {
            /* 已确认的任务：光标变为"*" */
            oled_show_string(i + 2, 1, "*");
        }
        else if (menu_state == STATE_SELECTING && i == cursor)
        {
            /* 当前选中但未确认：光标为">" */
            oled_show_string(i + 2, 1, ">");
        }
        else
        {
            /* 未选中：空白占位 */
            oled_show_string(i + 2, 1, " ");
        }

        oled_show_string(i + 2, 2, (char *)task_name[i]);
    }

    /* ---- 返回值 ---- */
    if (menu_state == STATE_CONFIRMED)
    {
        return confirmed_task;  /* 持续返回任务编号，直到按KEY1重新选择 */
    }

    return 0;  /* 还在选择中 */
}
