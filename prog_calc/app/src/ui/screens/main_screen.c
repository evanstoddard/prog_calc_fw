/*
 * Copyright (C) Ovyl
 */

/**
 * @file main_screen.c
 * @author Evan Stoddard
 * @brief
 */

#include "main_screen.h"
#include "misc/lv_area.h"

#include <lvgl.h>

#include <zephyr/device.h>
#include <zephyr/drivers/display.h>
#include <zephyr/logging/log.h>

/*****************************************************************************
 * Definitions
 *****************************************************************************/

LOG_MODULE_REGISTER(main_screen);

/*****************************************************************************
 * Variables
 *****************************************************************************/

/**
 * @brief Private instance
 */
static struct
{
    lv_obj_t *base;

    lv_obj_t *binary_view;
    lv_obj_t *hex_view;
    lv_obj_t *dec_view;
} prv_inst;

/*****************************************************************************
 * Private Functions
 *****************************************************************************/

/**
 * @brief [TODO:description]
 */
void prv_setup_binary_view(void)
{
    prv_inst.binary_view = lv_obj_create(prv_inst.base);

    lv_obj_set_width(prv_inst.binary_view, LV_HOR_RES);
    lv_obj_set_height(prv_inst.binary_view, 68);

    lv_obj_align(prv_inst.binary_view, LV_ALIGN_TOP_MID, 0, 45);

    lv_obj_set_style_bg_color(prv_inst.binary_view, lv_color_hex(0x0), LV_PART_MAIN);
    lv_obj_set_style_text_color(prv_inst.binary_view, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    lv_obj_t *text = lv_label_create(prv_inst.binary_view);
    lv_label_set_text(text, "63: 0000 0000 0000 0000\n"
                            "47: 0000 0000 0000 0000\n"
                            "31: 0000 0000 0000 0000\n"
                            "15: 0000 0000 0000 0000");
    lv_obj_set_style_text_font(text, &lv_font_unscii_16, LV_PART_MAIN);
    lv_obj_align(text, LV_ALIGN_CENTER, 0, 0);
}

/**
 * @brief [TODO:description]
 */
void prv_setup_hex_view(void)
{
    prv_inst.hex_view = lv_obj_create(prv_inst.base);

    lv_obj_set_width(prv_inst.hex_view, LV_HOR_RES);
    lv_obj_set_height(prv_inst.hex_view, 20);
    lv_obj_align_to(prv_inst.hex_view, prv_inst.binary_view, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    lv_obj_set_style_bg_color(prv_inst.hex_view, lv_color_hex(0x0), LV_PART_MAIN);
    lv_obj_set_style_text_color(prv_inst.hex_view, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    lv_obj_t *text = lv_label_create(prv_inst.hex_view);
    lv_label_set_text(text, "HEX: 8000 0000 0000 0000");

    lv_obj_set_style_text_font(text, &lv_font_unscii_16, LV_PART_MAIN);
}

/**
 * @brief [TODO:description]
 */
void prv_setup_dec_view(void)
{
    prv_inst.dec_view = lv_obj_create(prv_inst.base);

    lv_obj_set_width(prv_inst.dec_view, LV_HOR_RES);
    lv_obj_align_to(prv_inst.dec_view, prv_inst.hex_view, LV_ALIGN_OUT_BOTTOM_MID, 0, 5);

    lv_obj_set_style_bg_color(prv_inst.dec_view, lv_color_hex(0x0), LV_PART_MAIN);
    lv_obj_set_style_text_color(prv_inst.dec_view, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    lv_obj_t *text = lv_label_create(prv_inst.dec_view);
    lv_label_set_text(text, "DEC: 123456789");

    lv_obj_set_style_text_font(text, &lv_font_unscii_16, LV_PART_MAIN);
}

/*****************************************************************************
 * Functions
 *****************************************************************************/

void main_screen_init(void)
{
    prv_inst.base = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(prv_inst.base, lv_color_hex(0x0), LV_PART_MAIN);
    lv_obj_set_style_text_color(prv_inst.base, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    prv_setup_binary_view();
    prv_setup_hex_view();
    prv_setup_dec_view();

    lv_scr_load(prv_inst.base);

    lv_timer_handler();

    const struct device *display_dev;

    display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));

    display_blanking_off(display_dev);
}

lv_obj_t *main_screen_handle(void)
{
    return prv_inst.base;
}
