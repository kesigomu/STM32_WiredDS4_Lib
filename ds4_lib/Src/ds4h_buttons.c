#include "ds4h_buttons.h"

static uint8_t DS4H_IsDPadDir(const DS4H_HandleTypeDef *hds4, uint8_t dir)
{
  if (hds4 == 0) return 0U;
  return (hds4->state.dpad == dir) ? 1U : 0U;
}

uint8_t DS4H_ButtonPressed(const DS4H_StateTypeDef *state, uint16_t button_mask)
{
  if (state == 0) return 0U;
  return ((state->buttons & button_mask) != 0U) ? 1U : 0U;
}

uint8_t DS4H_IsSquarePressed(const DS4H_HandleTypeDef *hds4)   { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_SQUARE) : 0U; }
uint8_t DS4H_IsCrossPressed(const DS4H_HandleTypeDef *hds4)    { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_CROSS) : 0U; }
uint8_t DS4H_IsCirclePressed(const DS4H_HandleTypeDef *hds4)   { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_CIRCLE) : 0U; }
uint8_t DS4H_IsTrianglePressed(const DS4H_HandleTypeDef *hds4) { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_TRIANGLE) : 0U; }

uint8_t DS4H_IsL1Pressed(const DS4H_HandleTypeDef *hds4) { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_L1) : 0U; }
uint8_t DS4H_IsR1Pressed(const DS4H_HandleTypeDef *hds4) { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_R1) : 0U; }
uint8_t DS4H_IsL2Pressed(const DS4H_HandleTypeDef *hds4) { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_L2) : 0U; }
uint8_t DS4H_IsR2Pressed(const DS4H_HandleTypeDef *hds4) { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_R2) : 0U; }
uint8_t DS4H_IsL3Pressed(const DS4H_HandleTypeDef *hds4) { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_L3) : 0U; }
uint8_t DS4H_IsR3Pressed(const DS4H_HandleTypeDef *hds4) { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_R3) : 0U; }

uint8_t DS4H_IsSharePressed(const DS4H_HandleTypeDef *hds4)    { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_SHARE) : 0U; }
uint8_t DS4H_IsOptionsPressed(const DS4H_HandleTypeDef *hds4)  { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_OPTIONS) : 0U; }
uint8_t DS4H_IsPSPressed(const DS4H_HandleTypeDef *hds4)       { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_PS) : 0U; }
uint8_t DS4H_IsTouchPadPressed(const DS4H_HandleTypeDef *hds4) { return (hds4 != 0) ? DS4H_ButtonPressed(&hds4->state, DS4H_BUTTON_TPAD) : 0U; }

uint8_t DS4H_IsDPadUpPressed(const DS4H_HandleTypeDef *hds4)        { return DS4H_IsDPadDir(hds4, DS4H_DPAD_UP); }
uint8_t DS4H_IsDPadUpRightPressed(const DS4H_HandleTypeDef *hds4)   { return DS4H_IsDPadDir(hds4, DS4H_DPAD_UP_RIGHT); }
uint8_t DS4H_IsDPadRightPressed(const DS4H_HandleTypeDef *hds4)     { return DS4H_IsDPadDir(hds4, DS4H_DPAD_RIGHT); }
uint8_t DS4H_IsDPadDownRightPressed(const DS4H_HandleTypeDef *hds4) { return DS4H_IsDPadDir(hds4, DS4H_DPAD_DOWN_RIGHT); }
uint8_t DS4H_IsDPadDownPressed(const DS4H_HandleTypeDef *hds4)      { return DS4H_IsDPadDir(hds4, DS4H_DPAD_DOWN); }
uint8_t DS4H_IsDPadDownLeftPressed(const DS4H_HandleTypeDef *hds4)  { return DS4H_IsDPadDir(hds4, DS4H_DPAD_DOWN_LEFT); }
uint8_t DS4H_IsDPadLeftPressed(const DS4H_HandleTypeDef *hds4)      { return DS4H_IsDPadDir(hds4, DS4H_DPAD_LEFT); }
uint8_t DS4H_IsDPadUpLeftPressed(const DS4H_HandleTypeDef *hds4)    { return DS4H_IsDPadDir(hds4, DS4H_DPAD_UP_LEFT); }
uint8_t DS4H_IsDPadNeutral(const DS4H_HandleTypeDef *hds4)          { return DS4H_IsDPadDir(hds4, DS4H_DPAD_NEUTRAL); }
