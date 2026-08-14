#ifndef __MAIN_H
#define __MAIN_H

#include "stm32f4xx_hal.h"
#include "usbh_core.h"
#include "usbh_hid.h"
#include "usbh_ioreq.h"
#include "usbh_pipes.h"

extern USBH_HandleTypeDef hUSBHost;
extern UART_HandleTypeDef huart3;

void Error_Handler(void);
void uart_log(const char *s);
void uart_log_hex16(uint16_t v);
void uart_log_hex8(uint8_t v);

#endif
