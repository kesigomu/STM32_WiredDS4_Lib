#ifndef DS4H_TYPES_H
#define DS4H_TYPES_H

#include <stdint.h>

typedef enum
{
  DS4H_OK = 0,
  DS4H_ERROR,
  DS4H_BUSY,
  DS4H_TIMEOUT
} DS4H_StatusTypeDef;

typedef enum
{
  DS4H_STATE_DISCONNECTED = 0,
  DS4H_STATE_CONNECTED,
  DS4H_STATE_STREAMING
} DS4H_LinkStateTypeDef;

typedef enum
{
  DS4H_DPAD_UP = 0,
  DS4H_DPAD_UP_RIGHT,
  DS4H_DPAD_RIGHT,
  DS4H_DPAD_DOWN_RIGHT,
  DS4H_DPAD_DOWN,
  DS4H_DPAD_DOWN_LEFT,
  DS4H_DPAD_LEFT,
  DS4H_DPAD_UP_LEFT,
  DS4H_DPAD_NEUTRAL = 8
} DS4H_DPadTypeDef;

enum
{
  DS4H_BUTTON_SQUARE   = (1U << 0),
  DS4H_BUTTON_CROSS    = (1U << 1),
  DS4H_BUTTON_CIRCLE   = (1U << 2),
  DS4H_BUTTON_TRIANGLE = (1U << 3),
  DS4H_BUTTON_L1       = (1U << 4),
  DS4H_BUTTON_R1       = (1U << 5),
  DS4H_BUTTON_L2       = (1U << 6),
  DS4H_BUTTON_R2       = (1U << 7),
  DS4H_BUTTON_SHARE    = (1U << 8),
  DS4H_BUTTON_OPTIONS  = (1U << 9),
  DS4H_BUTTON_L3       = (1U << 10),
  DS4H_BUTTON_R3       = (1U << 11),
  DS4H_BUTTON_PS       = (1U << 12),
  DS4H_BUTTON_TPAD     = (1U << 13)
};

typedef struct
{
  uint8_t lx;
  uint8_t ly;
  uint8_t rx;
  uint8_t ry;
  uint8_t l2;
  uint8_t r2;
  uint16_t buttons;
  uint8_t dpad;
  uint8_t battery;
  int16_t gyro_x;
  int16_t gyro_y;
  int16_t gyro_z;
  int16_t acc_x;
  int16_t acc_y;
  int16_t acc_z;
} DS4H_StateTypeDef;

#endif
