/**
 * MediNow design tokens, taken from the Figma "GUI" file.
 */
#pragma once

#include "lvgl.h"

/* Text */
#define UI_C_TEXT_PRIMARY      lv_color_hex(0x20252D)
#define UI_C_TEXT_SECONDARY    lv_color_hex(0x42566D)
#define UI_C_TEXT_MUTED_START  lv_color_hex(0x43566B)   /* start page body copy */
#define UI_C_BRAND             lv_color_hex(0x076BCB)
#define UI_C_BRAND_START       lv_color_hex(0x0765C4)   /* start page "Now" */

/* Status */
#define UI_C_SUCCESS_BG        lv_color_hex(0xE6F7EF)
#define UI_C_SUCCESS_TEXT      lv_color_hex(0x176548)
#define UI_C_READY_TEXT        lv_color_hex(0x185A45)
#define UI_C_WARN_BG           lv_color_hex(0xFFF1DC)
#define UI_C_WARN_TEXT         lv_color_hex(0x87501A)

/* Surfaces */
#define UI_C_WHITE             lv_color_hex(0xFFFFFF)
#define UI_C_EMBLEM_BG         lv_color_hex(0xDCEEFF)
#define UI_C_SECONDARY_BG      lv_color_hex(0xE9F4FF)
#define UI_C_SECONDARY_BORDER  lv_color_hex(0xD3E8FB)
#define UI_C_SECONDARY_PRESSED lv_color_hex(0xD3E8FB)
#define UI_C_WELL_BORDER       lv_color_hex(0xD4E6F6)
#define UI_C_SUMMARY_BG        lv_color_hex(0xEAF4FE)
#define UI_C_RECEIPT_BG        lv_color_hex(0xEBF5FF)
#define UI_C_DIVIDER           lv_color_hex(0x496A8C)
#define UI_C_ADMIN_TEXT        lv_color_hex(0x2E4A66)

/* Cart, lists and dialogs (Figma frames 62:640, 35:27, 79:9, 113:14) */
#define UI_C_CART_BTN_BG       lv_color_hex(0xE8F3FF)
#define UI_C_CART_BTN_BORDER   lv_color_hex(0xCFE5FD)
#define UI_C_CART_TEXT         lv_color_hex(0x075AAE)
#define UI_C_CART_COUNT_BG     lv_color_hex(0x076ACD)
#define UI_C_QTY_TEXT          lv_color_hex(0x0865C4)
#define UI_C_QTY_BORDER        lv_color_hex(0xCCE0F7)
#define UI_C_HEADING           lv_color_hex(0x232C37)
#define UI_C_SUBHEADING        lv_color_hex(0x43566A)
#define UI_C_ROW_BG            lv_color_hex(0xF8FBFF)
#define UI_C_ROW_TITLE         lv_color_hex(0x23344A)
#define UI_C_ROW_TEXT          lv_color_hex(0x485E75)
#define UI_C_COLUMN_HEAD       lv_color_hex(0x375B7E)
#define UI_C_EMPTY_BG          lv_color_hex(0xF1F8FF)
#define UI_C_EMPTY_TEXT        lv_color_hex(0x46617D)
#define UI_C_CHIP_BG           lv_color_hex(0xE8F3FF)
#define UI_C_CHIP_TEXT         lv_color_hex(0x254B72)
#define UI_C_DIALOG_BLUE       lv_color_hex(0x0967BF)
#define UI_C_DIALOG_TINT       lv_color_hex(0xE8F5FF)
#define UI_C_DIALOG_MUTED      lv_color_hex(0x546378)
#define UI_C_KEY_BG            lv_color_hex(0xE6F1FD)
#define UI_C_KEY_TEXT          lv_color_hex(0x075EAE)
#define UI_C_STEP_ACTIVE_BG    lv_color_hex(0xDCEFFF)
#define UI_C_STEP_IDLE_BG      lv_color_hex(0xEDF3F9)
#define UI_C_ERROR_BG          lv_color_hex(0xFDE9EA)
#define UI_C_ERROR_TEXT        lv_color_hex(0x9C4348)
#define UI_C_BACKDROP          lv_color_hex(0x0F2236)

/* Primary button gradient (top -> bottom) */
#define UI_C_PRIMARY_TOP       lv_color_hex(0x1685EE)
#define UI_C_PRIMARY_BOTTOM    lv_color_hex(0x0868C8)
#define UI_C_PRIMARY_TOP_PR    lv_color_hex(0x0F72D2)
#define UI_C_PRIMARY_BOTTOM_PR lv_color_hex(0x0657A8)
#define UI_C_START_TOP         lv_color_hex(0x168EFF)
#define UI_C_START_BOTTOM      lv_color_hex(0x086CCF)

/* Shadows */
#define UI_C_SHADOW            lv_color_hex(0x26639E)
#define UI_C_SHADOW_START      lv_color_hex(0x2E6BA8)

/* Set to 0 on slow MCUs: large blurred shadows are the most expensive thing to draw. */
#ifndef UI_ENABLE_SHADOWS
#define UI_ENABLE_SHADOWS 1
#endif

/* Kiosk layout */
#define UI_SCREEN_W   1024
#define UI_SCREEN_H   600
#define UI_CONTENT_W  960
