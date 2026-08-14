#include "ds4h_output.h"
#include <string.h>

static DS4H_StatusTypeDef DS4H_SendOutputReport(DS4H_HandleTypeDef *hds4, const uint8_t *buf, uint8_t len)
{
  USBH_URBStateTypeDef urb;
  uint32_t start;

  if ((hds4 == 0) || (hds4->phost == 0) || (buf == 0)) return DS4H_ERROR;
  if (!hds4->started || (hds4->pipe_out == 0U)) return DS4H_ERROR;

  USBH_InterruptSendData(hds4->phost, (uint8_t *)buf, len, hds4->pipe_out);
  start = HAL_GetTick();

  while ((HAL_GetTick() - start) < 100U)
  {
    urb = USBH_LL_GetURBState(hds4->phost, hds4->pipe_out);
    if (urb == USBH_URB_DONE)
    {
      return DS4H_OK;
    }
    if ((urb == USBH_URB_ERROR) || (urb == USBH_URB_STALL))
    {
      return DS4H_ERROR;
    }
  }

  return DS4H_TIMEOUT;
}

void DS4H_OutputStateInit(DS4H_OutputStateTypeDef *out)
{
  if (out == 0) return;
  memset(out, 0, sizeof(*out));
}

DS4H_StatusTypeDef DS4H_SetOutputState(DS4H_HandleTypeDef *hds4, const DS4H_OutputStateTypeDef *out)
{
  uint8_t *b;

  if ((hds4 == 0) || (out == 0)) return DS4H_ERROR;

  memset(hds4->out_buf, 0, DS4H_USB_OUTPUT_REPORT_LEN);
  b = hds4->out_buf;

  b[0] = DS4H_USB_OUTPUT_REPORT_ID;
  b[1] = 0xFFU;
  b[2] = 0x04U;
  b[3] = 0x00U;
  b[4] = out->rumble_small;
  b[5] = out->rumble_big;
  b[6] = out->lightbar_red;
  b[7] = out->lightbar_green;
  b[8] = out->lightbar_blue;
  b[9] = out->flash_on_time;
  b[10] = out->flash_off_time;

  return DS4H_SendOutputReport(hds4, hds4->out_buf, DS4H_USB_OUTPUT_REPORT_LEN);
}

DS4H_StatusTypeDef DS4H_SetLightBar(DS4H_HandleTypeDef *hds4, uint8_t red, uint8_t green, uint8_t blue)
{
  DS4H_OutputStateTypeDef out;
  DS4H_OutputStateInit(&out);
  out.lightbar_red = red;
  out.lightbar_green = green;
  out.lightbar_blue = blue;
  return DS4H_SetOutputState(hds4, &out);
}

DS4H_StatusTypeDef DS4H_SetRumble(DS4H_HandleTypeDef *hds4, uint8_t small, uint8_t big)
{
  DS4H_OutputStateTypeDef out;
  DS4H_OutputStateInit(&out);
  out.rumble_small = small;
  out.rumble_big = big;
  return DS4H_SetOutputState(hds4, &out);
}

DS4H_StatusTypeDef DS4H_SetFlash(DS4H_HandleTypeDef *hds4, uint8_t on_time, uint8_t off_time)
{
  DS4H_OutputStateTypeDef out;
  DS4H_OutputStateInit(&out);
  out.flash_on_time = on_time;
  out.flash_off_time = off_time;
  return DS4H_SetOutputState(hds4, &out);
}

DS4H_StatusTypeDef DS4H_OutputOff(DS4H_HandleTypeDef *hds4)
{
  DS4H_OutputStateTypeDef out;
  DS4H_OutputStateInit(&out);
  return DS4H_SetOutputState(hds4, &out);
}
