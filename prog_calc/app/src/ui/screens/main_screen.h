/*
 * Copyright (C) Ovyl
 */

/**
 * @file main_screen.h
 * @author Evan Stoddard
 * @brief
 */

#ifndef main_screen_h
#define main_screen_h

#include <lvgl.h>

#ifdef __cplusplus
extern "C" {
#endif

/*****************************************************************************
 * Definitions
 *****************************************************************************/

/*****************************************************************************
 * Structs, Unions, Enums, & Typedefs
 *****************************************************************************/

/*****************************************************************************
 * Function Prototypes
 *****************************************************************************/

/**
 * @brief Initialize Main Screen
 */
void main_screen_init(void);

/**
 * @brief Get handle to main screen
 *
 * @return Handle to main screen
 */
lv_obj_t *main_screen_handle(void);

#ifdef __cplusplus
}
#endif
#endif /* main_screen_h */
