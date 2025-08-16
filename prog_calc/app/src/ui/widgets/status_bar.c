/*
 * Copyright (C) Ovyl
 */

/**
 * @file status_bar.c
 * @author Evan Stoddard
 * @brief
 */

#include "status_bar.h"
#include "core/lv_obj_style_gen.h"

/*****************************************************************************
 * Definitions
 *****************************************************************************/

#define SB_HEIGHT 40

#define SB_BATTERY_INDICATOR_PARENT_HEIGHT 20
#define SB_BATTERY_INDICATOR_PARENT_WIDTH 40

#define SB_BATTERY_INDICATOR_LEVEL_MAX_WIDTH (SB_BATTERY_INDICATOR_PARENT_WIDTH - 2)
#define SB_BATTERY_INDICATOR_LEVEL_HEIGHT (SB_BATTERY_INDICATOR_PARENT_HEIGHT - 2)

/*****************************************************************************
 * Variables
 *****************************************************************************/

/**
 * @typedef status_bar_t
 * @brief [TODO:description]
 *
 */
typedef struct status_bar_t
{
    lv_obj_t *base;

    lv_obj_t *left_label;
    lv_obj_t *center_label;

    lv_obj_t *battery_indicator;
    lv_obj_t *battery_level;
} status_bar_t;

static status_bar_t prv_inst;

/*****************************************************************************
 * Private Functions
 *****************************************************************************/

void prv_setup_battery_indicator(void)
{
    // Setup outer battery level indicator
    prv_inst.battery_indicator = lv_obj_create(prv_inst.base);
    lv_obj_set_size(prv_inst.battery_indicator, SB_BATTERY_INDICATOR_PARENT_WIDTH, SB_BATTERY_INDICATOR_PARENT_HEIGHT);
    lv_obj_set_style_pad_all(prv_inst.battery_indicator, 0, LV_PART_MAIN);
    lv_obj_set_style_margin_all(prv_inst.battery_indicator, 0, LV_PART_MAIN);

    lv_obj_align(prv_inst.battery_indicator, LV_ALIGN_RIGHT_MID, 0, 0);

    lv_obj_set_style_bg_color(prv_inst.battery_indicator, lv_color_hex(0xFFFFFF), LV_PART_MAIN);

    lv_obj_set_style_border_width(prv_inst.battery_indicator, 0, LV_PART_MAIN);
    lv_obj_set_style_outline_width(prv_inst.battery_indicator, 1, LV_PART_MAIN);
    lv_obj_set_style_radius(prv_inst.battery_indicator, 0, LV_PART_MAIN);

    // Setup inner battery level box
    prv_inst.battery_level = lv_obj_create(prv_inst.battery_indicator);
    lv_obj_set_size(prv_inst.battery_level, 0, SB_BATTERY_INDICATOR_LEVEL_HEIGHT);

    lv_obj_set_style_pad_all(prv_inst.battery_indicator, 0, LV_PART_MAIN);
    lv_obj_set_style_margin_all(prv_inst.battery_indicator, 0, LV_PART_MAIN);

    lv_obj_align(prv_inst.battery_level, LV_ALIGN_LEFT_MID, 1, 0);

    lv_obj_set_style_bg_color(prv_inst.battery_level, lv_color_hex(0x0), LV_PART_MAIN);

    lv_obj_set_style_border_width(prv_inst.battery_level, 0, LV_PART_MAIN);
    lv_obj_set_style_outline_width(prv_inst.battery_level, 0, LV_PART_MAIN);

    lv_obj_set_style_radius(prv_inst.battery_level, 0, LV_PART_MAIN);
}

/*****************************************************************************
 * Functions
 *****************************************************************************/

void status_bar_init()
{

    lv_obj_set_style_outline_width(lv_layer_top(), 0, LV_PART_MAIN | LV_PART_ANY);

    prv_inst.base = lv_obj_create(lv_layer_top());

    prv_setup_battery_indicator();

    lv_obj_set_style_bg_color(prv_inst.base, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_color(prv_inst.base, lv_color_hex(0x0), LV_PART_MAIN);

    lv_obj_set_size(prv_inst.base, LV_HOR_RES, 40);
    lv_obj_align(prv_inst.base, LV_ALIGN_TOP_MID, 0, 0);

    prv_inst.left_label = lv_label_create(prv_inst.base);
    lv_obj_set_style_text_font(prv_inst.left_label, &lv_font_unscii_16, LV_PART_MAIN);

    lv_obj_align(prv_inst.left_label, LV_ALIGN_CENTER, 0, 0);
    lv_obj_align(prv_inst.left_label, LV_ALIGN_LEFT_MID, 0, 0);
    lv_label_set_text(prv_inst.left_label, "HEX");

    prv_inst.center_label = lv_label_create(prv_inst.base);
    lv_obj_set_style_text_font(prv_inst.center_label, &lv_font_unscii_16, LV_PART_MAIN);

    lv_label_set_text(prv_inst.center_label, "9:41 PM");
    lv_obj_align(prv_inst.center_label, LV_ALIGN_CENTER, 0, 0);
}
