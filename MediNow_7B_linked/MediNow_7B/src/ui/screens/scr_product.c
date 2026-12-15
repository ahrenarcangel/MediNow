/* Figma: "Beneficiary · Paracetamol / Ibuprofen / Vitamin C / Sterile gauze" (35:11, 35:15, 35:19, 35:23) */
#include "../ui.h"
#include "../ui_widgets.h"

static void step_cb(lv_event_t *e)
{
    lv_obj_t *label = lv_event_get_user_data(e);
    int delta = (int)(intptr_t)lv_obj_get_user_data(lv_event_get_current_target(e));
    int idx = ui_state.product;
    int max = ui_products[idx].stock < 1 ? 1 : ui_products[idx].stock;
    int q = ui_state.pick[idx] + delta;
    if(q < 1) q = 1;
    if(q > max) q = max;
    ui_state.pick[idx] = q;
    ui_qty_value_refresh(label);
}

static void add_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_add_to_cart(ui_state.product, ui_state.pick[ui_state.product]);
}

lv_obj_t *ui_screen_product_create(void)
{
    const int idx = ui_state.product;
    const ui_product_t *p = &ui_products[idx];

    lv_obj_t *main;
    lv_obj_t *scr = ui_kiosk_screen("/  02 / QUANTITY", UI_CHROME_CART_BUTTON, &main,
                                    LV_FLEX_ALIGN_SPACE_BETWEEN);

    lv_obj_t *back = ui_btn_secondary(main, 151, 44, "All medicines", &img_left);
    ui_nav_on_click(back, UI_SCREEN_DASHBOARD);

    /* ---- Selected package and quantity ---- */
    lv_obj_t *panel = ui_glass(main, UI_CONTENT_W, 378, 0xCF, 28);
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(panel, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(panel, 36, 0);
    ui_set_pad(panel, 30, 27);

    /* Package preview */
    lv_obj_t *preview = ui_col(panel, 9);
    lv_obj_t *tile = ui_box(preview);
    lv_obj_set_size(tile, 246, 246);
    ui_fill(tile, p->tint, 0xCF, 20);
    lv_obj_center(ui_image(tile, p->art_large));
    ui_label(preview, "SEALED PACKAGE", &font_inter_bold_10, UI_C_TEXT_SECONDARY, 1);

    /* Product details and controls */
    lv_obj_t *details = ui_col_start(panel, 13);

    lv_obj_t *intro = ui_col_start(details, 3);
    ui_label(intro, ui_upper(p->category), &font_inter_bold_10, UI_C_BRAND, 1);
    ui_label(intro, p->name, &font_inter_bold_38, UI_C_TEXT_PRIMARY, -1);
    ui_labelf(intro, &font_inter_medium_17, UI_C_TEXT_SECONDARY, "%s · Health center–approved inventory",
              p->package);

    lv_obj_t *stock = ui_row(details, 4);
    ui_labelf(stock, &font_inter_bold_13, UI_C_TEXT_PRIMARY, "%d", p->stock);
    ui_labelf(stock, &font_inter_medium_13, UI_C_TEXT_SECONDARY, "%s in stock", p->unit);

    lv_obj_t *request = ui_row(details, 18);
    lv_obj_t *guide = ui_col_start(request, 3);
    ui_label(guide, "Requested quantity", &font_inter_bold_15, UI_C_TEXT_PRIMARY, 0);
    ui_labelf(guide, &font_inter_medium_12, UI_C_TEXT_SECONDARY, "Enter the number of %s.", p->unit);

    lv_obj_t *controls = ui_row(request, 7);
    lv_obj_t *dec = ui_btn_secondary(controls, 46, 46, NULL, &img_minus);
    lv_obj_t *well = ui_box(controls);
    lv_obj_set_size(well, 60, 46);
    ui_fill(well, UI_C_WHITE, LV_OPA_COVER, 12);
    lv_obj_set_style_border_color(well, UI_C_WELL_BORDER, 0);
    lv_obj_set_style_border_width(well, 1, 0);
    int max = p->stock < 1 ? 1 : p->stock;
    lv_obj_t *value = ui_qty_value(well, &ui_state.pick[idx], max, &font_inter_bold_22, NULL, NULL);
    lv_obj_t *inc = ui_btn_secondary(controls, 46, 46, NULL, &img_plus);
    lv_obj_set_user_data(dec, (void *)(intptr_t)-1);
    lv_obj_set_user_data(inc, (void *)(intptr_t)1);
    lv_obj_add_event_cb(dec, step_cb, LV_EVENT_CLICKED, value);
    lv_obj_add_event_cb(inc, step_cb, LV_EVENT_CLICKED, value);

    lv_obj_t *add = ui_btn_primary(details, 184, 48, "ADD TO CART", NULL, &img_right);
    lv_obj_add_event_cb(add, add_cb, LV_EVENT_CLICKED, NULL);

    return scr;
}
