#include "main.h"
#include "ds4h.h"
#include "ds4h_port.h"
#include "ds4h_buttons.h"
#include "ds4h_analog.h"
#include "ds4h_output.h"

USBH_HandleTypeDef hUSBHost;
UART_HandleTypeDef huart3;
DS4H_HandleTypeDef hds4;

void uart_log(const char *s)
{
  DS4H_Port_Log(s);
}

static void SystemClock_Config(void);
static void MX_USART3_UART_Init(void);
static void MX_GPIO_Init(void);
static void USBH_UserProcess(USBH_HandleTypeDef *phost, uint8_t id);
static void delay_ms(uint32_t ms);
static void log_host_snapshot(USBH_HandleTypeDef *phost, const char *tag);
static void log_interface_snapshot(USBH_HandleTypeDef *phost);
static void run_output_demo(void);
static uint8_t output_changed(const DS4H_OutputStateTypeDef *a, const DS4H_OutputStateTypeDef *b);

int main(void)
{
  uint32_t last_log = 0;

  HAL_Init();
  SystemClock_Config();
  MX_GPIO_Init();
  MX_USART3_UART_Init();

  DS4H_Port_Log("USB host detect sample booted\n");
  DS4H_Port_Log("Waiting for USB device...\n");
  DS4H_Port_Log("Demo: O=red X=green Square=magenta Triangle=yellow DPad=color L2/R2=rumble PS=off\n");

  USBH_Init(&hUSBHost, USBH_UserProcess, 0);
  USBH_RegisterClass(&hUSBHost, USBH_HID_CLASS);
  USBH_Start(&hUSBHost);
  DS4H_Init(&hds4, &hUSBHost);

  while (1)
  {
    USBH_Process(&hUSBHost);

    if (DS4H_Process(&hds4) == DS4H_OK)
    {
      DS4H_LogState(&hds4);
      run_output_demo();
    }

    if ((HAL_GetTick() - last_log) >= 1000U)
    {
      last_log = HAL_GetTick();
      log_host_snapshot(&hUSBHost, "tick");
      log_interface_snapshot(&hUSBHost);
    }

    delay_ms(10U);
  }
}

static void run_output_demo(void)
{
  static uint8_t initialized = 0U;
  static DS4H_OutputStateTypeDef prev;
  DS4H_OutputStateTypeDef out;

  DS4H_OutputStateInit(&out);

  if (!initialized)
  {
    DS4H_OutputStateInit(&prev);
    initialized = 1U;
  }

  out.lightbar_blue = 0x40U;

  if (DS4H_IsCirclePressed(&hds4))
  {
    out.lightbar_red = 0xFFU;
    out.lightbar_green = 0x00U;
    out.lightbar_blue = 0x00U;
  }
  else if (DS4H_IsCrossPressed(&hds4))
  {
    out.lightbar_red = 0x00U;
    out.lightbar_green = 0xFFU;
    out.lightbar_blue = 0x00U;
  }
  else if (DS4H_IsSquarePressed(&hds4))
  {
    out.lightbar_red = 0xFFU;
    out.lightbar_green = 0x00U;
    out.lightbar_blue = 0x80U;
  }
  else if (DS4H_IsTrianglePressed(&hds4))
  {
    out.lightbar_red = 0xFFU;
    out.lightbar_green = 0xC0U;
    out.lightbar_blue = 0x00U;
  }
  else if (DS4H_IsDPadUpPressed(&hds4))
  {
    out.lightbar_red = 0xFFU;
    out.lightbar_green = 0xFFU;
    out.lightbar_blue = 0xFFU;
  }
  else if (DS4H_IsDPadDownPressed(&hds4))
  {
    out.lightbar_red = 0x00U;
    out.lightbar_green = 0x00U;
    out.lightbar_blue = 0xFFU;
  }
  else if (DS4H_IsDPadLeftPressed(&hds4))
  {
    out.lightbar_red = 0x00U;
    out.lightbar_green = 0xFFU;
    out.lightbar_blue = 0xFFU;
  }
  else if (DS4H_IsDPadRightPressed(&hds4))
  {
    out.lightbar_red = 0xFFU;
    out.lightbar_green = 0x80U;
    out.lightbar_blue = 0x00U;
  }

  if (DS4H_IsL1Pressed(&hds4) || DS4H_IsR1Pressed(&hds4))
  {
    out.flash_on_time = 0x10U;
    out.flash_off_time = 0x10U;
  }

  out.rumble_small = DS4H_GetL2Value(&hds4);
  out.rumble_big = DS4H_GetR2Value(&hds4);

  if (DS4H_IsPSPressed(&hds4))
  {
    out.rumble_small = 0U;
    out.rumble_big = 0U;
    out.lightbar_red = 0U;
    out.lightbar_green = 0U;
    out.lightbar_blue = 0U;
    out.flash_on_time = 0U;
    out.flash_off_time = 0U;
  }

  if (output_changed(&out, &prev))
  {
    if (DS4H_SetOutputState(&hds4, &out) == DS4H_OK)
    {
      prev = out;
      DS4H_Port_Log("Demo output updated\n");
    }
  }
}

