#ifndef DS4H_BUTTONS_H
#define DS4H_BUTTONS_H

#include "ds4h.h"

#ifdef __cplusplus
extern "C" {
#endif

uint8_t DS4H_ButtonPressed(const DS4H_StateTypeDef *state, uint16_t button_mask);

uint8_t DS4H_IsSquarePressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsCrossPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsCirclePressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsTrianglePressed(const DS4H_HandleTypeDef *hds4);

uint8_t DS4H_IsL1Pressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsR1Pressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsL2Pressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsR2Pressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsL3Pressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsR3Pressed(const DS4H_HandleTypeDef *hds4);

uint8_t DS4H_IsSharePressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsOptionsPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsPSPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsTouchPadPressed(const DS4H_HandleTypeDef *hds4);

uint8_t DS4H_IsDPadUpPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsDPadUpRightPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsDPadRightPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsDPadDownRightPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsDPadDownPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsDPadDownLeftPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsDPadLeftPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsDPadUpLeftPressed(const DS4H_HandleTypeDef *hds4);
uint8_t DS4H_IsDPadNeutral(const DS4H_HandleTypeDef *hds4);

#ifdef __cplusplus
}
#endif

#endif
