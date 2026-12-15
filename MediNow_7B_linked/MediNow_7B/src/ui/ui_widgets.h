/**
 * Reusable MediNow building blocks. Each helper mirrors a Figma component or
 * auto-layout frame so screens read like the design's layer tree.
 */
#pragma once

#include "lvgl.h"
#include "ui_theme.h"
#include "../fonts/ui_fonts.h"
#include "../assets/ui_assets.h"

/* Layout primitives (transparent, unstyled, size-to-content) */
lv_obj_t *ui_box(lv_obj_t *parent);
lv_obj_t *ui_row(lv_obj_t *parent, int32_t gap);
lv_obj_t *ui_col(lv_obj_t *parent, int32_t gap);
lv_obj_t *ui_col_start(lv_obj_t *parent, int32_t gap);   /* column, children left-aligned */
void ui_set_pad(lv_obj_t *obj, int32_t hor, int32_t ver);
void ui_fill(lv_obj_t *obj, lv_color_t color, lv_opa_t opa, int32_t radius);

lv_obj_t *ui_label(lv_obj_t *parent, const char *text, const lv_font_t *font,
                   lv_color_t color, int32_t letter_space);
lv_obj_t *ui_labelf(lv_obj_t *parent, const lv_font_t *font, lv_color_t color, const char *fmt, ...);
lv_obj_t *ui_image(lv_obj_t *parent, const void *src);
/** Upper-case copy of s in a static buffer (labels copy their text). */
const char *ui_upper(const char *s);

/** Frosted white panel: white fill at bg_opa, 1px white border, soft blue shadow. */
lv_obj_t *ui_glass(lv_obj_t *parent, int32_t w, int32_t h, lv_opa_t bg_opa, int32_t radius);
void ui_shadow(lv_obj_t *obj, lv_color_t color, lv_opa_t opa, int32_t blur, int32_t offset_y);

/** Blue gradient call-to-action. icon_left/icon_right may be NULL. */
lv_obj_t *ui_btn_primary(lv_obj_t *parent, int32_t w, int32_t h, const char *text,
                         const void *icon_left, const void *icon_right);
/** Light blue secondary button. text may be NULL for icon-only. w may be LV_SIZE_CONTENT. */
lv_obj_t *ui_btn_secondary(lv_obj_t *parent, int32_t w, int32_t h, const char *text,
                           const void *icon_left);
/** Flat button: solid colour, text only (keypad keys, dialog buttons). */
lv_obj_t *ui_btn_flat(lv_obj_t *parent, int32_t w, int32_t h, int32_t radius, lv_color_t bg,
                      const char *text, const lv_font_t *font, lv_color_t fg);

/** Rounded status pill. icon may be NULL. */
lv_obj_t *ui_badge(lv_obj_t *parent, const char *text, lv_color_t bg, lv_color_t fg,
                   const void *icon);
/** Stock pill for a product card: "48 packs" / "Only 6 left" / "Out of stock". */
lv_obj_t *ui_stock_badge(lv_obj_t *parent, int product);

/** "MediNow" logotype as two labels. */
lv_obj_t *ui_logotype(lv_obj_t *parent, const lv_font_t *font, int32_t letter_space,
                      lv_color_t now_color);

/* Kiosk chrome shared by all beneficiary screens */
enum {
    UI_CHROME_CART_BUTTON  = 1 << 0,   /* "Cart (n)" button in the header */
    UI_CHROME_NO_FOOTER    = 1 << 1,   /* dashboard: main content fills the screen */
    UI_CHROME_DISPENSING   = 1 << 2,   /* footer shows "Dispensing in progress" */
    UI_CHROME_OFFLINE      = 1 << 3,   /* header shows "Network disconnected" */
};
lv_obj_t *ui_kiosk_screen(const char *step_text, uint32_t flags, lv_obj_t **main_out,
                          lv_flex_align_t main_align);
/** Update the header cart counter after the cart changed. */
void ui_cart_badge_refresh(void);

/** Tappable, underlined quantity (opens the keypad). *value is the number shown;
 *  changed() is called after the keypad applies a value. Returns the label. */
lv_obj_t *ui_qty_value(lv_obj_t *well, int *value, int max, const lv_font_t *font,
                       void (*changed)(void *ctx), void *ctx);
/** Set the label text from the int it is bound to. */
void ui_qty_value_refresh(lv_obj_t *label);

/** Attach a click handler that navigates to a screen. */
void ui_nav_on_click(lv_obj_t *obj, int screen_id);
/** Attach "Home": end the session and go to the start screen. */
void ui_home_on_click(lv_obj_t *obj);

/* ------------------------------------------------------------ overlays */
/** Open a modal dialog (dimmed backdrop on the top layer). Returns the panel. */
lv_obj_t *ui_dialog_open(int32_t w, int32_t h, lv_color_t bg, lv_opa_t bg_opa, int32_t radius);
void ui_dialog_close(void);
void ui_dialog_close_on_click(lv_obj_t *obj);

void ui_keypad_open(int *value, int max, void (*applied)(void *ctx), void *ctx);
void ui_help_open(void);
void ui_insufficient_open(int product);
void ui_toast_added(int product, int qty);
void ui_toast_close(void);

/** Add product to the cart (with the toast), or show "Insufficient stock". */
void ui_add_to_cart(int product, int qty);

/* ------------------------------------- cart / review panel (62:640, 35:27) */
/** 840x431 panel with title, subtitle and the "N total items" pill.
 *  *list is a 794 px wide column of height list_h; *nav a 794 px row for the buttons. */
lv_obj_t *ui_request_panel(lv_obj_t *main, const char *title, const char *subtitle, int32_t list_h,
                           lv_obj_t **list, lv_obj_t **nav);
/** Update the "N total items" pill of the active request panel. */
void ui_request_total_refresh(void);
/** "Your cart is empty" box. */
void ui_cart_empty_message(lv_obj_t *list);
/** Column titles; widths[] are the cell widths (12 px gaps, 12 px side padding). */
void ui_list_headers(lv_obj_t *list, const char *const *titles, const int32_t *widths, int n);
/** Row background (#F8FBFF, radius 10) laid out like ui_list_headers. */
lv_obj_t *ui_list_row(lv_obj_t *list, int32_t h);
/** "Paracetamol / Analgesic" cell. */
void ui_list_name_cell(lv_obj_t *row, int32_t w, int product);
/** "48 packs" cell. */
void ui_list_stock_cell(lv_obj_t *row, int32_t w, int product);

/** Receipt (REQUEST / QUANTITY / TRANSACTION) and the per-medicine chips, from ui_state.dispensed. */
void ui_receipt(lv_obj_t *parent);
