#ifndef _APP_IDLE_H_
#define _APP_IDLE_H_

#include <stdint.h>
#include <stddef.h>
#include "qmsg.h"
#include "module.h"

typedef enum led_mode_e
{
    LED_IDLE,
    LED_ON,
    LED_OFF,
    LED_BLINK_4HZ,
    LED_BLINK_2HZ,
    LED_BLINK_1HZ,
} led_mode_t;

extern queue_msg_t led_msg_report;

extern void lampModeSet(void* param);

#endif

