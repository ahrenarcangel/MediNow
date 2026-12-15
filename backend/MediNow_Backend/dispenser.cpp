#include <Arduino.h>
#include <AccelStepper.h>

#include "config.h"
#include "dispenser.h"
#include "link.h"

/* HALF4WIRE expects the pins in the order IN1, IN3, IN2, IN4 for the 28BYJ-48. */
static AccelStepper s_motor[MOTOR_COUNT] = {
    AccelStepper(AccelStepper::HALF4WIRE, M1_IN1, M1_IN3, M1_IN2, M1_IN4),
    AccelStepper(AccelStepper::HALF4WIRE, M2_IN1, M2_IN3, M2_IN2, M2_IN4),
};

typedef struct {
    int8_t   product;   /* -1 for a JOG */
    uint8_t  motor;
    uint16_t qty;       /* items, or 1 for a JOG */
    long     steps;     /* steps per item */
} job_t;

static job_t   s_queue[JOB_QUEUE_LEN];
static uint8_t s_head, s_count;

typedef enum { ST_IDLE, ST_MOVING, ST_PAUSE } state_t;
static state_t  s_state = ST_IDLE;
static job_t    s_job;
static uint16_t s_done;
static uint32_t s_t0;          /* start of the current move or pause */
static uint32_t s_item_timeout;

/* ------------------------------------------------------------------ queue */

static bool queue_push(const job_t &j)
{
    if (s_count >= JOB_QUEUE_LEN) return false;
    s_queue[(s_head + s_count) % JOB_QUEUE_LEN] = j;
    s_count++;
    return true;
}

static bool queue_pop(job_t *j)
{
    if (s_count == 0) return false;
    *j = s_queue[s_head];
    s_head = (s_head + 1) % JOB_QUEUE_LEN;
    s_count--;
    return true;
}

/* ---------------------------------------------------------------- helpers */

static void report_done(void)
{
    if (s_job.product < 0) link_send("DONE JOG %u %ld", s_job.motor + 1, s_job.steps);
    else                   link_send("DONE %d %u", s_job.product, s_job.qty);
}

static void report_error(const job_t &j, const char *code)
{
    if (j.product < 0) link_send("ERR JOG %u %s", j.motor + 1, code);
    else               link_send("ERR %d %s", j.product, code);
}

/* Expected time of one move (accelerate, cruise, brake), doubled, plus 2 s. */
static uint32_t move_timeout_ms(long steps)
{
    float s = (float)labs(steps);
    float secs = s / MOTOR_MAX_SPEED + MOTOR_MAX_SPEED / MOTOR_ACCEL;
    return (uint32_t)(secs * 2000.0f) + 2000;
}

static void start_item(void)
{
    AccelStepper &m = s_motor[s_job.motor];
    long dir = MOTOR_DIR_INVERT[s_job.motor] ? -1 : 1;
    m.setCurrentPosition(0);
    m.enableOutputs();
    m.moveTo(dir * s_job.steps);
    s_t0 = millis();
    s_state = ST_MOVING;
}

static void finish_job(void)
{
    s_motor[s_job.motor].disableOutputs();   /* 28BYJ-48 coils get hot if left on */
    s_state = ST_IDLE;
}

static void start_next_job(void)
{
    if (!queue_pop(&s_job)) return;
    s_done = 0;
    s_item_timeout = move_timeout_ms(s_job.steps);
    start_item();
}

/* ------------------------------------------------------------------- API */

void dispenser_begin(void)
{
    for (int i = 0; i < MOTOR_COUNT; i++) {
        s_motor[i].setMaxSpeed(MOTOR_MAX_SPEED);
        s_motor[i].setAcceleration(MOTOR_ACCEL);
        s_motor[i].disableOutputs();
    }
}

void dispenser_request(int product, int qty)
{
    if (product < 0 || product >= PRODUCT_COUNT || qty < 1 || qty > MAX_QTY_PER_JOB) {
        link_send("ERR %d BAD_ARGS", product);
        return;
    }
    int motor = PRODUCT_MOTOR[product];
    if (motor < 0 || motor >= MOTOR_COUNT) {
        link_send("ERR %d NO_MOTOR", product);
        return;
    }
    job_t j = { (int8_t)product, (uint8_t)motor, (uint16_t)qty, STEPS_PER_ITEM };
    if (!queue_push(j)) {
        link_send("ERR %d QUEUE_FULL", product);
        return;
    }
    link_send("ACK %d %d", product, qty);
}

void dispenser_jog(int motor, long steps)
{
    /* motor is 1-based here, as printed on the wiring table */
    if (motor < 1 || motor > MOTOR_COUNT || steps == 0) {
        link_send("ERR JOG %d BAD_ARGS", motor);
        return;
    }
    job_t j = { -1, (uint8_t)(motor - 1), 1, steps };
    if (!queue_push(j)) {
        link_send("ERR JOG %d QUEUE_FULL", motor);
        return;
    }
    link_send("ACK JOG %d %ld", motor, steps);
}

void dispenser_stop(void)
{
    if (s_state != ST_IDLE) {
        s_motor[s_job.motor].setCurrentPosition(s_motor[s_job.motor].currentPosition());
        finish_job();
        report_error(s_job, "STOPPED");
    }
    job_t j;
    while (queue_pop(&j)) report_error(j, "STOPPED");
    link_send("IDLE");
}

void dispenser_update(void)
{
    switch (s_state) {
    case ST_IDLE:
        start_next_job();
        break;

    case ST_MOVING: {
        AccelStepper &m = s_motor[s_job.motor];
        m.run();
        if (m.distanceToGo() != 0) {
            if (millis() - s_t0 > s_item_timeout) {
                finish_job();
                report_error(s_job, "TIMEOUT");
                if (s_count == 0) link_send("IDLE");
            }
            break;
        }
        s_done++;
        if (s_job.product >= 0) link_send("PROGRESS %d %u %u", s_job.product, s_done, s_job.qty);
        if (s_done >= s_job.qty) {
            finish_job();
            report_done();
            if (s_count == 0) link_send("IDLE");
        } else {
            s_t0 = millis();
            s_state = ST_PAUSE;
        }
        break;
    }

    case ST_PAUSE:
        if (millis() - s_t0 >= ITEM_PAUSE_MS) start_item();
        break;
    }
}

bool dispenser_busy(void) { return s_state != ST_IDLE; }
int  dispenser_queued(void) { return s_count; }
