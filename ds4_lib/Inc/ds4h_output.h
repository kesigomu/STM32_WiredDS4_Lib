#ifndef DS4H_OUTPUT_H
#define DS4H_OUTPUT_H

#include "ds4h.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DS4H_USB_OUTPUT_REPORT_ID  0x05U
#define DS4H_USB_OUTPUT_REPORT_LEN 32U

typedef struct
{
  uint8_t rumble_small;
  uint8_t rumble_big;
  uint8_t lightbar_red;
  uint8_t lightbar_green;
  uint8_t lightbar_blue;
  uint8_t flash_on_time;
  uint8_t flash_off_time;
} DS4H_OutputStateTypeDef;

void DS4H_OutputStateInit(DS4H_OutputStateTypeDef *out);
DS4H_StatusTypeDef DS4H_SetOutputState(DS4H_HandleTypeDef *hds4, const DS4H_OutputStateTypeDef *out);
DS4H_StatusTypeDef DS4H_SetLightBar(DS4H_HandleTypeDef *hds4, uint8_t red, uint8_t green, uint8_t blue);
DS4H_StatusTypeDef DS4H_SetRumble(DS4H_HandleTypeDef *hds4, uint8_t small, uint8_t big);
DS4H_StatusTypeDef DS4H_SetFlash(DS4H_HandleTypeDef *hds4, uint8_t on_time, uint8_t off_time);
DS4H_StatusTypeDef DS4H_OutputOff(DS4H_HandleTypeDef *hds4);

#ifdef __cplusplus
}
#endif

#endif
