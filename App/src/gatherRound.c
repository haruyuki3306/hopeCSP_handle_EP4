#include "gatherRound.h"
#include "main.h"
#include "module.h"
#include "qmsg.h"


__IO uint32_t uwTick;

static uint8_t uart1_rx_len = 0;
static uint8_t uart1_rx_timeout = 0;

static uint8_t uart2_rx_len = 0;
static uint8_t uart2_rx_timeout = 0;

static uint8_t uart3_rx_len = 0;
static uint8_t uart3_rx_timeout = 0;

static uint16_t second = 0;

void LL_TIM17_PeriodElapsedCallback(void)
{
    if(LL_TIM_IsActiveFlag_UPDATE(TIM17))
    {
        if(LL_TIM_IsEnabledIT_UPDATE(TIM17))
        {
            LL_TIM_ClearFlag_UPDATE(TIM17);
        }
    }
}

uint32_t ownGetTick(void)
{
    return uwTick;
}

uint32_t HAL_VTIMER_GetCurrentSysTime(void)
{
    return uwTick;
}

void delay_us(uint32_t us)
{
    LL_TIM_SetCounter(TIM1, us - 1);
    LL_TIM_ClearFlag_UPDATE(TIM1);
    LL_TIM_EnableCounter(TIM1);

    while(!LL_TIM_IsActiveFlag_UPDATE(TIM1));

    LL_TIM_DisableCounter(TIM1);
}

void delay_ms(uint16_t ms)
{
    for(uint16_t i = 0; i < ms; i++)
    {
        delay_us(1000);
#ifndef __DEBUG__
        LL_IWDG_ReloadCounter(IWDG);
#endif
    }
}

void ownIncTick(void)
{
    uwTick++;

    if(0 != uart1_rx_timeout)
    {
        uart1_rx_timeout--;
    }

    if(0 != uart2_rx_timeout)
    {
        uart2_rx_timeout--;
    }

    if(0 != uart3_rx_timeout)
    {
        uart3_rx_timeout--;
    }

    if(second < 999)
    {
        second++;
    }
    else
    {
        second = 0;
        // msg_post(&lcd_msg_report, app_lcd_ui_time_change, NULL);
    }
}


void DMA1_TransferComplete_Callback(uint32_t Channel)
{
    if(Channel == LL_DMA_CHANNEL_4)         //UART2 TX
    {
        // msg_post(&handle_msg_report, app_handle_multi_tx_complete, NULL);
    }
    else if(Channel == LL_DMA_CHANNEL_2)    //UART1 TX
    {
        // msg_post(&lcd_msg_report, app_lcd_tx_complete, NULL);
    }
}

void DMA1_TransferError_Callback(uint32_t Channel)
{
}

void LL_UART1_RxErrorCallback(void)
{
    uart1_rx_len = 0;
}

void LL_UART1_RxCpltCallback(void)
{
    static uint8_t payload_len = 0;
#if 0
    if(0 == uart1_rx_timeout)
    {
        uart1_rx_len = 0;
        payload_len = 0;
    }

    uint8_t* ptr_buff = lcd_rx_buff[lcd_rx_write];

    ptr_buff[uart1_rx_len] = LL_USART_ReceiveData8(USART1);

    if(uart1_rx_len == 0)
    {
        if(ptr_buff[uart1_rx_len] == 0x5a)
        {
            uart1_rx_len++;
        }
    }
    else if(uart1_rx_len == 1)
    {
        if(ptr_buff[uart1_rx_len] == 0xa5)
        {
            uart1_rx_len++;
        }
        else
        {
            uart1_rx_len = 0;
        }
    }
    else if(uart1_rx_len == 2)
    {
        if((ptr_buff[uart1_rx_len] >= 2) && (ptr_buff[uart1_rx_len] <= 28))
        {
            payload_len = ptr_buff[uart1_rx_len] - 1;
            uart1_rx_len++;
        }
        else
        {
            uart1_rx_len = 0;
        }
    }
    else
    {
        if(payload_len != 0)
        {
            payload_len--;
            uart1_rx_len++;
        }
        else
        {
            uart1_rx_len = 0;
            lcd_rx_write++;
            lcd_rx_write &= ARRAY_SZ(lcd_rx_buff) - 1;

            if(lcd_rx_write == lcd_rx_read)
            {
                lcd_rx_read++;
                lcd_rx_read &= ARRAY_SZ(lcd_rx_buff) - 1;
            }
        }
    }

    uart1_rx_len &= sizeof(lcd_rx_buff[0]) - 1;
    uart1_rx_timeout = 3;
#endif
}

