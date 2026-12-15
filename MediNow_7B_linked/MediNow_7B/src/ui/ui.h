/**
 * MediNow kiosk UI (LVGL v9) - beneficiary flow.
 *
 * Start -> Dashboard (add to cart) <-> Product detail
 *       -> Cart -> Review -> Dispensing -> Complete
 *                                       -> Awaiting synchronization (network offline)
 *                         -> Dispensing error
 * Overlays: quantity keypad, help, "added to cart" toast, insufficient stock.
 */
#pragma once

#include "lvgl.h"
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    UI_SCREEN_START,
    UI_SCREEN_DASHBOARD,
    UI_SCREEN_PRODUCT,
    UI_SCREEN_CART,
    UI_SCREEN_REVIEW,
    UI_SCREEN_DISPENSING,
    UI_SCREEN_COMPLETE,
    UI_SCREEN_SYNC_PENDING,     /* dispensed while offline: "Awaiting synchronization" */
    UI_SCREEN_DISPENSE_ERROR,
} ui_screen_id_t;

#define UI_MAX_PRODUCTS  8
#define UI_LOW_STOCK_AT  10      /* stock at or below this shows "Only N left" */
#define UI_QTY_MAX       99      /* keypad limit */

typedef struct {
    const char *category;      /* "Analgesic" (shown upper-case on cards) */
    const char *name;          /* "Paracetamol" */
    const char *package;       /* "Sealed medicine carton" */
    const char *unit;          /* "packs" / "bottles" */
    int stock;                 /* units on hand; reduced after each dispense */
    lv_color_t tint;           /* illustration tile colour */
    const lv_image_dsc_t *art_small;   /* 116 px, dashboard card */
    const lv_image_dsc_t *art_large;   /* 234 px, product screen */
} ui_product_t;

typedef struct {
    int cart[UI_MAX_PRODUCTS];       /* quantity of each product in the cart */
    int pick[UI_MAX_PRODUCTS];       /* stepper value on each card / product page */
    int dispensed[UI_MAX_PRODUCTS];  /* last dispensed request, for the receipt */
    int product;                     /* product shown on the detail screen */
    int next_txn;                    /* next transaction number, MN-%04d */
    int last_txn;
    bool network_offline;            /* "Simulate: Network offline" */
} ui_state_t;

extern ui_product_t ui_products[];
extern const int ui_product_count;
extern ui_state_t ui_state;

/** Duration of the fade between screens, ms. Set to 0 for instant switches. */
extern uint32_t ui_transition_ms;
/** Length of each simulated dispensing stage, ms (three stages). */
extern uint32_t ui_dispense_stage_ms;

/** Build the UI and show the start screen. Call once after the display is set up. */
void ui_init(void);

/** Navigate to a screen. The previous screen and any open dialog are deleted. */
void ui_goto(ui_screen_id_t id);

/* Cart model */
int  ui_cart_total(void);              /* sum of quantities */
int  ui_cart_lines(void);              /* number of different products */
int  ui_cart_room(int product);        /* how many more can be added (stock - in cart) */
bool ui_cart_add(int product, int qty);/* false (and nothing added) if stock is short */
void ui_reset_session(void);           /* empty cart, reset steppers (Home) */

/** Start dispensing the cart. Called by CONFIRM & DISPENSE. */
void ui_dispense_start(void);
/** Called by the dispensing screen when the (simulated) motor run ends. */
void ui_dispense_finished(bool ok);

/** Hooks the hardware layer can override (weak defaults do nothing).
 *  ui_on_dispense_request is called once per cart line when dispensing starts. */
void ui_on_dispense_request(int product, int quantity);
void ui_on_admin_access(void);

/* Screen builders (screens/) */
lv_obj_t *ui_screen_start_create(void);
lv_obj_t *ui_screen_dashboard_create(void);
lv_obj_t *ui_screen_product_create(void);
lv_obj_t *ui_screen_cart_create(void);
lv_obj_t *ui_screen_review_create(void);
lv_obj_t *ui_screen_dispensing_create(void);
lv_obj_t *ui_screen_outcome_create(ui_screen_id_t which);

#ifdef __cplusplus
}
#endif
