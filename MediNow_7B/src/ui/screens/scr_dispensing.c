/* Figma: "Beneficiary · Dispensing · Pack advancing" (35:31), "Pack advancing 2" (75:85),
 *        "Pack released" (35:35). The prototype steps through the three frames on a timer;
 * here the pack slides between the frame positions and the gear turns.
 *
 * On the real machine, drive this from the stepper-motor task instead of the timer:
 * call ui_dispense_finished(true/false) when the motor run ends. */
#include "../ui.h"
#include "../ui_widgets.h"

typedef struct {
    lv_obj_t *gear;
    lv_obj_t *pack;
    lv_obj_t *chip[2];
    lv_obj_t *check[2];
    lv_timer_t *timer;
    int stage;
} dispense_view_t;

static dispense_view_t s_view;

static void step_chip(lv_obj_t *parent, int i, const char *text)
{
    lv_obj_t *c = ui_row(parent, 6);
    ui_set_pad(c, 10, 5);
    ui_fill(c, UI_C_STEP_IDLE_BG, LV_OPA_COVER, 15);
    s_view.check[i] = ui_image(c, &img_check_brand);
    lv_obj_add_flag(s_view.check[i], LV_OBJ_FLAG_HIDDEN);
    ui_label(c, text, &font_inter_bold_12, UI_C_TEXT_SECONDARY, 0);
    s_view.chip[i] = c;
}

static void chip_set(int i, bool active, bool done)
{
    lv_obj_t *c = s_view.chip[i];
    lv_obj_set_style_bg_color(c, active ? UI_C_STEP_ACTIVE_BG : UI_C_STEP_IDLE_BG, 0);
    lv_obj_set_style_text_color(lv_obj_get_child(c, 1), active ? UI_C_BRAND : UI_C_TEXT_SECONDARY, 0);
    if(done) lv_obj_remove_flag(s_view.check[i], LV_OBJ_FLAG_HIDDEN);
    else     lv_obj_add_flag(s_view.check[i], LV_OBJ_FLAG_HIDDEN);
}

static void anim_x(void *o, int32_t v) { lv_obj_set_x(o, v); }
static void anim_y(void *o, int32_t v) { lv_obj_set_y(o, v); }
static void anim_rot(void *o, int32_t v) { lv_image_set_rotation(o, v); }

static void move(lv_anim_exec_xcb_t cb, int32_t from, int32_t to, uint32_t ms)
{
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, s_view.pack);
    lv_anim_set_exec_cb(&a, cb);
    lv_anim_set_values(&a, from, to);
    lv_anim_set_duration(&a, ms);
    lv_anim_set_path_cb(&a, lv_anim_path_ease_in_out);
    lv_anim_start(&a);
}

static void stage_cb(lv_timer_t *t)
{
    uint32_t ms = ui_dispense_stage_ms;
    switch(++s_view.stage) {
        case 1:   /* Pack advancing 2: pack at the end of the screw, both steps active */
            chip_set(0, true, true);
            chip_set(1, true, true);
            move(anim_y, 34, 131, ms * 3 / 4);   /* Pack released: drops to the tray */
            move(anim_x, 268, 264, ms * 3 / 4);
            break;
        case 2:   /* Pack released */
            lv_anim_delete(s_view.gear, anim_rot);
            break;
        default:
            lv_timer_delete(t);
            s_view.timer = NULL;
            /* The backend ends this screen (medinow_link.cpp calls ui_dispense_finished). */
            break;
    }
}

static void screen_deleted(lv_event_t *e)
{
    LV_UNUSED(e);
    if(s_view.timer) lv_timer_delete(s_view.timer);
    s_view.timer = NULL;
}

lv_obj_t *ui_screen_dispensing_create(void)
{
    lv_obj_t *main;
    uint32_t flags = UI_CHROME_DISPENSING;
    lv_obj_t *scr = ui_kiosk_screen("/  04 / DISPENSE", flags, &main, LV_FLEX_ALIGN_CENTER);
    lv_obj_add_event_cb(scr, screen_deleted, LV_EVENT_DELETE, NULL);

    lv_obj_t *panel = ui_glass(main, 700, 409, 0xD1, 29);
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(panel, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_row(panel, 13, 0);

    ui_label(panel, "STEPPER MOTOR · SIMULATION", &font_inter_bold_11, UI_C_BRAND, 2);
    ui_label(panel, "DISPENSING MEDICINE", &font_inter_bold_38, UI_C_TEXT_PRIMARY, -1);
    ui_label(panel, "Please wait while the dispenser releases the selected packages.",
             &font_inter_medium_17, UI_C_TEXT_SECONDARY, 0);

    /* Stepper motor diagram */
    lv_obj_t *diagram = ui_box(panel);
    lv_obj_set_size(diagram, 400, 188);
    ui_fill(diagram, lv_color_hex(0xE8F4FF), LV_OPA_COVER, 19);
    lv_obj_remove_flag(diagram, LV_OBJ_FLAG_OVERFLOW_VISIBLE);
    lv_obj_set_pos(ui_image(diagram, &img_dispenser_chassis), 67, 19);
    s_view.gear = ui_image(diagram, &img_motor_gear);
    lv_obj_set_pos(s_view.gear, 76, 30);
    s_view.pack = ui_image(diagram, &img_pack_motion);
    lv_obj_set_pos(s_view.pack, 159, 32);

    /* Dispensing progress */
    lv_obj_t *steps = ui_row(panel, 7);
    step_chip(steps, 0, "1  Advancing packages");
    step_chip(steps, 1, "2  Releasing packages");
    chip_set(0, true, false);
    chip_set(1, false, false);

    /* Stage 0: pack advances along the screw while the gear turns */
    s_view.stage = 0;
    move(anim_x, 159, 268, ui_dispense_stage_ms);
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, s_view.gear);
    lv_anim_set_exec_cb(&a, anim_rot);
    lv_anim_set_values(&a, 0, 3600);
    lv_anim_set_duration(&a, 1200);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&a);

    s_view.timer = lv_timer_create(stage_cb, ui_dispense_stage_ms, NULL);
    return scr;
}
