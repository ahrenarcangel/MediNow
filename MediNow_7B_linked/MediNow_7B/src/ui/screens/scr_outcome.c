/* Figma: "Beneficiary · Dispensing complete" (35:39), "Awaiting synchronization" (35:47),
 *        "Dispensing error" (35:43) */
#include "../ui.h"
#include "../ui_widgets.h"

static void outcome_icon(lv_obj_t *panel, lv_color_t bg, const void *glyph)
{
    lv_obj_t *icon = ui_box(panel);
    lv_obj_set_size(icon, 61, 61);
    ui_fill(icon, bg, LV_OPA_COVER, 19);
    lv_obj_center(ui_image(icon, glyph));
}

lv_obj_t *ui_screen_outcome_create(ui_screen_id_t which)
{
    const bool error = which == UI_SCREEN_DISPENSE_ERROR;
    const bool offline = which == UI_SCREEN_SYNC_PENDING;

    lv_obj_t *main;
    lv_obj_t *scr = ui_kiosk_screen(error ? "/  04 / DISPENSE" : "/  05 / COLLECT",
                                    offline ? UI_CHROME_OFFLINE : 0, &main, LV_FLEX_ALIGN_CENTER);

    lv_obj_t *panel = ui_glass(main, 730, 409, 0xD1, 29);
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(panel, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(panel, 12, 0);

    if(error) {
        outcome_icon(panel, UI_C_ERROR_BG, &img_warn_red);
        ui_label(panel, "DISPENSER CHECK", &font_inter_bold_11, UI_C_ERROR_TEXT, 1);
        ui_label(panel, "Dispensing error", &font_inter_bold_38, UI_C_TEXT_PRIMARY, -1);
        ui_label(panel, "The device could not complete this dispense. No stock was deducted.",
                 &font_inter_medium_17, UI_C_TEXT_SECONDARY, 0);
        ui_label(panel, "If the problem continues, ask health center staff for help.",
                 &font_inter_medium_13, UI_C_TEXT_SECONDARY, 0);

        lv_obj_t *actions = ui_row(panel, 9);
        lv_obj_t *retry = ui_btn_secondary(actions, 152, 48, "TRY AGAIN", &img_left);
        ui_nav_on_click(retry, UI_SCREEN_REVIEW);
        lv_obj_t *home = ui_btn_primary(actions, 196, 48, "RETURN TO HOME", &img_home_white, NULL);
        ui_home_on_click(home);
        return scr;
    }

    if(offline) {
        outcome_icon(panel, UI_C_WARN_BG, &img_offline_large);
        ui_label(panel, "SAVED ON THIS DEVICE", &font_inter_bold_11, UI_C_WARN_TEXT, 1);
        ui_label(panel, "Awaiting synchronization", &font_inter_bold_38, UI_C_TEXT_PRIMARY, -1);
        ui_label(panel, "Your packages were dispensed. The record will sync when the network reconnects.",
                 &font_inter_medium_17, UI_C_TEXT_SECONDARY, 0);
    }
    else {
        outcome_icon(panel, UI_C_SUCCESS_BG, &img_check_large);
        ui_label(panel, "REQUEST COMPLETE", &font_inter_bold_11, UI_C_SUCCESS_TEXT, 1);
        ui_label(panel, "Medicine successfully dispensed", &font_inter_bold_38, UI_C_TEXT_PRIMARY, -1);
        ui_label(panel, "Collect your sealed packages from the pickup tray.", &font_inter_medium_17,
                 UI_C_TEXT_SECONDARY, 0);
    }

    ui_receipt(panel);

    lv_obj_t *home = ui_btn_primary(panel, 196, 48, "RETURN TO HOME", &img_home_white, NULL);
    ui_home_on_click(home);
    return scr;
}
