#include "hal_uart.h"

void hal_uart_init(void)
{
    uart_init(UART_2, 115200, UART2_TX_PIN, UART2_RX_PIN);
    hal_Emm_V5_Init(); // 初始化EMM V5电机驱动模块

    // 使能串口2接收中断，并设置回调函数
    uart_set_interrupt_config(UART_2, UART_INTERRUPT_CONFIG_RX_ENABLE);
    uart_set_callback(UART_2, uart2_receive_callback, NULL);
}
