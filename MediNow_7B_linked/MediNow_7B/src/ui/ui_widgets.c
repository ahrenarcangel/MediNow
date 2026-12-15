#include "ui_widgets.h"
#include "ui.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ---------------------------------------------------------------- layout */

lv_obj_t *ui_box(lv_obj_t *parent)
{
    lv_obj_t *o = lv_obj_create(parent);
    lv_obj_remove_style_all(o);
    lv_obj_set_size(o, LV_SIZE_CONTENT, LV_SIZE_CONTENT);
    lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_flag(o, LV_OBJ_FLAG_OVERFLOW_VISIBLE);   /* let child shadows show */
    return o;
}

static lv_obj_t *flex_box(lv_obj_t *parent, lv_flex_flow_t flow, int32_t gap)
{
    lv_obj_t *o = ui_box(parent);
    lv_obj_set_flex_flow(o, flow);
    lv_obj_set_flex_align(o, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(o, gap, 0);
    lv_obj_set_style_pad_row(o, gap, 0);
    return o;
}

lv_obj_t *ui_row(lv_obj_t *parent, int32_t gap) { return flex_box(parent, LV_FLEX_FLOW_ROW, gap); }
lv_obj_t *ui_col(lv_obj_t *parent, int32_t gap) { return flex_box(parent, LV_FLEX_FLOW_COLUMN, gap); }

lv_obj_t *ui_col_start(lv_obj_t *parent, int32_t gap)
{
    lv_obj_t *o = ui_col(parent, gap);
    lv_obj_set_flex_align(o, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    return o;
}

void ui_set_pad(lv_obj_t *obj, int32_t hor, int32_t ver)
{
    lv_obj_set_style_pad_hor(obj, hor, 0);
    lv_obj_set_style_pad_ver(obj, ver, 0);
}

void ui_fill(lv_obj_t *obj, lv_color_t color, lv_opa_t opa, int32_t radius)
{
    lv_obj_set_style_bg_color(obj, color, 0);
    lv_obj_set_style_bg_opa(obj, opa, 0);
    lv_obj_set_style_radius(obj, radius, 0);
}

lv_obj_t *ui_label(lv_obj_t *parent, const char *text, const lv_font_t *font,
                   lv_color_t color, int32_t letter_space)
{
    lv_obj_t *l = lv_label_create(parent);
    lv_label_set_text(l, text);
    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_text_color(l, color, 0);
    if(letter_space) lv_obj_set_style_text_letter_space(l, letter_space, 0);
    return l;
}

lv_obj_t *ui_labelf(lv_obj_t *parent, const lv_font_t *font, lv_color_t color, const char *fmt, ...)
{
    char buf[128];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    return ui_label(parent, buf, font, color, 0);
}

lv_obj_t *ui_image(lv_obj_t *parent, const void *src)
{
    lv_obj_t *img = lv_image_create(parent);
    lv_image_set_src(img, src);
    return img;
}

const char *ui_upper(const char *s)
{
    static char buf[64];
    size_t i = 0;
    for(; s[i] && i < sizeof(buf) - 1; i++) {
        char c = s[i];
        buf[i] = (c >= 'a' && c <= 'z') ? (char)(c - 32) : c;
    }
    buf[i] = 0;
    return buf;
}

/* --------------------------------------------------------------- surfaces */

void ui_shadow(lv_obj_t *obj, lv_color_t color, lv_opa_t opa, int32_t blur, int32_t offset_y)
{
#if UI_ENABLE_SHADOWS
    lv_obj_set_style_shadow_color(obj, color, 0);
    lv_obj_set_style_shadow_opa(obj, opa, 0);
    lv_obj_set_style_shadow_width(obj, blur, 0);
    lv_obj_set_style_shadow_offset_y(obj, offset_y, 0);
#else
    LV_UNUSED(obj); LV_UNUSED(color); LV_UNUSED(opa); LV_UNUSED(blur); LV_UNUSED(offset_y);
#endif
}

lv_obj_t *ui_glass(lv_obj_t *parent, int32_t w, int32_t h, lv_opa_t bg_opa, int32_t radius)
{
    lv_obj_t *o = ui_box(parent);
    lv_obj_set_size(o, w, h);
    ui_fill(o, UI_C_WHITE, bg_opa, radius);
    lv_obj_set_style_border_color(o, UI_C_WHITE, 0);
    lv_obj_set_style_border_opa(o, 0xF2, 0);
    lv_obj_set_style_border_width(o, 1, 0);
    ui_shadow(o, UI_C_SHADOW, 0x21, 29, 9);
    return o;
}

/* ---------------------------------------------------------------- buttons */

static lv_obj_t *btn_base(lv_obj_t *parent, int32_t w, int32_t h, int32_t radius)
{
    lv_obj_t *b = ui_row(parent, 8);
    lv_obj_set_size(b, w, h);
    lv_obj_set_flex_align(b, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_radius(b, radius, 0);
    lv_obj_add_flag(b, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(b, LV_OBJ_FLAG_OVERFLOW_VISIBLE);
    return b;
}

lv_obj_t *ui_btn_primary(lv_obj_t *parent, int32_t w, int32_t h, const char *text,
                         const void *icon_left, const void *icon_right)
{
    lv_obj_t *b = btn_base(parent, w, h, 14);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(b, UI_C_PRIMARY_TOP, 0);
    lv_obj_set_style_bg_grad_color(b, UI_C_PRIMARY_BOTTOM, 0);
    lv_obj_set_style_bg_grad_dir(b, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_bg_color(b, UI_C_PRIMARY_TOP_PR, LV_STATE_PRESSED);
    lv_obj_set_style_bg_grad_color(b, UI_C_PRIMARY_BOTTOM_PR, LV_STATE_PRESSED);
    lv_obj_set_style_opa(b, LV_OPA_50, LV_STATE_DISABLED);
    ui_shadow(b, UI_C_SHADOW, 0x36, 12, 4);

    if(icon_left) ui_image(b, icon_left);
    ui_label(b, text, &font_inter_bold_14, UI_C_WHITE, 0);
    if(icon_right) ui_image(b, icon_right);
    return b;
}

lv_obj_t *ui_btn_secondary(lv_obj_t *parent, int32_t w, int32_t h, const char *text,
                           const void *icon_left)
{
    lv_obj_t *b = btn_base(parent, w, h, 14);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(b, UI_C_SECONDARY_BG, 0);
    lv_obj_set_style_bg_color(b, UI_C_SECONDARY_PRESSED, LV_STATE_PRESSED);
    lv_obj_set_style_border_color(b, UI_C_SECONDARY_BORDER, 0);
    lv_obj_set_style_border_width(b, 1, 0);
    if(w == LV_SIZE_CONTENT) {
        lv_obj_set_style_pad_left(b, 16, 0);
        lv_obj_set_style_pad_right(b, 18, 0);
    }

    if(icon_left) ui_image(b, icon_left);
    if(text) ui_label(b, text, &font_inter_bold_14, UI_C_BRAND, 0);
    return b;
}

lv_obj_t *ui_btn_flat(lv_obj_t *parent, int32_t w, int32_t h, int32_t radius, lv_color_t bg,
                      const char *text, const lv_font_t *font, lv_color_t fg)
{
    lv_obj_t *b = btn_base(parent, w, h, radius);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(b, bg, 0);
    lv_obj_set_style_bg_color(b, lv_color_darken(bg, LV_OPA_10), LV_STATE_PRESSED);
    ui_label(b, text, font, fg, 0);
    return b;
}

lv_obj_t *ui_badge(lv_obj_t *parent, const char *text, lv_color_t bg, lv_color_t fg,
                   const void *icon)
{
    lv_obj_t *p = ui_row(parent, 6);
    ui_set_pad(p, 10, 5);
    ui_fill(p, bg, LV_OPA_COVER, 15);
    if(icon) ui_image(p, icon);
    ui_label(p, text, &font_inter_bold_12, fg, 0);
    return p;
}

lv_obj_t *ui_stock_badge(lv_obj_t *parent, int product)
{
    const ui_product_t *p = &ui_products[product];
    lv_color_t bg, fg;
    const void *dot;
    char text[32];
    if(p->stock <= 0) {
        bg = UI_C_ERROR_BG; fg = UI_C_ERROR_TEXT; dot = &img_dot_red_10;
        snprintf(text, sizeof(text), "Out of stock");
    }
    else if(p->stock <= UI_LOW_STOCK_AT) {
        bg = UI_C_WARN_BG; fg = UI_C_WARN_TEXT; dot = &img_dot_orange;
        snprintf(text, sizeof(text), "Only %d left", p->stock);
    }
    else {
        bg = UI_C_SUCCESS_BG; fg = UI_C_SUCCESS_TEXT; dot = &img_dot_green;
        snprintf(text, sizeof(text), "%d %s", p->stock, p->unit);
    }
    lv_obj_t *b = ui_row(parent, 4);
    lv_obj_set_style_pad_left(b, 9, 0);
    lv_obj_set_style_pad_right(b, 10, 0);
    lv_obj_set_style_pad_ver(b, 5, 0);
    ui_fill(b, bg, LV_OPA_COVER, 15);
    ui_image(b, dot);
    ui_label(b, text, &font_inter_bold_12, fg, 0);
    return b;
}

lv_obj_t *ui_logotype(lv_obj_t *parent, const lv_font_t *font, int32_t letter_space,
                      lv_color_t now_color)
{
    lv_obj_t *row = ui_row(parent, letter_space);
    ui_label(row, "Medi", font, UI_C_TEXT_PRIMARY, letter_space);
    ui_label(row, "Now", font, now_color, letter_space);
    return row;
}

/* ------------------------------------------------------------ navigation */

static void nav_cb(lv_event_t *e)
{
    ui_goto((ui_screen_id_t)(intptr_t)lv_event_get_user_data(e));
}

void ui_nav_on_click(lv_obj_t *obj, int screen_id)
{
    lv_obj_add_event_cb(obj, nav_cb, LV_EVENT_CLICKED, (void *)(intptr_t)screen_id);
}

static void go_home_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_reset_session();
    ui_goto(UI_SCREEN_START);
}

void ui_home_on_click(lv_obj_t *obj)
{
    lv_obj_add_event_cb(obj, go_home_cb, LV_EVENT_CLICKED, NULL);
}

/* ---------------------------------------------------------- kiosk chrome */

static lv_obj_t *s_cart_count;   /* header counter of the active screen */

static void cart_count_deleted(lv_event_t *e)
{
    if(lv_event_get_target(e) == s_cart_count) s_cart_count = NULL;
}

void ui_cart_badge_refresh(void)
{
    if(s_cart_count) lv_label_set_text_fmt(s_cart_count, "%d", ui_cart_total());
}

static void cart_button(lv_obj_t *parent)
{
    lv_obj_t *b = btn_base(parent, 125, 44, 12);
    lv_obj_set_style_pad_column(b, 7, 0);
    ui_fill(b, UI_C_CART_BTN_BG, LV_OPA_COVER, 12);
    lv_obj_set_style_bg_color(b, UI_C_SECONDARY_PRESSED, LV_STATE_PRESSED);
    lv_obj_set_style_border_color(b, UI_C_CART_BTN_BORDER, 0);
    lv_obj_set_style_border_width(b, 1, 0);
    ui_image(b, &img_cart);
    ui_label(b, "Cart", &font_inter_bold_14, UI_C_CART_TEXT, 0);

    lv_obj_t *pill = ui_box(b);
    lv_obj_set_height(pill, 25);
    lv_obj_set_style_min_width(pill, 29, 0);
    ui_set_pad(pill, 8, 0);
    ui_fill(pill, UI_C_CART_COUNT_BG, LV_OPA_COVER, 18);
    s_cart_count = ui_label(pill, "", &font_inter_bold_13, UI_C_WHITE, 0);
    lv_obj_center(s_cart_count);
    lv_obj_add_event_cb(s_cart_count, cart_count_deleted, LV_EVENT_DELETE, NULL);
    ui_cart_badge_refresh();

    ui_nav_on_click(b, UI_SCREEN_CART);
}

static void kiosk_header(lv_obj_t *scr, const char *step_text, uint32_t flags)
{
    lv_obj_t *h = ui_glass(scr, UI_CONTENT_W, 52, 0xC2, 18);
    lv_obj_set_flex_flow(h, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(h, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_hor(h, 12, 0);

    /* MediNow brand */
    lv_obj_t *brand = ui_row(h, 8);
    lv_obj_t *emblem = ui_box(brand);
    lv_obj_set_size(emblem, 32, 32);
    ui_fill(emblem, UI_C_EMBLEM_BG, LV_OPA_COVER, 10);
    lv_obj_center(ui_image(emblem, &img_plus_brand));
    ui_logotype(brand, &font_inter_bold_22, -1, UI_C_BRAND);

    /* Session indicator (kept centred on the header whatever the right side holds) */
    lv_obj_t *session = ui_row(h, 8);
    lv_obj_add_flag(session, LV_OBJ_FLAG_IGNORE_LAYOUT);
    lv_obj_align(session, LV_ALIGN_CENTER, 0, 0);
    ui_label(session, "BENEFICIARY MODE", &font_inter_bold_11, UI_C_TEXT_SECONDARY, 1);
    ui_label(session, step_text, &font_inter_bold_11, UI_C_BRAND, 1);

    /* System status and cart */
    lv_obj_t *right = ui_row(h, 10);
    if(flags & UI_CHROME_OFFLINE)
        ui_badge(right, "Network disconnected", UI_C_WARN_BG, UI_C_WARN_TEXT, &img_offline_small);
    else
        ui_badge(right, "System Ready", UI_C_SUCCESS_BG, UI_C_SUCCESS_TEXT, &img_check_small);
    if(flags & UI_CHROME_CART_BUTTON) cart_button(right);
}

static void kiosk_footer(lv_obj_t *scr, uint32_t flags)
{
    lv_obj_t *f = ui_glass(scr, UI_CONTENT_W, 45, 0xBF, 15);
    lv_obj_set_flex_flow(f, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(f, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_hor(f, 10, 0);

    lv_obj_t *note = ui_row(f, 7);
    ui_image(note, &img_info);
    ui_label(note, "Only health center–approved sealed packs or bottles are dispensed.",
             &font_inter_medium_12, UI_C_TEXT_SECONDARY, 0);

    if(flags & UI_CHROME_DISPENSING) {
        ui_badge(f, "Dispensing in progress", lv_color_hex(0xE7F3FF), UI_C_BRAND, &img_pack_small);
    }
    else {
        lv_obj_t *home = ui_btn_secondary(f, 90, 36, "Home", &img_home);
        ui_home_on_click(home);
    }
}

lv_obj_t *ui_kiosk_screen(const char *step_text, uint32_t flags, lv_obj_t **main_out,
                          lv_flex_align_t main_align)
{
    lv_obj_t *scr = lv_obj_create(NULL);
    lv_obj_remove_style_all(scr);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(scr, lv_color_hex(0xE4EEF8), 0);
    lv_obj_set_style_bg_image_src(scr, &img_background, 0);
    lv_obj_set_style_pad_hor(scr, 32, 0);
    lv_obj_set_style_pad_ver(scr, 20, 0);
    lv_obj_set_flex_flow(scr, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(scr, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    kiosk_header(scr, step_text, flags);

    lv_obj_t *main = ui_box(scr);
    if(flags & UI_CHROME_NO_FOOTER) lv_obj_set_size(main, UI_CONTENT_W, UI_SCREEN_H - 40 - 52);
    else                            lv_obj_set_size(main, UI_CONTENT_W, 445);
    lv_obj_set_flex_flow(main, LV_FLEX_FLOW_COLUMN);
    lv_flex_align_t cross = main_align == LV_FLEX_ALIGN_CENTER ? LV_FLEX_ALIGN_CENTER : LV_FLEX_ALIGN_START;
    lv_obj_set_flex_align(main, main_align, cross, cross);
    *main_out = main;

    if(!(flags & UI_CHROME_NO_FOOTER)) kiosk_footer(scr, flags);
    return scr;
}

/* -------------------------------------------------------- quantity value */

typedef struct {
    int *value;
    int max;
    void (*changed)(void *ctx);
    void *ctx;
} qty_bind_t;

void ui_qty_value_refresh(lv_obj_t *label)
{
    qty_bind_t *b = lv_obj_get_user_data(label);
    if(b) lv_label_set_text_fmt(label, "%d", *b->value);
}

static void qty_applied(void *ctx)
{
    lv_obj_t *label = ctx;
    qty_bind_t *b = lv_obj_get_user_data(label);
    ui_qty_value_refresh(label);
    if(b->changed) b->changed(b->ctx);
}

static void qty_open_cb(lv_event_t *e)
{
    lv_obj_t *label = lv_event_get_user_data(e);
    qty_bind_t *b = lv_obj_get_user_data(label);
    ui_keypad_open(b->value, b->max, qty_applied, label);
}

static void qty_free_cb(lv_event_t *e)
{
    lv_free(lv_event_get_user_data(e));
}

lv_obj_t *ui_qty_value(lv_obj_t *well, int *value, int max, const lv_font_t *font,
                       void (*changed)(void *ctx), void *ctx)
{
    qty_bind_t *b = lv_malloc(sizeof(*b));
    b->value = value;
    b->max = max;
    b->changed = changed;
    b->ctx = ctx;

    lv_obj_t *label = ui_label(well, "", font, UI_C_QTY_TEXT, 0);
    lv_obj_set_style_text_decor(label, LV_TEXT_DECOR_UNDERLINE, 0);
    lv_obj_center(label);
    lv_obj_set_user_data(label, b);
    lv_obj_add_event_cb(label, qty_free_cb, LV_EVENT_DELETE, b);
    ui_qty_value_refresh(label);

    lv_obj_add_flag(well, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(well, qty_open_cb, LV_EVENT_CLICKED, label);
    return label;
}

/* ================================================================ overlays */

static lv_obj_t *s_dialog;   /* backdrop of the open modal, if any */

static void dialog_deleted(lv_event_t *e)
{
    if(lv_event_get_target(e) == s_dialog) s_dialog = NULL;
}

void ui_dialog_close(void)
{
    if(!s_dialog) return;
    lv_obj_add_flag(s_dialog, LV_OBJ_FLAG_HIDDEN);
    lv_obj_delete_async(s_dialog);   /* usually called from a click inside the dialog */
    s_dialog = NULL;
}

static void dialog_close_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_dialog_close();
}

void ui_dialog_close_on_click(lv_obj_t *obj)
{
    lv_obj_add_event_cb(obj, dialog_close_cb, LV_EVENT_CLICKED, NULL);
}

lv_obj_t *ui_dialog_open(int32_t w, int32_t h, lv_color_t bg, lv_opa_t bg_opa, int32_t radius)
{
    ui_dialog_close();

    lv_obj_t *backdrop = ui_box(lv_layer_top());
    lv_obj_set_size(backdrop, UI_SCREEN_W, UI_SCREEN_H);
    ui_fill(backdrop, UI_C_BACKDROP, 0x73, 0);
    lv_obj_add_flag(backdrop, LV_OBJ_FLAG_CLICKABLE);   /* swallow taps on the screen below */
    lv_obj_add_event_cb(backdrop, dialog_deleted, LV_EVENT_DELETE, NULL);
    s_dialog = backdrop;

    lv_obj_t *panel = ui_box(backdrop);
    lv_obj_set_size(panel, w, h);
    ui_fill(panel, bg, bg_opa, radius);
    lv_obj_set_style_border_color(panel, UI_C_WHITE, 0);
    lv_obj_set_style_border_opa(panel, 0xF2, 0);
    lv_obj_set_style_border_width(panel, 1, 0);
    lv_obj_add_flag(panel, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_remove_flag(panel, LV_OBJ_FLAG_OVERFLOW_VISIBLE);
    ui_shadow(panel, lv_color_hex(0x23496F), 0x38, 36, 16);
    lv_obj_center(panel);
    return panel;
}

/* ------------------------------------------- keypad (Figma 79:9 / 79:42) */

static struct {
    int *value;
    int max;
    void (*applied)(void *ctx);
    void *ctx;
    char entry[4];
    lv_obj_t *display;
} s_kp;

static void kp_show(void)
{
    lv_label_set_text(s_kp.display, s_kp.entry[0] ? s_kp.entry : "0");
}

static void kp_key_cb(lv_event_t *e)
{
    const char *key = lv_event_get_user_data(e);
    size_t len = strlen(s_kp.entry);
    if(key[0] == 'C') {
        s_kp.entry[0] = 0;
    }
    else {
        for(const char *k = key; *k; k++) {
            if(len == 0 && *k == '0') continue;          /* no leading zeros */
            if(len < 2) { s_kp.entry[len++] = *k; s_kp.entry[len] = 0; }
        }
    }
    kp_show();
}

static void kp_apply_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    int v = atoi(s_kp.entry);
    if(v >= 1) {
        if(v > s_kp.max) v = s_kp.max;
        *s_kp.value = v;
        if(s_kp.applied) s_kp.applied(s_kp.ctx);
    }
    ui_dialog_close();
}

void ui_keypad_open(int *value, int max, void (*applied)(void *ctx), void *ctx)
{
    s_kp.value = value;
    s_kp.max = max < 1 ? 1 : (max > UI_QTY_MAX ? UI_QTY_MAX : max);
    s_kp.applied = applied;
    s_kp.ctx = ctx;
    s_kp.entry[0] = 0;

    lv_obj_t *p = ui_dialog_open(370, 390, lv_color_hex(0xF9FCFF), LV_OPA_COVER, 24);

    lv_obj_t *t = ui_label(p, "Enter quantity", &font_inter_bold_24, UI_C_TEXT_PRIMARY, 0);
    lv_obj_set_pos(t, 24, 22);
    t = ui_label(p, "Type how many you need.", &font_inter_regular_14, lv_color_hex(0x4E6379), 0);
    lv_obj_set_pos(t, 24, 55);

    lv_obj_t *x = ui_btn_flat(p, 32, 32, 8, UI_C_KEY_BG, "×", &font_inter_semibold_14, UI_C_KEY_TEXT);
    lv_obj_set_pos(x, 314, 22);
    ui_dialog_close_on_click(x);

    lv_obj_t *disp = ui_box(p);
    lv_obj_set_size(disp, 322, 44);
    lv_obj_set_pos(disp, 24, 84);
    ui_fill(disp, lv_color_hex(0xEAF4FF), LV_OPA_COVER, 9);
    s_kp.display = ui_label(disp, "", &font_inter_semibold_22, lv_color_hex(0x203046), 0);
    lv_obj_align(s_kp.display, LV_ALIGN_LEFT_MID, 14, 0);
    kp_show();

    static const char *keys[] = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "Clear", "0", "00" };
    for(int i = 0; i < 12; i++) {
        lv_obj_t *k = ui_btn_flat(p, 102, 40, 8, UI_C_KEY_BG, keys[i], &font_inter_semibold_14, UI_C_KEY_TEXT);
        lv_obj_set_pos(k, 24 + (i % 3) * 110, 143 + (i / 3) * 47);
        lv_obj_add_event_cb(k, kp_key_cb, LV_EVENT_CLICKED, (void *)keys[i]);
    }

    lv_obj_t *apply = ui_btn_flat(p, 322, 34, 8, UI_C_DIALOG_BLUE, "Apply quantity",
                                  &font_inter_semibold_14, UI_C_WHITE);
    lv_obj_set_pos(apply, 24, 337);
    lv_obj_add_event_cb(apply, kp_apply_cb, LV_EVENT_CLICKED, NULL);
}

/* ------------------------------------------------------- help (113:14) */

static void help_step(lv_obj_t *parent, const char *num, const char *title, const char *body)
{
    lv_obj_t *row = ui_row(parent, 12);
    lv_obj_set_width(row, LV_PCT(100));
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);

    lv_obj_t *n = ui_box(row);
    lv_obj_set_size(n, 28, 28);
    ui_fill(n, UI_C_DIALOG_BLUE, LV_OPA_COVER, 14);
    lv_obj_center(ui_label(n, num, &font_inter_bold_13, UI_C_WHITE, 0));

    lv_obj_t *copy = ui_col_start(row, 2);
    lv_obj_set_flex_grow(copy, 1);
    ui_label(copy, title, &font_inter_semibold_15, UI_C_TEXT_PRIMARY, 0);
    lv_obj_t *b = ui_label(copy, body, &font_inter_medium_13, UI_C_DIALOG_MUTED, 0);
    lv_obj_set_width(b, LV_PCT(100));
}

static void legend_item(lv_obj_t *parent, const void *dot, const char *text)
{
    lv_obj_t *r = ui_row(parent, 6);
    ui_image(r, dot);
    ui_label(r, text, &font_inter_medium_13, UI_C_TEXT_PRIMARY, 0);
}

void ui_help_open(void)
{
    lv_obj_t *p = ui_dialog_open(460, LV_SIZE_CONTENT, UI_C_WHITE, 0xF5, 28);
    lv_obj_set_flex_flow(p, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(p, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_set_style_pad_row(p, 16, 0);
    ui_set_pad(p, 28, 24);
    ui_shadow(p, UI_C_SHADOW, 0x21, 29, 9);

    /* Header */
    lv_obj_t *head = ui_row(p, 12);
    lv_obj_set_width(head, LV_PCT(100));
    lv_obj_t *icon = ui_box(head);
    lv_obj_set_size(icon, 40, 40);
    ui_fill(icon, UI_C_DIALOG_TINT, LV_OPA_COVER, 12);
    lv_obj_center(ui_image(icon, &img_info_title));
    lv_obj_t *title = ui_label(head, "How to use MediNow", &font_inter_bold_22, UI_C_TEXT_PRIMARY, 0);
    lv_obj_set_flex_grow(title, 1);
    lv_obj_t *x = ui_btn_flat(head, 44, 44, 12, UI_C_DIALOG_TINT, "×", &font_inter_semibold_22,
                              UI_C_DIALOG_BLUE);
    ui_dialog_close_on_click(x);

    /* Steps */
    lv_obj_t *steps = ui_col_start(p, 12);
    lv_obj_set_width(steps, LV_PCT(100));
    help_step(steps, "1", "Choose a quantity",
              "Tap − or + on a medicine card, or tap the number to type it.");
    help_step(steps, "2", "Add to cart", "Tap Add to Cart. A message confirms each item you add.");
    help_step(steps, "3", "Review and confirm",
              "Open Cart to change quantities, then proceed to confirmation.");

    /* Stock indicator legend */
    lv_obj_t *legend = ui_col_start(p, 8);
    ui_label(legend, "STOCK INDICATORS", &font_inter_bold_11, UI_C_DIALOG_BLUE, 0);
    lv_obj_t *items = ui_row(legend, 18);
    legend_item(items, &img_dot_green_10, "In stock");
    legend_item(items, &img_dot_orange_10, "Low stock");
    legend_item(items, &img_dot_red_10, "Out of stock");

    /* Eligibility note */
    lv_obj_t *note = ui_row(p, 10);
    lv_obj_set_width(note, LV_PCT(100));
    ui_set_pad(note, 14, 12);
    ui_fill(note, UI_C_DIALOG_TINT, LV_OPA_COVER, 14);
    ui_image(note, &img_info);
    lv_obj_t *nt = ui_label(note, "Only health center–approved sealed packs or bottles are dispensed.",
                            &font_inter_medium_13, UI_C_TEXT_PRIMARY, 0);
    lv_obj_set_flex_grow(nt, 1);

    lv_obj_t *ok = ui_btn_flat(p, LV_PCT(100), 48, 14, UI_C_DIALOG_BLUE, "GOT IT",
                               &font_inter_bold_15, UI_C_WHITE);
    ui_dialog_close_on_click(ok);
}

/* --------------------------------------------- insufficient stock (35:51) */

static void choose_another_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_goto(UI_SCREEN_DASHBOARD);   /* also closes the dialog */
}

void ui_insufficient_open(int product)
{
    const ui_product_t *pr = &ui_products[product];
    lv_obj_t *p = ui_dialog_open(510, 330, UI_C_WHITE, 0xF5, 29);
    lv_obj_set_flex_flow(p, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(p, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(p, 13, 0);
    ui_shadow(p, UI_C_SHADOW, 0x21, 29, 9);

    lv_obj_t *icon = ui_box(p);
    lv_obj_set_size(icon, 55, 55);
    ui_fill(icon, UI_C_WARN_BG, LV_OPA_COVER, 17);
    lv_obj_center(ui_image(icon, &img_warn_orange));

    ui_label(p, "Insufficient stock", &font_inter_bold_28, UI_C_TEXT_PRIMARY, -1);
    ui_label(p, "Check the message below and adjust your request.", &font_inter_medium_15,
             UI_C_TEXT_SECONDARY, 0);

    lv_obj_t *msg = ui_box(p);
    ui_set_pad(msg, 14, 7);
    ui_fill(msg, lv_color_hex(0xEFF6FD), LV_OPA_COVER, 12);
    int room = ui_cart_room(product);
    lv_obj_t *t;
    if(room > 0)
        t = ui_labelf(msg, &font_inter_bold_14, lv_color_hex(0x7F4407), "Only %d more %s of %s available.",
                      room, pr->unit, pr->name);
    else
        t = ui_label(msg, "Not enough stock for this request.", &font_inter_bold_14,
                     lv_color_hex(0x7F4407), 0);
    lv_obj_set_width(t, 360);
    lv_obj_set_style_text_align(t, LV_TEXT_ALIGN_CENTER, 0);

    lv_obj_t *actions = ui_row(p, 8);
    lv_obj_t *other = ui_btn_secondary(actions, 150, 48, "Choose another", &img_left);
    lv_obj_add_event_cb(other, choose_another_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *adjust = ui_btn_primary(actions, 185, 48, "ADJUST QUANTITY", NULL, NULL);
    ui_dialog_close_on_click(adjust);
}

/* ---------------------------------------------- added-to-cart toast (113:71) */

static lv_obj_t *s_toast;

static void toast_deleted(lv_event_t *e)
{
    if(lv_event_get_target(e) == s_toast) s_toast = NULL;
}

static void toast_opa_cb(void *obj, int32_t v) { lv_obj_set_style_opa(obj, (lv_opa_t)v, 0); }

static void toast_done_cb(lv_anim_t *a) { lv_obj_delete(a->var); }

void ui_toast_close(void)
{
    if(s_toast) lv_obj_delete(s_toast);
}

void ui_toast_added(int product, int qty)
{
    ui_toast_close();

    lv_obj_t *t = ui_glass(lv_layer_top(), 400, LV_SIZE_CONTENT, 0xF5, 20);
    s_toast = t;
    lv_obj_add_event_cb(t, toast_deleted, LV_EVENT_DELETE, NULL);
    lv_obj_set_pos(t, 312, 84);
    lv_obj_set_flex_flow(t, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(t, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(t, 12, 0);
    lv_obj_set_style_pad_left(t, 14, 0);
    lv_obj_set_style_pad_right(t, 20, 0);
    lv_obj_set_style_pad_ver(t, 12, 0);

    lv_obj_t *ok = ui_box(t);
    lv_obj_set_size(ok, 36, 36);
    ui_fill(ok, lv_color_hex(0xDBF5E8), LV_OPA_COVER, 18);
    lv_obj_center(ui_label(ok, "✓", &font_inter_bold_17, lv_color_hex(0x1C9E61), 0));

    lv_obj_t *copy = ui_col_start(t, 2);
    lv_obj_set_flex_grow(copy, 1);
    ui_labelf(copy, &font_inter_bold_15, UI_C_TEXT_PRIMARY, "Added %s to your cart",
              ui_products[product].name);
    lv_obj_t *line = ui_row(copy, 4);
    ui_label(line, "Quantity:", &font_inter_medium_13, UI_C_DIALOG_MUTED, 0);
    ui_labelf(line, &font_inter_bold_13, UI_C_TEXT_PRIMARY, "%d", qty);
    ui_label(line, "· Tap Cart to review", &font_inter_medium_13, UI_C_DIALOG_MUTED, 0);

    /* Visible for 2.2 s, then fade out */
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, t);
    lv_anim_set_exec_cb(&a, toast_opa_cb);
    lv_anim_set_values(&a, LV_OPA_COVER, LV_OPA_TRANSP);
    lv_anim_set_delay(&a, 2200);
    lv_anim_set_duration(&a, 300);
    lv_anim_set_completed_cb(&a, toast_done_cb);
    lv_anim_start(&a);
}

void ui_add_to_cart(int product, int qty)
{
    if(ui_cart_add(product, qty)) {
        ui_cart_badge_refresh();
        ui_toast_added(product, qty);
    }
    else {
        ui_insufficient_open(product);
    }
}

/* ================================================ cart / review panel */

static lv_obj_t *s_total_value;

static void total_deleted(lv_event_t *e)
{
    if(lv_event_get_target(e) == s_total_value) s_total_value = NULL;
}

void ui_request_total_refresh(void)
{
    if(s_total_value) lv_label_set_text_fmt(s_total_value, "%d", ui_cart_total());
}

lv_obj_t *ui_request_panel(lv_obj_t *main, const char *title, const char *subtitle, int32_t list_h,
                           lv_obj_t **list, lv_obj_t **nav)
{
    lv_obj_t *panel = ui_glass(main, 840, 431, 0xD1, 28);
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(panel, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    ui_set_pad(panel, 22, 18);

    /* Request header */
    lv_obj_t *head = ui_row(panel, 0);
    lv_obj_set_size(head, 794, 54);
    lv_obj_set_flex_align(head, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_t *heading = ui_col_start(head, 3);
    ui_label(heading, title, &font_inter_bold_27, UI_C_HEADING, 0);
    ui_label(heading, subtitle, &font_inter_medium_14, UI_C_SUBHEADING, 0);

    lv_obj_t *pill = ui_row(head, 6);
    lv_obj_set_size(pill, 140, 42);
    lv_obj_set_flex_align(pill, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    ui_fill(pill, UI_C_CART_BTN_BG, LV_OPA_COVER, 12);
    s_total_value = ui_label(pill, "", &font_inter_bold_18, UI_C_CART_TEXT, 0);
    lv_obj_add_event_cb(s_total_value, total_deleted, LV_EVENT_DELETE, NULL);
    ui_label(pill, "total items", &font_inter_bold_14, UI_C_CART_TEXT, 0);
    ui_request_total_refresh();

    /* Selected medicines */
    *list = ui_col_start(panel, 4);
    lv_obj_set_size(*list, 794, list_h);

    /* Buttons */
    *nav = ui_row(panel, 0);
    lv_obj_set_size(*nav, 794, 49);
    lv_obj_set_flex_align(*nav, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    return panel;
}

void ui_cart_empty_message(lv_obj_t *list)
{
    lv_obj_t *box = ui_col(list, 9);
    lv_obj_set_size(box, 794, 178);
    lv_obj_set_flex_align(box, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    ui_fill(box, UI_C_EMPTY_BG, LV_OPA_COVER, 15);
    ui_label(box, "Your cart is empty", &font_inter_bold_22, UI_C_ROW_TITLE, 0);
    ui_label(box, "Continue browsing to add an approved medicine.", &font_inter_medium_15,
             UI_C_EMPTY_TEXT, 0);
}

static lv_obj_t *list_line(lv_obj_t *list, int32_t h)
{
    lv_obj_t *r = ui_row(list, 12);
    lv_obj_set_size(r, 794, h);
    ui_set_pad(r, 12, 0);
    return r;
}

void ui_list_headers(lv_obj_t *list, const char *const *titles, const int32_t *widths, int n)
{
    lv_obj_t *r = list_line(list, 14);
    for(int i = 0; i < n; i++) {
        lv_obj_t *l = ui_label(r, titles[i], &font_inter_bold_11, UI_C_COLUMN_HEAD, 0);
        lv_obj_set_width(l, widths[i]);
    }
}

lv_obj_t *ui_list_row(lv_obj_t *list, int32_t h)
{
    lv_obj_t *r = list_line(list, h);
    ui_fill(r, UI_C_ROW_BG, LV_OPA_COVER, 10);
    return r;
}

void ui_list_name_cell(lv_obj_t *row, int32_t w, int product)
{
    lv_obj_t *c = ui_col_start(row, 2);
    lv_obj_set_width(c, w);
    ui_label(c, ui_products[product].name, &font_inter_bold_16, UI_C_ROW_TITLE, 0);
    ui_label(c, ui_products[product].category, &font_inter_medium_12, UI_C_ROW_TEXT, 0);
}

void ui_list_stock_cell(lv_obj_t *row, int32_t w, int product)
{
    lv_obj_t *c = ui_row(row, 5);
    lv_obj_set_width(c, w);
    ui_labelf(c, &font_inter_bold_15, UI_C_ROW_TITLE, "%d", ui_products[product].stock);
    ui_label(c, ui_products[product].unit, &font_inter_medium_13, UI_C_ROW_TEXT, 0);
}

/* ------------------------------------------------------------- receipt */

static lv_obj_t *receipt_field(lv_obj_t *parent, const char *title)
{
    lv_obj_t *col = ui_col_start(parent, 4);
    ui_label(col, title, &font_inter_bold_10, UI_C_TEXT_SECONDARY, 1);
    return ui_row(col, 5);
}

void ui_receipt(lv_obj_t *parent)
{
    int total = 0, lines = 0, first = 0;
    for(int i = 0; i < ui_product_count; i++) {
        if(!ui_state.dispensed[i]) continue;
        if(!lines) first = i;
        total += ui_state.dispensed[i];
        lines++;
    }

    lv_obj_t *receipt = ui_row(parent, 0);
    lv_obj_set_size(receipt, 600, 70);
    lv_obj_set_flex_align(receipt, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    ui_set_pad(receipt, 16, 8);
    ui_fill(receipt, UI_C_RECEIPT_BG, LV_OPA_COVER, 15);

    lv_obj_t *req = receipt_field(receipt, "REQUEST");
    if(lines == 1) ui_label(req, ui_products[first].name, &font_inter_bold_17, UI_C_TEXT_PRIMARY, 0);
    else           ui_labelf(req, &font_inter_bold_17, UI_C_TEXT_PRIMARY, "%d medicines", lines);

    lv_obj_t *qty = receipt_field(receipt, "QUANTITY");
    ui_labelf(qty, &font_inter_bold_17, UI_C_TEXT_PRIMARY, "%d", total);
    ui_label(qty, total == 1 ? "item" : "items", &font_inter_medium_13, UI_C_TEXT_SECONDARY, 0);

    ui_labelf(receipt_field(receipt, "TRANSACTION"), &font_inter_bold_17, UI_C_TEXT_PRIMARY,
              "MN-%04d", ui_state.last_txn);

    /* Dispensed medicine breakdown */
    lv_obj_t *chips = ui_row(parent, 6);
    lv_obj_set_size(chips, 600, 38);
    lv_obj_set_flex_align(chips, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    for(int i = 0; i < ui_product_count; i++) {
        if(!ui_state.dispensed[i]) continue;
        lv_obj_t *c = ui_row(chips, 5);
        lv_obj_set_height(c, 30);
        ui_set_pad(c, 9, 0);
        ui_fill(c, UI_C_CHIP_BG, LV_OPA_COVER, 9);
        ui_label(c, ui_products[i].name, &font_inter_bold_12, UI_C_CHIP_TEXT, 0);
        ui_label(c, "×", &font_inter_medium_12, UI_C_CHIP_TEXT, 0);
        ui_labelf(c, &font_inter_bold_12, UI_C_CHIP_TEXT, "%d", ui_state.dispensed[i]);
    }
}