static uint8_t output_changed(const DS4H_OutputStateTypeDef *a, const DS4H_OutputStateTypeDef *b)
{
  if ((a->rumble_small != b->rumble_small) ||
      (a->rumble_big != b->rumble_big) ||
      (a->lightbar_red != b->lightbar_red) ||
      (a->lightbar_green != b->lightbar_green) ||
      (a->lightbar_blue != b->lightbar_blue) ||
      (a->flash_on_time != b->flash_on_time) ||
      (a->flash_off_time != b->flash_off_time))
  {
    return 1U;
  }
  return 0U;
}

static void USBH_UserProcess(USBH_HandleTypeDef *phost, uint8_t id)
{
  switch (id)
  {
    case HOST_USER_CONNECTION:
      DS4H_Port_Log("USB device connected\n");
      log_host_snapshot(phost, "connection");
      break;

    case HOST_USER_DISCONNECTION:
      DS4H_Port_Log("USB device disconnected\n");
      log_host_snapshot(phost, "disconnection");
      DS4H_Reset(&hds4);
      break;

    case HOST_USER_CLASS_ACTIVE:
      DS4H_Port_Log("USB HID class active\n");
      log_host_snapshot(phost, "class_active");
      break;

    case HOST_USER_SELECT_CONFIGURATION:
      DS4H_Port_Log("USB select configuration\n");
      log_host_snapshot(phost, "select_cfg");
      break;

    default:
      break;
  }
}

static void log_host_snapshot(USBH_HandleTypeDef *phost, const char *tag)
{
  DS4H_Port_Log("["); DS4H_Port_Log(tag); DS4H_Port_Log("] gState=0x"); DS4H_Port_LogHex8((uint8_t)phost->gState);
  DS4H_Port_Log(" EnumState=0x"); DS4H_Port_LogHex8((uint8_t)phost->EnumState);
  DS4H_Port_Log(" Class=0x"); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[0].bInterfaceClass);
  DS4H_Port_Log(" VID=0x"); DS4H_Port_LogHex16(phost->device.DevDesc.idVendor);
  DS4H_Port_Log(" PID=0x"); DS4H_Port_LogHex16(phost->device.DevDesc.idProduct);
  DS4H_Port_Log(" Addr=0x"); DS4H_Port_LogHex8(phost->device.address);
  DS4H_Port_Log(" ClassNum=0x"); DS4H_Port_LogHex8(phost->ClassNumber);
  DS4H_Port_Log(" ActiveClass="); DS4H_Port_Log((phost->pActiveClass != NULL) ? "Y" : "N");
  DS4H_Port_Log("\n");
}

static void log_interface_snapshot(USBH_HandleTypeDef *phost)
{
  uint8_t i, e;
  for (i = 0; i < USBH_MAX_NUM_INTERFACES; i++)
  {
    if (phost->device.CfgDesc.Itf_Desc[i].bLength == 0U) continue;
    DS4H_Port_Log("IF#"); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[i].bInterfaceNumber);
    DS4H_Port_Log(" Alt="); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[i].bAlternateSetting);
    DS4H_Port_Log(" Class="); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[i].bInterfaceClass);
    DS4H_Port_Log(" Sub="); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[i].bInterfaceSubClass);
    DS4H_Port_Log(" Proto="); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[i].bInterfaceProtocol);
    DS4H_Port_Log(" EPs="); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[i].bNumEndpoints);
    DS4H_Port_Log("\n");

    for (e = 0; e < phost->device.CfgDesc.Itf_Desc[i].bNumEndpoints && e < USBH_MAX_NUM_ENDPOINTS; e++)
    {
      DS4H_Port_Log("  EP addr="); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[i].Ep_Desc[e].bEndpointAddress);
      DS4H_Port_Log(" attr="); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[i].Ep_Desc[e].bmAttributes);
      DS4H_Port_Log(" mps=0x"); DS4H_Port_LogHex16(phost->device.CfgDesc.Itf_Desc[i].Ep_Desc[e].wMaxPacketSize);
      DS4H_Port_Log(" intv="); DS4H_Port_LogHex8(phost->device.CfgDesc.Itf_Desc[i].Ep_Desc[e].bInterval);
      DS4H_Port_Log("\n");
    }
  }
}

static void MX_GPIO_Init(void)
{
  __HAL_RCC_GPIOD_CLK_ENABLE();
}

static void MX_USART3_UART_Init(void)
{
  __HAL_RCC_USART3_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  GPIO_InitStruct.Pin = GPIO_PIN_8 | GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_AF_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
  GPIO_InitStruct.Alternate = GPIO_AF7_USART3;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart3) != HAL_OK) Error_Handler();
}

static void delay_ms(uint32_t ms)
{
  HAL_Delay(ms);
}

static void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_BYPASS;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 8;
  RCC_OscInitStruct.PLL.PLLN = 360;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  RCC_OscInitStruct.PLL.PLLR = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK) Error_Handler();
  if (HAL_PWREx_EnableOverDrive() != HAL_OK) Error_Handler();

  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_CK48;
  PeriphClkInitStruct.PLLSAI.PLLSAIM = 8;
  PeriphClkInitStruct.PLLSAI.PLLSAIN = 384;
  PeriphClkInitStruct.PLLSAI.PLLSAIP = RCC_PLLSAIP_DIV8;
  PeriphClkInitStruct.Clk48ClockSelection = RCC_CK48CLKSOURCE_PLLSAIP;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK) Error_Handler();

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;
  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK) Error_Handler();
}

void Error_Handler(void)
{
  while (1) {}
}
