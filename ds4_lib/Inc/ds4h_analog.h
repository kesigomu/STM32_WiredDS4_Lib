#ifndef DS4H_ANALOG_H
#define DS4H_ANALOG_H

#include "ds4h.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef DS4H_GYRO_LSB_PER_DEG_S
#define DS4H_GYRO_LSB_PER_DEG_S 16.0f
#endif

#ifndef DS4H_ACCEL_LSB_PER_G
#define DS4H_ACCEL_LSB_PER_G 8192.0f
#endif

#ifndef DS4H_STANDARD_GRAVITY
#define DS4H_STANDARD_GRAVITY 9.80665f
#endif

#ifndef DS4H_PI_F
#define DS4H_PI_F 3.14159265358979323846f
#endif

uint8_t DS4H_GetLeftStickX(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_GetLeftStickY(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_GetRightStickX(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_GetRightStickY(const DS4H_HandleTypeDef *hds4);

uint8_t DS4H_GetL2Value(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_GetR2Value(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_GetBatteryLevel(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_GetDPadValue(const DS4H_HandleTypeDef *hds4);

int16_t DS4H_GetGyroX(const DS4H_HandleTypeDef *hds4);
int16_t DS4H_GetGyroY(const DS4H_HandleTypeDef *hds4);
int16_t DS4H_GetGyroZ(const DS4H_HandleTypeDef *hds4);

int16_t DS4H_GetAccelX(const DS4H_HandleTypeDef *hds4);
int16_t DS4H_GetAccelY(const DS4H_HandleTypeDef *hds4);
int16_t DS4H_GetAccelZ(const DS4H_HandleTypeDef *hds4);

float DS4H_GetLeftStickXf(const DS4H_HandleTypeDef *hds4);
float DS4H_GetLeftStickYf(const DS4H_HandleTypeDef *hds4);
float DS4H_GetRightStickXf(const DS4H_HandleTypeDef *hds4);
float DS4H_GetRightStickYf(const DS4H_HandleTypeDef *hds4);
float DS4H_GetL2f(const DS4H_HandleTypeDef *hds4);
float DS4H_GetR2f(const DS4H_HandleTypeDef *hds4);

float DS4H_GetGyroXRadPerSec(const DS4H_HandleTypeDef *hds4);
float DS4H_GetGyroYRadPerSec(const DS4H_HandleTypeDef *hds4);
float DS4H_GetGyroZRadPerSec(const DS4H_HandleTypeDef *hds4);

float DS4H_GetAccelXMs2(const DS4H_HandleTypeDef *hds4);
float DS4H_GetAccelYMs2(const DS4H_HandleTypeDef *hds4);
float DS4H_GetAccelZMs2(const DS4H_HandleTypeDef *hds4);

#ifdef __cplusplus
}
#endif

#endif
