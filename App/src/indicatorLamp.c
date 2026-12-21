#include <string.h>
#include "main.h"
#include "indicatorLamp.h"

#define ARRAY_SZ(a) (sizeof(a) / sizeof(a[0]))
#define INDI_LED_ON LL_GPIO_SetOutputPin(GPIOB, LL_GPIO_PIN_0)
#define INDI_LED_OFF LL_GPIO_ResetOutputPin(GPIOB, LL_GPIO_PIN_0)
#define INDI_LED_TOGGLE LL_GPIO_TogglePin(GPIOB, LL_GPIO_PIN_0)

queue_msg_t led_msg_report;
static msg_t _msg_report_grp[8];

static led_mode_t lampMode = LED_IDLE;
static uint8_t led_period = 0;

void lampModeSet(void *param)
{
    lampMode = *((led_mode_t *)param);
}

static void signalLampInit(void)
{
    msg_init(&led_msg_report, _msg_report_grp, ARRAY_SZ(_msg_report_grp));
}

static void signalLampSchedule(void)
{
    msg_t msg;
    memset(&msg, 0, sizeof(msg));

    while (1)
    {
        if (OS_ERR_NONE == msg_post_accept(&led_msg_report, &msg))
        {
            if (msg.handler != NULL)
                msg.handler(msg.param);
        }
        else
        {
            break;
        }
    }

    switch (lampMode)
    {
    case LED_ON:
    {
        INDI_LED_ON;
        led_period = 0;
    }
    break;

    case LED_BLINK_4HZ:
    {
        INDI_LED_TOGGLE;
    }
    break;

    case LED_BLINK_2HZ:
    {
        led_period++;

        if (led_period >= 2)
        {
            led_period = 0;
            INDI_LED_TOGGLE;
        }
    }
    break;

    case LED_BLINK_1HZ:
    {
        led_period++;

        if (led_period >= 4)
        {
            led_period = 0;
            INDI_LED_TOGGLE;
        }
    }
    break;

    default:
    {
        INDI_LED_OFF;
        led_period = 0;
    }
    break;
    }
}

module_init("APP", signalLampInit);
task_register("APP", signalLampSchedule, 125);
