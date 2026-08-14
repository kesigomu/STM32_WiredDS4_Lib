#include "ds4h.h"
#include "ds4h_port.h"
#include <string.h>

static uint8_t DS4H_ReportChanged(DS4H_HandleTypeDef *hds4, uint8_t *buf, uint32_t len)
{
  uint8_t i;
  uint8_t n = (len > 16U) ? 16U : (uint8_t)len;

  if (!hds4->prev_valid)
  {
    for (i = 0; i < n; i++) hds4->prev_report[i] = buf[i];
    hds4->prev_valid = 1U;
    return 1U;
  }

  for (i = 0; i < n; i++)
  {
    if (hds4->prev_report[i] != buf[i])
    {
      for (i = 0; i < n; i++) hds4->prev_report[i] = buf[i];
      return 1U;
    }
  }
  return 0U;
}

static void DS4H_DecodeReport(DS4H_HandleTypeDef *hds4, uint8_t *buf, uint32_t len)
{
  DS4H_StateTypeDef *s = &hds4->state;
  uint16_t buttons = 0;

  if (len < 10U) return;

  s->lx = buf[1];
  s->ly = buf[2];
  s->rx = buf[3];
  s->ry = buf[4];
  s->dpad = buf[5] & 0x0FU;
  if ((buf[5] >> 4) & 0x01U) buttons |= DS4H_BUTTON_SQUARE;
  if ((buf[5] >> 5) & 0x01U) buttons |= DS4H_BUTTON_CROSS;
  if ((buf[5] >> 6) & 0x01U) buttons |= DS4H_BUTTON_CIRCLE;
  if ((buf[5] >> 7) & 0x01U) buttons |= DS4H_BUTTON_TRIANGLE;
  if ((buf[6] >> 0) & 0x01U) buttons |= DS4H_BUTTON_L1;
  if ((buf[6] >> 1) & 0x01U) buttons |= DS4H_BUTTON_R1;
  if ((buf[6] >> 2) & 0x01U) buttons |= DS4H_BUTTON_L2;
  if ((buf[6] >> 3) & 0x01U) buttons |= DS4H_BUTTON_R2;
  if ((buf[6] >> 4) & 0x01U) buttons |= DS4H_BUTTON_SHARE;
  if ((buf[6] >> 5) & 0x01U) buttons |= DS4H_BUTTON_OPTIONS;
  if ((buf[6] >> 6) & 0x01U) buttons |= DS4H_BUTTON_L3;
  if ((buf[6] >> 7) & 0x01U) buttons |= DS4H_BUTTON_R3;
  if ((buf[7] >> 0) & 0x01U) buttons |= DS4H_BUTTON_PS;
  if ((buf[7] >> 1) & 0x01U) buttons |= DS4H_BUTTON_TPAD;
  s->buttons = buttons;
  s->l2 = (len > 8U) ? buf[8] : 0U;
  s->r2 = (len > 9U) ? buf[9] : 0U;
  s->battery = (len > 30U) ? (buf[30] & 0x0FU) : 0xFFU;

  if (len > 23U)
  {
    s->gyro_x = (int16_t)((((uint16_t)buf[13]) << 8) | buf[12]);
    s->gyro_y = (int16_t)((((uint16_t)buf[15]) << 8) | buf[14]);
    s->gyro_z = (int16_t)((((uint16_t)buf[17]) << 8) | buf[16]);
    s->acc_x  = (int16_t)((((uint16_t)buf[19]) << 8) | buf[18]);
    s->acc_y  = (int16_t)((((uint16_t)buf[21]) << 8) | buf[20]);
    s->acc_z  = (int16_t)((((uint16_t)buf[23]) << 8) | buf[22]);
  }
}

