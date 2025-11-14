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

#include "lv_obj_test.h"


#include "lvgl.h"

#if 0
/**
 * @brief 测试基础对象 lv_obj 的函数
 */
void lv_obj_test_demo(void)
{
    // ------------------------------------
    // 1. 创建基础对象 (Container)
    // ------------------------------------
    
    // 创建一个基础对象。所有对象都必须有一个父对象。
    // NULL 表示将它作为当前活动屏幕的子对象。
    lv_obj_t * base_obj = lv_obj_create(lv_scr_act());

    // ------------------------------------
    // 2. 设置对象尺寸和位置
    // ------------------------------------

    // 设置对象的位置和大小。
    // 这里将其放在屏幕中央，大小为屏幕宽度的 80% 和高度的 60%。
    lv_obj_set_size(base_obj, lv_pct(80), lv_pct(60));
    lv_obj_center(base_obj); 

    // ------------------------------------
    // 3. 设置对象样式 (Style)
    // ------------------------------------

    // 移除默认的边框、填充和圆角（使它更像一个简单的“容器”）
    //lv_obj_remove_style_all(base_obj); 
    
    // 添加一个新的样式属性：背景颜色
    lv_obj_set_style_bg_color(base_obj, lv_color_make(0x00, 0xAA, 0xFF), LV_PART_MAIN);
    // 添加圆角
    lv_obj_set_style_radius(base_obj, 50, LV_PART_MAIN);
    // 添加内边距/填充
    lv_obj_set_style_pad_all(base_obj, 20, LV_PART_MAIN);

    // ------------------------------------
    // 4. 在基础对象内创建子对象 (Label)
    // ------------------------------------

    // 创建一个标签对象，以 base_obj 作为父对象
    lv_obj_t * label = lv_label_create(base_obj);
    lv_label_set_text(label, "lv_obj");
    lv_obj_center(label); // 将标签对象置于父对象 (base_obj) 的中心

    // ------------------------------------
    // 5. 添加事件处理 (Event Handling)
    // ------------------------------------
    
    // 为基础对象添加一个点击事件处理器
    lv_obj_add_event_cb(base_obj, base_obj_event_cb, LV_EVENT_CLICKED, NULL);
    
    // 提示用户可以点击
    lv_obj_t * hint_label = lv_label_create(lv_scr_act());
    lv_label_set_text(hint_label, "click blue area");
    lv_obj_align(hint_label, LV_ALIGN_BOTTOM_MID, 0, -10);
}

/**
 * @brief 基础对象点击事件回调函数
 */
static void base_obj_event_cb(lv_event_t * e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_target(e);

    if (code == LV_EVENT_CLICKED) {
        // 点击事件发生时，改变对象的颜色作为反馈
        static bool is_clicked = false;
        if (is_clicked) {
            lv_obj_set_style_bg_color(obj, lv_color_make(0x00, 0xAA, 0xFF), LV_PART_MAIN); // 变回蓝色
            is_clicked = false;
        } else {
            lv_obj_set_style_bg_color(obj, lv_color_make(0xFF, 0x55, 0x55), LV_PART_MAIN); // 变成红色
            is_clicked = true;
        }
        
        // 打印调试信息
      //  LV_LOG_USER("Base object clicked! Color changed.");
          printf("Base object clicked! Color changed.");
    }
}

#else
//================================================================
// 按钮的事件回调函数
static void myBtn_event(lv_event_t *event)
{
    lv_obj_t *btn = lv_event_get_target(event);                    // 获得调用这个回调函数的对象
    if (event->code == LV_EVENT_CLICKED)
    {
        static uint8_t cnt = 0;
        cnt++;
        lv_obj_t *label = lv_obj_get_child(btn, NULL);             // 获取第1个子对象(我们在设计时，已安排了它的第1个子对象是一个label对象)
        lv_label_set_text_fmt(label, "Button: %d", cnt);           // 设置标签的文本，写法类似printf
    }
}

void lv_obj_test_demo(void)
{

	// 按钮
	lv_obj_t *myBtn = lv_btn_create(lv_scr_act());								 // 创建按钮; 父对象：当前活动屏幕
	lv_obj_set_pos(myBtn, 10, 10);												 // 设置坐标
	lv_obj_set_size(myBtn, 120, 50);											 // 设置大小
	lv_obj_add_event_cb(myBtn, myBtn_event, LV_EVENT_CLICKED, NULL); 

	// 按钮上的文本
	lv_obj_t *label_btn = lv_label_create(myBtn);								 // 创建文本标签，父对象：上面的btn按钮
	lv_obj_align(label_btn, LV_ALIGN_CENTER, 0, 0); 							 // 对齐于：父对象
	lv_label_set_text(label_btn, "Test");										 // 设置标签的文本

	// 独立的标签
	lv_obj_t *myLabel = lv_label_create(lv_scr_act());							 // 创建文本标签; 父对象：当前活动屏幕
lv_obj_set_style_text_font(
        myLabel,                      // 目标对象
        &lv_customer_font_SourceHanSerifSC_Regular_18,        // 【核心】您的中文字体结构体地址
        LV_PART_MAIN                // 应用于对象的主体部分
    );
	//	lv_label_set_text(myLabel, "123一二三"); 								 // 设置标签的文本
	lv_label_set_text(myLabel,"深圳合纵富科技有限公司!"); 
	lv_obj_align(myLabel, LV_ALIGN_CENTER, 0, 0);								 // 对齐于：父对象
	lv_obj_align_to(myBtn, myLabel, LV_ALIGN_OUT_TOP_MID, 0, -20);				 // 对齐于：某对象

	while(1)
	{
    	WaitingFixedKeyPressed('1');
    	SetTouchPressedXY(1, 160, 75);
	}
}

#endif


