#include <stdio.h>
#include <string.h>

#include "mhscpu.h"

#include "MyCustomConfig.h"

#include "mhscpu_timer.h"
#include "mhscpu_trng.h"

#include "mhscpu_rtc.h"
#include "mhscpu_wdt.h"

#include "lvgl.h"                  
#include "lv_port_disp.h"         // lvgl display
#include "lv_port_indev.h"        // lvgl touch

#include "user.h"

#include "string.h"
#include "lcd.h"

#include "lv_obj_flex_layout_test.h"


#define KEY1             0x31
#define KEY2             0x32
#define KEY3             0x33
#define KEY4             0x34
#define KEY5             0x35
#define KEY6             0x36
#define KEY7             0x37
#define KEY8             0x38
#define KEY9             0x39
#define KEY0             0x30



// 宏定义
#define LV_COLOR_REDISH    lv_color_make(0xFF, 0x66, 0x66)
#define LV_COLOR_GREENISH  lv_color_make(0x66, 0xFF, 0x66)
#define LV_COLOR_BLUEISH   lv_color_make(0x66, 0x66, 0xFF)

// ******************************************************
//               函数原型和定义
// ******************************************************
static void button_event_cb(lv_event_t * e);
static lv_obj_t * create_flex_item(lv_obj_t * parent, const char * text, lv_color_t color);



/**
 * @brief 创建一个带有 Flex 布局的复杂容器示例
 */
