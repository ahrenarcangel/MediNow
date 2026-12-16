#include "ui.h"
#include "ui_widgets.h"

ui_product_t ui_products[] = {
    { "Analgesic",          "Paracetamol",   "Sealed medicine carton",         "packs",   48,
      LV_COLOR_MAKE(0xDE, 0xEE, 0xFF), &img_carton_paracetamol_sm, &img_carton_paracetamol_lg },
    { "Anti-inflammatory",  "Ibuprofen",     "Pre-packaged medicine",          "packs",    6,
      LV_COLOR_MAKE(0xEE, 0xE8, 0xFF), &img_carton_ibuprofen_sm,   &img_carton_ibuprofen_lg },
    { "Vitamin supplement", "Vitamin C",     "Small sealed vitamin bottle",    "bottles", 32,
      LV_COLOR_MAKE(0xFF, 0xF0, 0xDE), &img_bottle_vitc_sm,        &img_bottle_vitc_lg },
    { "Health supplies",    "Sterile gauze", "Individually sealed gauze pack", "packs",   18,
      LV_COLOR_MAKE(0xDF, 0xF5, 0xEF), &img_pouch_gauze_sm,        &img_pouch_gauze_lg },
};
const int ui_product_count = sizeof(ui_products) / sizeof(ui_products[0]);

ui_state_t ui_state = { .pick = { 1, 1, 1, 1, 1, 1, 1, 1 }, .next_txn = 249 };

uint32_t ui_transition_ms = 180;
uint32_t ui_dispense_stage_ms = 1400;

__attribute__((weak)) void ui_on_dispense_request(int product, int quantity)
{
    LV_UNUSED(product);
    LV_UNUSED(quantity);
}

__attribute__((weak)) void ui_on_admin_access(void) {}

/* ------------------------------------------------------------------ cart */

int ui_cart_total(void)
{
    int n = 0;
    for(int i = 0; i < ui_product_count; i++) n += ui_state.cart[i];
    return n;
}

int ui_cart_lines(void)
{
    int n = 0;
    for(int i = 0; i < ui_product_count; i++) n += ui_state.cart[i] > 0;
    return n;
}

int ui_cart_room(int product)
{
    int room = ui_products[product].stock - ui_state.cart[product];
    return room > 0 ? room : 0;
}

bool ui_cart_add(int product, int qty)
{
    if(qty < 1 || qty > ui_cart_room(product)) return false;
    ui_state.cart[product] += qty;
    return true;
}

void ui_reset_session(void)
{
    for(int i = 0; i < UI_MAX_PRODUCTS; i++) {
        ui_state.cart[i] = 0;
        ui_state.pick[i] = 1;
    }
    ui_state.network_offline = false;
}

/* ------------------------------------------------------------- dispensing */

void ui_dispense_start(void)
{
    if(ui_cart_total() == 0) return;
    ui_state.last_txn = ui_state.next_txn++;
    for(int i = 0; i < ui_product_count; i++) {
        ui_state.dispensed[i] = ui_state.cart[i];
        if(ui_state.cart[i]) ui_on_dispense_request(i, ui_state.cart[i]);
    }
    ui_goto(UI_SCREEN_DISPENSING);
}

void ui_dispense_finished(bool ok)
{
    if(!ok) {   /* "No stock was deducted" - the cart is kept so TRY AGAIN works */
        ui_goto(UI_SCREEN_DISPENSE_ERROR);
        return;
    }
    for(int i = 0; i < ui_product_count; i++) {
        ui_products[i].stock -= ui_state.dispensed[i];
        if(ui_products[i].stock < 0) ui_products[i].stock = 0;
        ui_state.cart[i] = 0;
        ui_state.pick[i] = 1;
    }
    ui_goto(ui_state.network_offline ? UI_SCREEN_SYNC_PENDING : UI_SCREEN_COMPLETE);
}

/* ------------------------------------------------------------- navigation */

void ui_goto(ui_screen_id_t id)
{
    ui_dialog_close();
    ui_toast_close();

    lv_obj_t *scr = NULL;
    switch(id) {
        case UI_SCREEN_START:          scr = ui_screen_start_create(); break;
        case UI_SCREEN_DASHBOARD:      scr = ui_screen_dashboard_create(); break;
        case UI_SCREEN_PRODUCT:        scr = ui_screen_product_create(); break;
        case UI_SCREEN_CART:           scr = ui_screen_cart_create(); break;
        case UI_SCREEN_REVIEW:         scr = ui_screen_review_create(); break;
        case UI_SCREEN_DISPENSING:     scr = ui_screen_dispensing_create(); break;
        case UI_SCREEN_COMPLETE:
        case UI_SCREEN_SYNC_PENDING:
        case UI_SCREEN_DISPENSE_ERROR: scr = ui_screen_outcome_create(id); break;
    }
    if(!scr) return;

    lv_obj_t *old = lv_screen_active();
    if(old && ui_transition_ms) {
        lv_screen_load_anim(scr, LV_SCR_LOAD_ANIM_FADE_IN, ui_transition_ms, 0, true);
    }
    else {
        lv_screen_load(scr);
        /* ui_goto is usually called from a click on the old screen: delete it later */
        if(old && old != scr) lv_obj_delete_async(old);
    }
}

void ui_init(void)
{
    ui_goto(UI_SCREEN_START);
}