DS4H_StatusTypeDef DS4H_Init(DS4H_HandleTypeDef *hds4, USBH_HandleTypeDef *phost)
{
  if ((hds4 == NULL) || (phost == NULL)) return DS4H_ERROR;
  memset(hds4, 0, sizeof(*hds4));
  hds4->phost = phost;
  hds4->last_urb = 0xFFU;
  hds4->link_state = DS4H_STATE_DISCONNECTED;
  return DS4H_OK;
}

DS4H_StatusTypeDef DS4H_Reset(DS4H_HandleTypeDef *hds4)
{
  if (hds4 == NULL) return DS4H_ERROR;

  if ((hds4->phost != NULL) && (hds4->pipe_in != 0U))
  {
    (void)USBH_ClosePipe(hds4->phost, hds4->pipe_in);
    (void)USBH_FreePipe(hds4->phost, hds4->pipe_in);
    hds4->pipe_in = 0U;
  }

  if ((hds4->phost != NULL) && (hds4->pipe_out != 0U))
  {
    (void)USBH_ClosePipe(hds4->phost, hds4->pipe_out);
    (void)USBH_FreePipe(hds4->phost, hds4->pipe_out);
    hds4->pipe_out = 0U;
  }

  hds4->started = 0U;
  hds4->submit_pending = 0U;
  hds4->probe_logged = 0U;
  hds4->last_urb = 0xFFU;
  hds4->prev_valid = 0U;
  hds4->link_state = DS4H_STATE_DISCONNECTED;
  memset(hds4->raw_buf, 0, sizeof(hds4->raw_buf));
  memset(hds4->out_buf, 0, sizeof(hds4->out_buf));
  memset(hds4->prev_report, 0, sizeof(hds4->prev_report));
  memset(&hds4->state, 0, sizeof(hds4->state));
  return DS4H_OK;
}

uint8_t DS4H_IsTargetDevice(DS4H_HandleTypeDef *hds4)
{
  USBH_HandleTypeDef *phost = hds4->phost;
  return (phost->device.address != 0U) &&
         (phost->device.DevDesc.idVendor == DS4H_VID_SONY) &&
         (phost->device.DevDesc.idProduct == DS4H_PID_DUALSHOCK4);
}

uint8_t DS4H_IsConnected(DS4H_HandleTypeDef *hds4)
{
  return hds4->link_state != DS4H_STATE_DISCONNECTED;
}

uint8_t DS4H_IsStreaming(DS4H_HandleTypeDef *hds4)
{
  return hds4->link_state == DS4H_STATE_STREAMING;
}