void LL_UART2_RxErrorCallback(void)
{
    uart2_rx_len = 0;
}

void LL_UART2_RxCpltCallback(void)
{
    static uint8_t payload_len = 0;
#if 0
    if(0 == uart2_rx_timeout)
    {
        uart2_rx_len = 0;
        payload_len = 0;
    }

    uint8_t* ptr_buff = handle_multi_rx_buff[handle_multi_rx_write];
    ptr_buff[uart2_rx_len] = LL_USART_ReceiveData8(USART2);

    if(uart2_rx_len == 0)
    {
        if(ptr_buff[uart2_rx_len] == 0x9a)
        {
            uart2_rx_len++;
        }
    }
    else if(uart2_rx_len == 1)
    {
        if(ptr_buff[uart2_rx_len] == 0xa9)
        {
            uart2_rx_len++;
        }
        else
        {
            uart2_rx_len = 0;
        }
    }
    else if(uart2_rx_len == 2)
    {
        if((ptr_buff[uart2_rx_len] >= 2) && (ptr_buff[uart2_rx_len] <= 22))
        {
            payload_len = ptr_buff[uart2_rx_len] - 1;
            uart2_rx_len++;
        }
        else
        {
            uart2_rx_len = 0;
        }
    }
    else
    {
        if(payload_len != 0)
        {
            payload_len--;
            uart2_rx_len++;
        }
        else
        {
            uart2_rx_len = 0;
            handle_multi_rx_write++;
            handle_multi_rx_write &= ARRAY_SZ(handle_multi_rx_buff) - 1;

            if(handle_multi_rx_write == handle_multi_rx_read)
            {
                handle_multi_rx_read++;
                handle_multi_rx_read &= ARRAY_SZ(handle_multi_rx_buff) - 1;
            }
        }
    }

    uart2_rx_len &= sizeof(handle_multi_rx_buff[0]) - 1;
    uart2_rx_timeout = 3;
#endif
}

void LL_UART3_RxErrorCallback(void)
{
    uart3_rx_len = 0;
}

void LL_UART3_RxCpltCallback(void)
{
    static uint8_t payload_len = 0;
#if 0
    if(0 == uart3_rx_timeout)
    {
        uart3_rx_len = 0;
        payload_len = 0;
    }

    uint8_t* ptr_buff = handle_single_rx_buff[handle_single_rx_write];
    ptr_buff[uart3_rx_len] = LL_USART_ReceiveData8(USART3);

    if(uart3_rx_len == 0)
    {
        if(ptr_buff[uart3_rx_len] == 0x9a)
        {
            uart3_rx_len++;
        }
    }
    else if(uart3_rx_len == 1)
    {
        if(ptr_buff[uart3_rx_len] == 0xa9)
        {
            uart3_rx_len++;
        }
        else
        {
            uart3_rx_len = 0;
        }
    }
    else if(uart3_rx_len == 2)
    {
        if((ptr_buff[uart3_rx_len] >= 2) && (ptr_buff[uart3_rx_len] <= 22))
        {
            payload_len = ptr_buff[uart3_rx_len] - 1;
            uart3_rx_len++;
        }
        else
        {
            uart3_rx_len = 0;
        }
    }
    else
    {
        if(payload_len != 0)
        {
            payload_len--;
            uart3_rx_len++;
        }
        else
        {
            uart3_rx_len = 0;
            handle_single_rx_write++;
            handle_single_rx_write &= ARRAY_SZ(handle_single_rx_buff) - 1;

            if(handle_single_rx_write == handle_single_rx_read)
            {
                handle_single_rx_read++;
                handle_single_rx_read &= ARRAY_SZ(handle_single_rx_buff) - 1;
            }
        }
    }

    uart3_rx_len &= sizeof(handle_single_rx_buff[0]) - 1;
    uart3_rx_timeout = 3;
#endif
}

void LL_UART3_TxCpltCallback(void)
{
#if 0
    if(handle_single_tx_buff_len != 0)
    {
        handle_single_tx_buff_len--;

        if(handle_single_tx_buff_len == 0)
        {
            msg_post(&handle_msg_report, app_handle_single_tx_complete, NULL);
        }
        else
        {
            LL_USART_TransmitData8(USART3, *handle_single_tx_buff_ptr++);
        }
    }
#endif
}

void LL_UART5_RxErrorCallback(void)
{
}

void LL_UART5_RxCpltCallback(void)
{

}




