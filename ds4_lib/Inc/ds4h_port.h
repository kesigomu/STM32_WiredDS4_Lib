#ifndef DS4H_PORT_H
#define DS4H_PORT_H

#include "main.h"
#include "usbh_ioreq.h"
#include "usbh_pipes.h"

#ifdef __cplusplus
extern "C" {
#endif

void DS4H_Port_Log(const char *s);
void DS4H_Port_LogHex8(uint8_t v);
void DS4H_Port_LogHex16(uint16_t v);
void DS4H_Port_LogU8(uint8_t v);
void DS4H_Port_LogI16(int16_t v);
void DS4H_Port_Delay(uint32_t ms);

#ifdef __cplusplus
}
#endif

#endif
