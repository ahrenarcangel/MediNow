/* Figma: "MediNow · Start Page" (24:8) */
#include "../ui.h"
#include "../ui_widgets.h"

static void start_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_reset_session();
    ui_goto(UI_SCREEN_DASHBOARD);
}

static void admin_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_on_admin_access();
}

static lv_obj_t *divider(lv_obj_t *parent)
{
    lv_obj_t *d = ui_box(parent);
    lv_obj_set_size(d, 1, 16);
    lv_obj_set_style_bg_opa(d, 0x33, 0);
    lv_obj_set_style_bg_color(d, UI_C_DIVIDER, 0);
    return d;
}

static void status_item(lv_obj_t *parent, const void *icon, const char *text)
{
    lv_obj_t *row = ui_row(parent, 7);
    ui_image(row, icon);
    ui_label(row, text, &font_inter_medium_14, UI_C_TEXT_MUTED_START, 0);
}

lv_obj_t *ui_screen_start_create(void)
{
    lv_obj_t *scr = lv_obj_create(NULL);
    lv_obj_remove_style_all(scr);
    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);
    lv_obj_set_style_bg_opa(scr, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_image_src(scr, &img_background, 0);
    lv_obj_set_style_pad_top(scr, 58, 0);
    lv_obj_set_style_pad_bottom(scr, 28, 0);
    lv_obj_set_style_pad_hor(scr, 40, 0);
    lv_obj_set_flex_flow(scr, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(scr, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    /* ---- Welcome panel ---- */
    lv_obj_t *panel = ui_glass(scr, 590, 418, 0x87, 42);
    lv_obj_set_style_border_opa(panel, 0xD9, 0);
    ui_shadow(panel, UI_C_SHADOW_START, 0x24, 38, 14);
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(panel, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(panel, 24, 0);

    lv_obj_t *identity = ui_col(panel, 13);

    lv_obj_t *emblem = ui_box(identity);
    lv_obj_set_size(emblem, 68, 68);
    lv_obj_set_style_radius(emblem, 21, 0);
    lv_obj_set_style_bg_opa(emblem, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(emblem, UI_C_WHITE, 0);
    lv_obj_set_style_bg_grad_color(emblem, UI_C_EMBLEM_BG, 0);
    lv_obj_set_style_bg_grad_dir(emblem, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_border_color(emblem, UI_C_WHITE, 0);
    lv_obj_set_style_border_opa(emblem, 0xE6, 0);
    lv_obj_set_style_border_width(emblem, 1, 0);
    ui_shadow(emblem, lv_color_hex(0x0C63C3), 0x29, 18, 6);
    lv_obj_center(ui_image(emblem, &img_healthcare_cross));

    lv_obj_t *copy = ui_col(identity, 0);
    /* Figma line heights: logo 90, tagline 38, subtitle 27. The 82 px font is a
     * "MediNow"-only subset, so give each line its Figma height explicitly. */
    lv_obj_t *logo = ui_logotype(copy, &font_inter_bold_82, -5, UI_C_BRAND_START);
    lv_obj_set_height(logo, 90);
    lv_obj_t *tag = ui_label(copy, "Your Health, Within Reach.", &font_inter_semibold_24, UI_C_TEXT_PRIMARY, 0);
    lv_obj_set_style_margin_ver(tag, 4, 0);
    lv_obj_t *sub = ui_label(copy, "Accessible essential medicines, anytime.", &font_inter_regular_17,
                             UI_C_TEXT_MUTED_START, 0);
    lv_obj_set_style_margin_ver(sub, 3, 0);

    lv_obj_t *start = ui_row(panel, 14);
    lv_obj_set_size(start, 250, 64);
    lv_obj_set_flex_align(start, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_add_flag(start, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_radius(start, 20, 0);
    lv_obj_set_style_bg_opa(start, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(start, UI_C_START_TOP, 0);
    lv_obj_set_style_bg_grad_color(start, UI_C_START_BOTTOM, 0);
    lv_obj_set_style_bg_grad_dir(start, LV_GRAD_DIR_VER, 0);
    lv_obj_set_style_bg_color(start, UI_C_PRIMARY_TOP_PR, LV_STATE_PRESSED);
    lv_obj_set_style_bg_grad_color(start, UI_C_PRIMARY_BOTTOM_PR, LV_STATE_PRESSED);
    lv_obj_set_style_border_color(start, UI_C_WHITE, 0);
    lv_obj_set_style_border_opa(start, 0x52, 0);
    lv_obj_set_style_border_width(start, 1, 0);
    ui_shadow(start, lv_color_hex(0x0A60B7), 0x45, 22, 8);
    ui_label(start, "START", &font_inter_bold_20, UI_C_WHITE, 2);
    ui_image(start, &img_continue_arrow);
    lv_obj_add_event_cb(start, start_cb, LV_EVENT_CLICKED, NULL);

    /* ---- System footer ---- */
    lv_obj_t *footer = ui_glass(scr, 944, 56, 0xAD, 22);
    lv_obj_set_style_border_opa(footer, 0xD9, 0);
    ui_shadow(footer, UI_C_SHADOW_START, 0x24, 38, 14);
    lv_obj_set_flex_flow(footer, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(footer, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_left(footer, 21, 0);
    lv_obj_set_style_pad_right(footer, 5, 0);

    lv_obj_t *health = ui_row(footer, 17);

    lv_obj_t *ready = ui_row(health, 9);
    lv_obj_t *dot_slot = ui_box(ready);          /* 9 px dot, glow spills 3 px outside */
    lv_obj_set_size(dot_slot, 9, 9);
    lv_obj_set_pos(ui_image(dot_slot, &img_ready_signal), -3, -3);
    ui_label(ready, "System Ready", &font_inter_semibold_14, UI_C_READY_TEXT, 0);

    divider(health);
    status_item(health, &img_wifi, "Wi-Fi Connected");
    divider(health);
    status_item(health, &img_db, "Inventory System Online");

    lv_obj_t *admin = ui_row(footer, 8);
    lv_obj_set_size(admin, 161, 46);
    lv_obj_set_flex_align(admin, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_add_flag(admin, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_set_style_radius(admin, 17, 0);
    lv_obj_set_style_bg_opa(admin, 0xD6, 0);
    lv_obj_set_style_bg_color(admin, UI_C_RECEIPT_BG, 0);
    lv_obj_set_style_bg_color(admin, UI_C_SECONDARY_PRESSED, LV_STATE_PRESSED);
    ui_image(admin, &img_lock);
    ui_label(admin, "Admin Access", &font_inter_semibold_14, UI_C_ADMIN_TEXT, 0);
    ui_image(admin, &img_chevron);
    lv_obj_add_event_cb(admin, admin_cb, LV_EVENT_CLICKED, NULL);

    return scr;
}
