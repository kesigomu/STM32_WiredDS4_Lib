#include "ds4h_analog.h"

static float DS4H_NormalizeStick(uint8_t v)
{
  float f = ((float)v - 128.0f) / 127.0f;
  if (f > 1.0f) f = 1.0f;
  if (f < -1.0f) f = -1.0f;
  return f;
}

static float DS4H_NormalizeTrigger(uint8_t v)
{
  return ((float)v) / 255.0f;
}

static float DS4H_RawGyroToRadPerSec(int16_t raw)
{
  return (((float)raw) / DS4H_GYRO_LSB_PER_DEG_S) * (DS4H_PI_F / 180.0f);
}

static float DS4H_RawAccelToMs2(int16_t raw)
{
  return (((float)raw) / DS4H_ACCEL_LSB_PER_G) * DS4H_STANDARD_GRAVITY;
}

uint8_t DS4H_GetLeftStickX(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.lx : 0U;
}

uint8_t DS4H_GetLeftStickY(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.ly : 0U;
}

uint8_t DS4H_GetRightStickX(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.rx : 0U;
}

uint8_t DS4H_GetRightStickY(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.ry : 0U;
}

uint8_t DS4H_GetL2Value(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.l2 : 0U;
}

uint8_t DS4H_GetR2Value(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.r2 : 0U;
}

uint8_t DS4H_GetBatteryLevel(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.battery : 0U;
}

uint8_t DS4H_GetDPadValue(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.dpad : 0U;
}

int16_t DS4H_GetGyroX(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.gyro_x : 0;
}

int16_t DS4H_GetGyroY(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.gyro_y : 0;
}

int16_t DS4H_GetGyroZ(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.gyro_z : 0;
}

int16_t DS4H_GetAccelX(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.acc_x : 0;
}

int16_t DS4H_GetAccelY(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.acc_y : 0;
}

int16_t DS4H_GetAccelZ(const DS4H_HandleTypeDef *hds4)
{
  return (hds4 != 0) ? hds4->state.acc_z : 0;
}

float DS4H_GetLeftStickXf(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_NormalizeStick(DS4H_GetLeftStickX(hds4));
}

float DS4H_GetLeftStickYf(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_NormalizeStick(DS4H_GetLeftStickY(hds4));
}

float DS4H_GetRightStickXf(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_NormalizeStick(DS4H_GetRightStickX(hds4));
}

float DS4H_GetRightStickYf(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_NormalizeStick(DS4H_GetRightStickY(hds4));
}

float DS4H_GetL2f(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_NormalizeTrigger(DS4H_GetL2Value(hds4));
}

float DS4H_GetR2f(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_NormalizeTrigger(DS4H_GetR2Value(hds4));
}

float DS4H_GetGyroXRadPerSec(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_RawGyroToRadPerSec(DS4H_GetGyroX(hds4));
}

float DS4H_GetGyroYRadPerSec(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_RawGyroToRadPerSec(DS4H_GetGyroY(hds4));
}

float DS4H_GetGyroZRadPerSec(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_RawGyroToRadPerSec(DS4H_GetGyroZ(hds4));
}

float DS4H_GetAccelXMs2(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_RawAccelToMs2(DS4H_GetAccelX(hds4));
}

float DS4H_GetAccelYMs2(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_RawAccelToMs2(DS4H_GetAccelY(hds4));
}

float DS4H_GetAccelZMs2(const DS4H_HandleTypeDef *hds4)
{
  return DS4H_RawAccelToMs2(DS4H_GetAccelZ(hds4));
}
