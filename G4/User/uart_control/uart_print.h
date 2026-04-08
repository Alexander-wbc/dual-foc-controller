#ifndef __UART_PRINT_H__
#define __UART_PRINT_H__

#include "stdio.h" 
#include "string.h"
#include "usart.h"
#include "motor_control_t.h"

void print_task(MotorControl_t *p);
void tx_packet(UART_t *p);
void rx_packet(UART_t *p, uint16_t len);

#endif
