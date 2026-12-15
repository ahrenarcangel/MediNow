/* Figma: "Beneficiary · Review request" (35:27) */
#include "../ui.h"
#include "../ui_widgets.h"

static const int32_t col_w[] = { 390, 208, 145 };
static const char *const col_title[] = { "MEDICINE", "AVAILABLE STOCK", "QUANTITY" };

static void confirm_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_state.network_offline = false;
    ui_dispense_start();
}

static void sim_error_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_goto(UI_SCREEN_DISPENSE_ERROR);
}

static void sim_offline_cb(lv_event_t *e)
{
    LV_UNUSED(e);
    ui_state.network_offline = true;   /* dispense, then show "Awaiting synchronization" */
    ui_dispense_start();
}

lv_obj_t *ui_screen_review_create(void)
{
    lv_obj_t *main;
    lv_obj_t *scr = ui_kiosk_screen("/  03 / REVIEW", 0, &main, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *list, *nav;
    ui_request_panel(main, "Review your request",
                     "Confirm the selected medicines and quantities before dispensing.", 248, &list, &nav);

    if(ui_cart_total() == 0) {
        ui_cart_empty_message(list);
    }
    else {
        ui_list_headers(list, col_title, col_w, 3);
        for(int i = 0; i < ui_product_count; i++) {
            if(!ui_state.cart[i]) continue;
            lv_obj_t *row = ui_list_row(list, 54);
            ui_list_name_cell(row, col_w[0], i);
            ui_list_stock_cell(row, col_w[1], i);
            lv_obj_t *q = ui_row(row, 6);
            lv_obj_set_size(q, col_w[2], 44);
            lv_obj_t *well = ui_box(q);
            lv_obj_set_size(well, 42, 40);
            ui_fill(well, UI_C_WHITE, LV_OPA_COVER, 9);
            lv_obj_center(ui_labelf(well, &font_inter_bold_17, UI_C_ROW_TITLE, "%d", ui_state.cart[i]));
            ui_label(q, ui_products[i].unit, &font_inter_medium_13, UI_C_ROW_TEXT, 0);
        }
    }

    /* Confirm or revise */
    lv_obj_t *actions = ui_row(nav, 12);
    lv_obj_t *edit = ui_btn_secondary(actions, 122, 48, "Edit cart", &img_left);
    ui_nav_on_click(edit, UI_SCREEN_CART);
    lv_obj_t *confirm = ui_btn_primary(actions, 231, 48, "CONFIRM & DISPENSE", NULL, &img_right);
    lv_obj_add_event_cb(confirm, confirm_cb, LV_EVENT_CLICKED, NULL);
    if(ui_cart_total() == 0) lv_obj_add_state(confirm, LV_STATE_DISABLED);

    /* Optional demo states */
    lv_obj_t *sim = ui_row(nav, 8);
    ui_label(sim, "Simulate:", &font_inter_semibold_11, UI_C_TEXT_SECONDARY, 0);
    lv_obj_t *err = ui_btn_secondary(sim, 135, 32, "Dispensing error", NULL);
    lv_obj_add_event_cb(err, sim_error_cb, LV_EVENT_CLICKED, NULL);
    lv_obj_t *off = ui_btn_secondary(sim, 134, 32, "Network offline", NULL);
    lv_obj_add_event_cb(off, sim_offline_cb, LV_EVENT_CLICKED, NULL);

    return scr;
}
