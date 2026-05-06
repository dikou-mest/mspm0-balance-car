#include "hal_interrupt.h"

void hal_uart_init(void)
{
    uart_init(UART_2, 115200, UART2_TX_PIN, UART2_RX_PIN);
}