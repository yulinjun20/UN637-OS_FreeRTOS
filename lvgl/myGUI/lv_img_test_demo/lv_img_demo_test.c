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

#include "lvgl.h"
#include "../lvgl/src/misc/lv_anim.h" // 明确引入 lv_anim 头文件


extern const lv_img_dsc_t earth;

void lv_example_display_rgb565_image(void) {
    // 1. 创建图像对象
    lv_obj_t *img = lv_img_create(lv_scr_act());

    // 2. 设置图像源
    // ****** 核心操作 ******
    // LVGL 使用 lv_img_dsc_t 结构体指针作为数据源
    lv_img_set_src(
        img, 
        &earth // 使用 & 符号获取图像描述符的地址
    );
    // **********************

    // 3. 设置位置
    lv_obj_align(img, LV_ALIGN_CENTER, 0, 0);

    // [可选] 如果您的图片是透明的，可以通过样式设置背景透明
    // lv_obj_set_style_bg_opa(img, LV_OPA_TRANSP, 0);
}



void lv_example_anim_move(lv_obj_t *obj) {
    lv_anim_t a;
    lv_anim_init(&a); 
	
    
    // 1. **核心**：设置动画作用的对象
    lv_anim_set_var(&a, obj); 
    
    // 2. 设置动画执行的回调函数
    // 确保这个类型转换是正确的，如果编译器仍报错，可能是头文件问题或类型不匹配
    lv_anim_set_exec_cb(&a, (lv_anim_exec_xcb_t)lv_obj_set_x); 
    
    // 3. 设置动画值 (确保目标值与起始值不同)
    lv_anim_set_values(&a, 100, 200); // 假设从 x=0 移动到 x=200
    
    // 4. 设置动画时间 (设置一个明显的时长，例如 1秒)
    lv_anim_set_time(&a, 1000); // 1000 毫秒
    
    // 5. 设置动画的循环和延迟
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE); // 无限重复
    lv_anim_set_repeat_delay(&a, 1000); // 每次重复前等待 500ms
    
    // 6. 启动动画
    lv_anim_start(&a);
}

void lv_example_anim_demo(void)
{
	lv_obj_t *my_image = lv_img_create(lv_scr_act());
	lv_obj_align(my_image,LV_ALIGN_BOTTOM_MID, 0, 0);
//	lv_obj_set_style_bg_color(my_image, lv_color_make(255, 0, 0), 0);
	lv_example_anim_move(my_image);
}