DS4H_StatusTypeDef DS4H_Process(DS4H_HandleTypeDef *hds4)
{
  USBH_URBStateTypeDef urb;
  uint32_t xfer;

  if (hds4 == NULL || hds4->phost == NULL) return DS4H_ERROR;

  if (!hds4->started)
  {
    uint8_t i;
    uint8_t ep_count;
    uint8_t found_in = 0U;
    uint8_t found_out = 0U;

    if (!DS4H_IsTargetDevice(hds4)) return DS4H_BUSY;

    ep_count = hds4->phost->device.CfgDesc.Itf_Desc[0].bNumEndpoints;
    for (i = 0U; (i < ep_count) && (i < USBH_MAX_NUM_ENDPOINTS); i++)
    {
      uint8_t ep = hds4->phost->device.CfgDesc.Itf_Desc[0].Ep_Desc[i].bEndpointAddress;
      uint16_t mps = hds4->phost->device.CfgDesc.Itf_Desc[0].Ep_Desc[i].wMaxPacketSize;

      if (((ep & 0x80U) != 0U) && !found_in)
      {
        hds4->pipe_in = USBH_AllocPipe(hds4->phost, ep);
        USBH_OpenPipe(hds4->phost, hds4->pipe_in, ep, hds4->phost->device.address,
                      hds4->phost->device.speed, USB_EP_TYPE_INTR, mps);
        USBH_LL_SetToggle(hds4->phost, hds4->pipe_in, 0U);
        found_in = 1U;
      }
      else if (((ep & 0x80U) == 0U) && !found_out)
      {
        hds4->pipe_out = USBH_AllocPipe(hds4->phost, ep);
        USBH_OpenPipe(hds4->phost, hds4->pipe_out, ep, hds4->phost->device.address,
                      hds4->phost->device.speed, USB_EP_TYPE_INTR, mps);
        USBH_LL_SetToggle(hds4->phost, hds4->pipe_out, 0U);
        found_out = 1U;
      }
    }

    if (!found_in) return DS4H_ERROR;
    hds4->started = 1U;
    hds4->submit_pending = 0U;
    hds4->link_state = found_out ? DS4H_STATE_CONNECTED : DS4H_STATE_CONNECTED;
    return DS4H_BUSY;
  }

  if (!hds4->submit_pending)
  {
    USBH_InterruptReceiveData(hds4->phost, hds4->raw_buf, DS4H_PACKET_SIZE, hds4->pipe_in);
    hds4->submit_pending = 1U;
    return DS4H_BUSY;
  }

  urb = USBH_LL_GetURBState(hds4->phost, hds4->pipe_in);
  hds4->last_urb = (uint8_t)urb;

  if (urb == USBH_URB_DONE)
  {
    xfer = USBH_LL_GetLastXferSize(hds4->phost, hds4->pipe_in);
    if (DS4H_ReportChanged(hds4, hds4->raw_buf, xfer))
    {
      DS4H_DecodeReport(hds4, hds4->raw_buf, xfer);
      hds4->link_state = DS4H_STATE_STREAMING;
      hds4->submit_pending = 0U;
      return DS4H_OK;
    }
    hds4->submit_pending = 0U;
    return DS4H_BUSY;
  }
  else if (urb == USBH_URB_NOTREADY)
  {
    hds4->submit_pending = 0U;
    return DS4H_BUSY;
  }
  else if ((urb == USBH_URB_ERROR) || (urb == USBH_URB_STALL))
  {
    hds4->submit_pending = 0U;
    return DS4H_ERROR;
  }

  return DS4H_BUSY;
}

DS4H_StatusTypeDef DS4H_GetState(DS4H_HandleTypeDef *hds4, DS4H_StateTypeDef *state)
{
  if ((hds4 == NULL) || (state == NULL)) return DS4H_ERROR;
  *state = hds4->state;
  return DS4H_OK;
}

void DS4H_LogState(DS4H_HandleTypeDef *hds4)
{
  DS4H_StateTypeDef *s = &hds4->state;
  DS4H_Port_Log("DS4H: LX="); DS4H_Port_LogU8(s->lx);
  DS4H_Port_Log(" LY="); DS4H_Port_LogU8(s->ly);
  DS4H_Port_Log(" RX="); DS4H_Port_LogU8(s->rx);
  DS4H_Port_Log(" RY="); DS4H_Port_LogU8(s->ry);
  DS4H_Port_Log(" DPad="); DS4H_Port_LogHex8(s->dpad);
  DS4H_Port_Log(" L2="); DS4H_Port_LogU8(s->l2);
  DS4H_Port_Log(" R2="); DS4H_Port_LogU8(s->r2);
  DS4H_Port_Log(" Bat="); DS4H_Port_LogHex8(s->battery);
  DS4H_Port_Log(" Btn=0x"); DS4H_Port_LogHex16(s->buttons);
  DS4H_Port_Log(" GYR["); DS4H_Port_LogI16(s->gyro_x); DS4H_Port_Log(" "); DS4H_Port_LogI16(s->gyro_y); DS4H_Port_Log(" "); DS4H_Port_LogI16(s->gyro_z); DS4H_Port_Log("] ");
  DS4H_Port_Log("ACC["); DS4H_Port_LogI16(s->acc_x); DS4H_Port_Log(" "); DS4H_Port_LogI16(s->acc_y); DS4H_Port_Log(" "); DS4H_Port_LogI16(s->acc_z); DS4H_Port_Log("]\n");
}
