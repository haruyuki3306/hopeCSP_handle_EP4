#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "qmsg.h"
#include "module.h"
#include "main.h"

#define ARRAY_SZ(a) (sizeof(a) / sizeof(a[0]))

queue_msg_t idle_msg_report;
static msg_t _msg_report_grp[8];

#include "indicatorLamp.h"
static led_mode_t led_mode = LED_IDLE;

static void spareInit(void)
{
    msg_init(&idle_msg_report, _msg_report_grp, ARRAY_SZ(_msg_report_grp));
}

static void spareSchedule(void)
{
    msg_t msg;
    memset(&msg, 0, sizeof(msg));

    while (1)
    {
        if (OS_ERR_NONE == msg_post_accept(&idle_msg_report, &msg))
        {
            if (msg.handler != NULL)
                msg.handler(msg.param);
        }
        else
        {
            break;
        }
    }
    if (LED_BLINK_4HZ != led_mode)
    {
        led_mode = LED_BLINK_4HZ;
        msg_post(&led_msg_report, lampModeSet, &led_mode);
    }
}

module_init("APP", spareInit);
task_register("APP", spareSchedule, 20);
