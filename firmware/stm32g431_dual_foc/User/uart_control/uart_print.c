#include "uart_print.h"

int fputc(int ch, FILE *f)
{
  HAL_UART_Transmit(&huart1, (uint8_t *)&ch, 1, 0xffff);
  return ch;
}

void print_task(MotorControl_t *p)
{
  
  if (p->task.uart.uart_cnt == p->task.uart.uart_max)
  {
		p->task.uart.uart_cnt = 0;
		p->task.uart.log_buf_0.cnt = 0;
		p->task.uart.log_buf_1.cnt = 0;
		p->task.uart.log_idx = !p->task.uart.log_idx;
		tx_packet(&p->task.uart);
		HAL_UART_Transmit_DMA(&huart1, p->task.uart.tx_buf, TX_BUF_LEN);
  }
  
}

void tx_packet(UART_t *p)
{
	LogBuf_t *buf;
	uint16_t idx = 0;
	//ÒÑ¾­½»»»buffer
	buf = (p->log_idx == 0)? &p->log_buf_1 : &p->log_buf_0;
	
	p->tx_buf[idx++] = 0xAA;
	p->tx_buf[idx++] = 0x55;
	
	p->tx_buf[idx++] = 'Q';
	memcpy(&p->tx_buf[idx], buf->iq, DATA_BYTES);
	idx += DATA_BYTES;
	
	p->tx_buf[idx++] = 'D';
	memcpy(&p->tx_buf[idx], buf->id, DATA_BYTES);
	idx += DATA_BYTES;

	p->tx_buf[idx++] = 'S';
	memcpy(&p->tx_buf[idx], buf->speed, DATA_BYTES);
	idx += DATA_BYTES;
}

void rx_packet(UART_t *p, uint16_t len)
{
	if(len < 39) return;            
	if(p->rx_buf[0] != 0x55 || p->rx_buf[1] != 0xAA) return;
	if(p->rx_buf[2] != 'P') return;
	memcpy(&p->pid_rx, &p->rx_buf[3], sizeof(p->pid_rx));
}

