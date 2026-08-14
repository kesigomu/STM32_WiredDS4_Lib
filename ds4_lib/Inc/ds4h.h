#ifndef DS4H_H
#define DS4H_H

#include "ds4h_types.h"
#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif

#define DS4H_VID_SONY        0x054CU
#define DS4H_PID_DUALSHOCK4  0x05C4U
#define DS4H_EP_IN           0x84U
#define DS4H_EP_OUT          0x03U
#define DS4H_PACKET_SIZE     64U

typedef struct
{
  USBH_HandleTypeDef *phost;
  uint8_t started;
  uint8_t pipe_in;
  uint8_t pipe_out;
  uint8_t submit_pending;
  uint8_t last_urb;
  uint8_t raw_buf[DS4H_PACKET_SIZE];
  uint8_t out_buf[DS4H_PACKET_SIZE];
  uint8_t prev_report[16];
  uint8_t prev_valid;
  uint8_t probe_logged;
  DS4H_LinkStateTypeDef link_state;
  DS4H_StateTypeDef state;
} DS4H_HandleTypeDef;

DS4H_StatusTypeDef DS4H_Init(DS4H_HandleTypeDef *hds4, USBH_HandleTypeDef *phost);
DS4H_StatusTypeDef DS4H_Process(DS4H_HandleTypeDef *hds4);
DS4H_StatusTypeDef DS4H_Reset(DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsTargetDevice(DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsConnected(DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsStreaming(DS4H_HandleTypeDef *hds4);
DS4H_StatusTypeDef DS4H_GetState(DS4H_HandleTypeDef *hds4, DS4H_StateTypeDef *state);
void DS4H_LogState(DS4H_HandleTypeDef *hds4);

#ifdef __cplusplus
}
#endif

#endif