void lv_obj_flex_layout_test_demo(void)
{
    lv_obj_t * screen = lv_scr_act();
    lv_obj_t * main_cont = lv_obj_create(screen);
    
    // ... [设置大小、样式和内边距的代码] ...
    lv_obj_set_size(main_cont, lv_pct(90), lv_pct(80));
    lv_obj_center(main_cont);
    //lv_obj_remove_style_all(main_cont);
    lv_obj_set_style_radius(main_cont, 15, LV_PART_MAIN);
    lv_obj_set_style_bg_color(main_cont, lv_color_make(0x33, 0x33, 0x33), LV_PART_MAIN);
    lv_obj_set_style_pad_all(main_cont, 20, LV_PART_MAIN);
    lv_obj_set_style_pad_gap(main_cont, 10, LV_PART_MAIN);

	WaitingFixedKeyPressed(KEY1);
#if 1 
    // === 关键修正 1：启用 Flex 布局算法 ===
    // 使用 LV_LAYOUT_FLEX 枚举值强制转换为布局指针类型
    lv_obj_set_layout(main_cont, LV_LAYOUT_FLEX); 

	WaitingFixedKeyPressed(KEY2);

    
    // === 关键修正 2：设置流向为 Column (垂直) ===
    lv_obj_set_flex_flow(main_cont, LV_FLEX_FLOW_COLUMN); 

	WaitingFixedKeyPressed(KEY3);
    
    // 设置对齐方式
    lv_obj_set_flex_align(main_cont, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

	WaitingFixedKeyPressed(KEY4);

    // ... [创建子对象 1: 标题标签的代码] ...
    lv_obj_t * title_label = lv_label_create(main_cont);
    lv_label_set_text(title_label, "Flex container Column");
    lv_obj_set_style_text_color(title_label, lv_color_white(), LV_PART_MAIN);
    lv_obj_set_width(title_label, LV_SIZE_CONTENT); 

	WaitingFixedKeyPressed(KEY5);
    
    // ... [创建子对象 2: 动态内容容器的代码] ...
    lv_obj_t * content_cont = lv_obj_create(main_cont);
    lv_obj_set_flex_grow(content_cont, 1); 
    lv_obj_set_width(content_cont, lv_pct(100)); 

	WaitingFixedKeyPressed(KEY6);
    
   // lv_obj_remove_style_all(content_cont);
    lv_obj_set_style_radius(content_cont, 50, LV_PART_MAIN);
    lv_obj_set_style_bg_color(content_cont, lv_color_make(0x55, 0x55, 0x55), LV_PART_MAIN);

	WaitingFixedKeyPressed(KEY7);
	
    // === 关键修正 3：启用 Flex 布局算法 ===
    lv_obj_set_layout(content_cont, LV_LAYOUT_FLEX); 

	WaitingFixedKeyPressed(KEY8);
	
    // === 关键修正 4：设置流向为 Row (水平) ===
    lv_obj_set_flex_flow(content_cont, LV_FLEX_FLOW_ROW); 

	WaitingFixedKeyPressed(KEY9);
    
    lv_obj_set_style_pad_all(content_cont, 10, LV_PART_MAIN);

	WaitingFixedKeyPressed(KEY0);
    lv_obj_set_style_pad_gap(content_cont, 15, LV_PART_MAIN);
	WaitingFixedKeyPressed(KEY1);
    lv_obj_set_flex_align(content_cont, LV_FLEX_ALIGN_SPACE_AROUND, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
	WaitingFixedKeyPressed(KEY2);

    // ... [创建子对象 2.1, 2.2, 2.3: 内部元素的代码] ...
    create_flex_item(content_cont, "Item 1", LV_COLOR_REDISH);
	WaitingFixedKeyPressed(KEY3);
    create_flex_item(content_cont, "Item 2", LV_COLOR_GREENISH);
	WaitingFixedKeyPressed(KEY4);
    create_flex_item(content_cont, "Item 3", LV_COLOR_BLUEISH);
	WaitingFixedKeyPressed(KEY5);
    
    // ... [创建子对象 3: 底部按钮的代码] ...
    lv_obj_t * btn = lv_btn_create(main_cont);
	WaitingFixedKeyPressed(KEY6);
    lv_obj_set_width(btn, lv_pct(50));
    lv_obj_set_height(btn, 60);//lv_obj_set_height(btn, LV_SIZE_CONTENT);
	WaitingFixedKeyPressed(KEY7);
    lv_obj_add_event_cb(btn, button_event_cb, LV_EVENT_CLICKED, NULL);
    WaitingFixedKeyPressed(KEY8);
    lv_obj_t * btn_label = lv_label_create(btn);
	WaitingFixedKeyPressed(KEY9);
    lv_label_set_text(btn_label, "button");
	WaitingFixedKeyPressed('A');
    lv_obj_center(btn_label);
	WaitingFixedKeyPressed('B');
    SetTouchPressedXY(1, 150, 200);
	
#endif
}

// ... [辅助函数 button_event_cb 和 create_flex_item 的定义] ...
// (保持不变，已在之前提供)

// ******************************************************
//               辅助函数定义
// ******************************************************

/**
 * @brief 按钮点击事件回调函数
 */
static void button_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    if (code == LV_EVENT_CLICKED) {
			printf("button is pressed!");
//printf("button was pressed！");
		SetTouchPressedXY(0, 0, 0);
        // 确保您的环境中支持 lv_msgbox_create
        lv_obj_t * mbox = lv_msgbox_create(NULL, "note", "Complete!", NULL, true);
        lv_obj_center(mbox);
    }
}

/**
 * @brief 辅助函数：创建 Flex 布局中的一个子项
 */
static lv_obj_t * create_flex_item(lv_obj_t * parent, const char * text, lv_color_t color)
{
    lv_obj_t * item = lv_obj_create(parent);
    
    lv_obj_remove_style_all(item);
    lv_obj_set_style_radius(item, 8, LV_PART_MAIN);
    lv_obj_set_style_bg_color(item, color, LV_PART_MAIN);
    lv_obj_set_style_pad_all(item, 10, LV_PART_MAIN);
    
    lv_obj_set_size(item, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    
    lv_obj_t * label = lv_label_create(item);
    lv_label_set_text(label, text);
    lv_obj_set_style_text_color(label, lv_color_white(), LV_PART_MAIN);

    return item;
}

