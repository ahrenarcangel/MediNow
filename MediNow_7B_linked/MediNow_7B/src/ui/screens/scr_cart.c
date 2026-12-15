/* Figma: "Beneficiary · Cart" (62:640) */
#include "../ui.h"
#include "../ui_widgets.h"

static const int32_t col_w[] = { 328, 154, 142, 82 };
static const char *const col_title[] = { "MEDICINE", "AVAILABLE STOCK", "QUANTITY", " " };

static lv_obj_t *s_list;      /* selected medicines column */
static lv_obj_t *s_proceed;   /* hidden while the cart is empty */

static void cart_fill(void);

static void rebuild_async(void *unused)
{
    LV_UNUSED(unused);
    if(s_list) cart_fill();
}

static void list_deleted(lv_event_t *e)
{
    LV_UNUSED(e);
    s_list = NULL;
    s_proceed = NULL;
}

static void qty_changed(void *ctx)
{
    LV_UNUSED(ctx);
    ui_request_total_refresh();
}

static void step_cb(lv_event_t *e)
{
    lv_obj_t *label = lv_event_get_user_data(e);
    lv_obj_t *btn = lv_event_get_current_target(e);
    int idx = (int)(intptr_t)lv_obj_get_user_data(lv_obj_get_parent(btn));
    int delta = (int)(intptr_t)lv_obj_get_user_data(btn);
    int q = ui_state.cart[idx] + delta;
    if(q < 1) q = 1;
    if(q > ui_products[idx].stock) q = ui_products[idx].stock;
    ui_state.cart[idx] = q;
    ui_qty_value_refresh(label);
    ui_request_total_refresh();
}

static void remove_cb(lv_event_t *e)
{
    ui_state.cart[(int)(intptr_t)lv_event_get_user_data(e)] = 0;
    ui_request_total_refresh();
    lv_async_call(rebuild_async, NULL);   /* the row holding this button is rebuilt */
}

static lv_obj_t *small_key(lv_obj_t *parent, const char *text, int delta)
{
    lv_obj_t *b = ui_btn_flat(parent, 44, 44, 12, UI_C_SECONDARY_BG, text, &font_inter_bold_14, UI_C_CART_TEXT);
    lv_obj_set_style_border_color(b, lv_color_hex(0xD3E8FC), 0);
    lv_obj_set_style_border_width(b, 1, 0);
    lv_obj_set_user_data(b, (void *)(intptr_t)delta);
    return b;
}

static void cart_row(lv_obj_t *list, int idx)
{
    lv_obj_t *row = ui_list_row(list, 56);
    ui_list_name_cell(row, col_w[0], idx);
    ui_list_stock_cell(row, col_w[1], idx);

    lv_obj_t *qty = ui_row(row, 6);
    lv_obj_set_size(qty, col_w[2], 44);
    lv_obj_set_user_data(qty, (void *)(intptr_t)idx);
    lv_obj_t *dec = small_key(qty, "−", -1);
    lv_obj_t *well = ui_box(qty);
    lv_obj_set_size(well, 42, 40);
    ui_fill(well, UI_C_WHITE, LV_OPA_COVER, 9);
    lv_obj_t *value = ui_qty_value(well, &ui_state.cart[idx], ui_products[idx].stock, &font_inter_bold_17,
                                   qty_changed, NULL);
    lv_obj_t *inc = small_key(qty, "+", 1);
    lv_obj_add_event_cb(dec, step_cb, LV_EVENT_CLICKED, value);
    lv_obj_add_event_cb(inc, step_cb, LV_EVENT_CLICKED, value);

    lv_obj_t *rm = ui_btn_flat(row, 98, 44, 12, lv_color_hex(0xF6FAFF), "Remove", &font_inter_bold_14,
                               UI_C_CART_TEXT);
    lv_obj_add_event_cb(rm, remove_cb, LV_EVENT_CLICKED, (void *)(intptr_t)idx);
}

static void cart_fill(void)
{
    lv_obj_clean(s_list);
    if(ui_cart_total() == 0) {
        ui_cart_empty_message(s_list);
        if(s_proceed) lv_obj_add_flag(s_proceed, LV_OBJ_FLAG_HIDDEN);
        return;
    }
    ui_list_headers(s_list, col_title, col_w, 4);
    for(int i = 0; i < ui_product_count; i++)
        if(ui_state.cart[i]) cart_row(s_list, i);
    if(s_proceed) lv_obj_remove_flag(s_proceed, LV_OBJ_FLAG_HIDDEN);
}

lv_obj_t *ui_screen_cart_create(void)
{
    lv_obj_t *main;
    lv_obj_t *scr = ui_kiosk_screen("/  02 / CART", 0, &main, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *nav;
    ui_request_panel(main, "Your medicine cart",
                     "Review the approved medicines and adjust quantities before continuing.",
                     258, &s_list, &nav);
    lv_obj_add_event_cb(s_list, list_deleted, LV_EVENT_DELETE, NULL);

    lv_obj_t *browse = ui_btn_flat(nav, 208, 48, 12, UI_C_SECONDARY_BG, "CONTINUE BROWSING",
                                   &font_inter_bold_14, UI_C_CART_TEXT);
    lv_obj_set_style_border_color(browse, lv_color_hex(0xD3E8FC), 0);
    lv_obj_set_style_border_width(browse, 1, 0);
    ui_nav_on_click(browse, UI_SCREEN_DASHBOARD);

    s_proceed = ui_btn_primary(nav, 250, 48, "PROCEED TO CONFIRMATION", NULL, NULL);
    lv_obj_set_style_radius(s_proceed, 12, 0);
    ui_nav_on_click(s_proceed, UI_SCREEN_REVIEW);

    cart_fill();
    return scr;
}
