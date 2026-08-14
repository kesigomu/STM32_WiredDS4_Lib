#include "ds4h_port.h"

extern UART_HandleTypeDef huart3;

static void DS4H_Port_WriteChar(char c)
{
  HAL_UART_Transmit(&huart3, (uint8_t *)&c, 1, HAL_MAX_DELAY);
}

void DS4H_Port_Log(const char *s)
{
  while (*s)
  {
    if (*s == '\n') DS4H_Port_WriteChar('\r');
    DS4H_Port_WriteChar(*s++);
  }
}

void DS4H_Port_LogHex16(uint16_t v)
{
  const char *hex = "0123456789ABCDEF";
  DS4H_Port_WriteChar(hex[(v >> 12) & 0xF]);
  DS4H_Port_WriteChar(hex[(v >> 8) & 0xF]);
  DS4H_Port_WriteChar(hex[(v >> 4) & 0xF]);
  DS4H_Port_WriteChar(hex[v & 0xF]);
}

void DS4H_Port_LogHex8(uint8_t v)
{
  const char *hex = "0123456789ABCDEF";
  DS4H_Port_WriteChar(hex[(v >> 4) & 0xF]);
  DS4H_Port_WriteChar(hex[v & 0xF]);
}

void DS4H_Port_LogU8(uint8_t v)
{
  char out[4];
  uint8_t n = 0;
  if (v >= 100U) out[n++] = (char)('0' + (v / 100U));
  if (v >= 10U) out[n++] = (char)('0' + ((v / 10U) % 10U));
  out[n++] = (char)('0' + (v % 10U));
  out[n] = '\0';
  DS4H_Port_Log(out);
}

void DS4H_Port_LogI16(int16_t v)
{
  char out[8];
  uint8_t n = 0;
  uint16_t mag;
  if (v < 0)
  {
    out[n++] = '-';
    mag = (uint16_t)(-v);
  }
  else
  {
    mag = (uint16_t)v;
  }
  if (mag >= 10000U) out[n++] = (char)('0' + (mag / 10000U));
  if (mag >= 1000U) out[n++] = (char)('0' + ((mag / 1000U) % 10U));
  if (mag >= 100U) out[n++] = (char)('0' + ((mag / 100U) % 10U));
  if (mag >= 10U) out[n++] = (char)('0' + ((mag / 10U) % 10U));
  out[n++] = (char)('0' + (mag % 10U));
  out[n] = '\0';
  DS4H_Port_Log(out);
}

void DS4H_Port_Delay(uint32_t ms)
{
  HAL_Delay(ms);
}
