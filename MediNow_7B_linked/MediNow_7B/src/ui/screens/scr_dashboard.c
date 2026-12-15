/* Figma: "Beneficiary Dashboard" (24:15) */
#include "../ui.h"
#include "../ui_widgets.h"

static void open_product_cb(lv_event_t *e)
{
    ui_state.product = (int)(intptr_t)lv_event_get_user_data(e);
    ui_goto(UI_SCREEN_PRODUCT);
}

static void add_cb(lv_event_t *e)
{
    int idx = (int)(intptr_t)lv_event_get_user_data(e);
    ui_add_to_cart(idx, ui_state.pick[idx]);
}

static void step_cb(lv_event_t *e)
{
    lv_obj_t *label = lv_event_get_user_data(e);
    lv_obj_t *btn = lv_event_get_current_target(e);
    int idx = (int)(intptr_t)lv_obj_get_user_data(lv_obj_get_parent(btn));
    int delta = (int)(intptr_t)lv_obj_get_user_data(btn);
    int max = ui_products[idx].stock < 1 ? 1 : ui_products[idx].stock;
    int q = ui_state.pick[idx] + delta;
    if(q < 1) q = 1;
    if(q > max) q = max;
    ui_state.pick[idx] = q;
    ui_qty_value_refresh(label);
}

/* − [n] + row used on the cards: 48 px buttons, flexible white well */
static void card_stepper(lv_obj_t *parent, int idx)
{
    lv_obj_t *row = ui_row(parent, 8);
    lv_obj_set_width(row, LV_PCT(100));
    lv_obj_set_user_data(row, (void *)(intptr_t)idx);

    lv_obj_t *dec = ui_btn_secondary(row, 48, 48, NULL, &img_minus);

    lv_obj_t *well = ui_box(row);
    lv_obj_set_height(well, 48);
    lv_obj_set_flex_grow(well, 1);
    ui_fill(well, UI_C_WHITE, LV_OPA_COVER, 12);
    lv_obj_set_style_border_color(well, UI_C_QTY_BORDER, 0);
    lv_obj_set_style_border_width(well, 1, 0);
    int max = ui_products[idx].stock < 1 ? 1 : ui_products[idx].stock;
    lv_obj_t *value = ui_qty_value(well, &ui_state.pick[idx], max, &font_inter_bold_20, NULL, NULL);

    lv_obj_t *inc = ui_btn_secondary(row, 48, 48, NULL, &img_plus);

    lv_obj_set_user_data(dec, (void *)(intptr_t)-1);
    lv_obj_set_user_data(inc, (void *)(intptr_t)1);
    lv_obj_add_event_cb(dec, step_cb, LV_EVENT_CLICKED, value);
    lv_obj_add_event_cb(inc, step_cb, LV_EVENT_CLICKED, value);
}

static void product_card(lv_obj_t *parent, int idx, int32_t h)
{
    const ui_product_t *p = &ui_products[idx];

    lv_obj_t *card = ui_glass(parent, 228, h, 0xD9, 23);
    lv_obj_set_flex_flow(card, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(card, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_set_style_pad_all(card, 13, 0);
    lv_obj_set_style_pad_row(card, 9, 0);

    /* Illustration tile (opens the product page) with the stock pill */
    lv_obj_t *art = ui_row(card, 0);
    lv_obj_set_size(art, 202, 150);
    lv_obj_set_flex_align(art, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_right(art, 9, 0);
    ui_fill(art, p->tint, 0xB3, 15);
    lv_obj_remove_flag(art, LV_OBJ_FLAG_OVERFLOW_VISIBLE);
    lv_obj_add_flag(art, LV_OBJ_FLAG_CLICKABLE);
    lv_obj_add_event_cb(art, open_product_cb, LV_EVENT_CLICKED, (void *)(intptr_t)idx);

    lv_obj_t *illus = ui_box(art);
    lv_obj_set_size(illus, 101, 150);
    lv_obj_remove_flag(illus, LV_OBJ_FLAG_OVERFLOW_VISIBLE);
    lv_obj_center(ui_image(illus, p->art_small));
    ui_stock_badge(art, idx);

    /* Product information */
    lv_obj_t *info = ui_col_start(card, 4);
    lv_obj_set_flex_grow(info, 1);
    ui_label(info, ui_upper(p->category), &font_inter_bold_9, UI_C_BRAND, 1);
    ui_label(info, p->name, &font_inter_bold_21, UI_C_TEXT_PRIMARY, 0);
    ui_label(info, p->package, &font_inter_medium_12, UI_C_TEXT_SECONDARY, 0);

    /* Request controls */
    lv_obj_t *controls = ui_col_start(card, 8);
    lv_obj_set_width(controls, LV_PCT(100));
    card_stepper(controls, idx);
    lv_obj_t *btn = ui_btn_primary(controls, LV_PCT(100), 47, "ADD TO CART", NULL, &img_right);
    lv_obj_add_event_cb(btn, add_cb, LV_EVENT_CLICKED, (void *)(intptr_t)idx);
}

static void help_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_help_open();
}

lv_obj_t *ui_screen_dashboard_create(void)
{
    lv_obj_t *main;
    lv_obj_t *scr = ui_kiosk_screen("/  01 / SELECT", UI_CHROME_CART_BUTTON | UI_CHROME_NO_FOOTER,
                                    &main, LV_FLEX_ALIGN_START);

    /* ---- Welcome, help and home ---- */
    lv_obj_t *top = ui_row(main, 0);
    lv_obj_set_size(top, UI_CONTENT_W, 83);
    lv_obj_set_flex_align(top, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *welcome = ui_col_start(top, 3);
    ui_label(welcome, "Welcome to MediNow", &font_inter_bold_38, UI_C_TEXT_PRIMARY, -1);
    ui_label(welcome, "Select approved medicines and add them to your cart.", &font_inter_medium_17,
             UI_C_TEXT_SECONDARY, 0);

    lv_obj_t *actions = ui_row(top, 10);
    lv_obj_t *help = ui_btn_secondary(actions, LV_SIZE_CONTENT, 48, "Help", &img_info_brand);
    lv_obj_add_event_cb(help, help_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *home = ui_btn_secondary(actions, LV_SIZE_CONTENT, 48, "Home", &img_home);
    ui_home_on_click(home);

    /* ---- Available medicine catalog ---- */
    lv_obj_t *catalog = ui_col_start(main, 9);
    lv_obj_t *heading = ui_row(catalog, 0);
    lv_obj_set_size(heading, UI_CONTENT_W, 25);
    lv_obj_set_flex_align(heading, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    ui_label(heading, "REGISTERED INVENTORY", &font_inter_bold_11, UI_C_BRAND, 2);
    ui_label(heading, "Health center–approved items only", &font_inter_semibold_13, UI_C_CART_TEXT, 0);

    /* main is 508 px tall: 83 (welcome) + 25 (heading) + 9 (gap) leaves 391 for the cards */
    lv_obj_t *cards = ui_row(catalog, 16);
    for(int i = 0; i < ui_product_count; i++) product_card(cards, i, 391);

    return scr;
}
