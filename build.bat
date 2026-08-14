@echo off
setlocal
cd /d %~dp0
if not exist build mkdir build
set FW=C:\Users\ishikawa-open\STM32Cube\Repository\STM32Cube_FW_F4_V1.28.3
set GCC=C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\14.2 rel1\bin
set CFLAGS=-mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -DUSE_HAL_DRIVER -DSTM32F446xx -IInc -Ids4_lib\Inc -I%FW%\Drivers\CMSIS\Device\ST\STM32F4xx\Include -I%FW%\Drivers\CMSIS\Include -I%FW%\Drivers\STM32F4xx_HAL_Driver\Inc -I%FW%\Middlewares\ST\STM32_USB_Host_Library\Core\Inc -I%FW%\Middlewares\ST\STM32_USB_Host_Library\Class\HID\Inc -O0 -g3 -ffunction-sections -fdata-sections -Wall -Wno-unused-parameter
set SRCS=Src\main.c Src\usbh_conf.c Src\stm32f4xx_it.c Src\sysmem.c ds4_lib\Src\ds4h.c ds4_lib\Src\ds4h_port.c ds4_lib\Src\ds4h_buttons.c ds4_lib\Src\ds4h_analog.c ds4_lib\Src\ds4h_output.c ^
 %FW%\Projects\STM32F446ZE-Nucleo\Applications\USB_Host\HID_Standalone\Src\system_stm32f4xx.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_cortex.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_dma.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_flash.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_flash_ex.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_gpio.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_hcd.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_pcd.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_pcd_ex.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_pwr.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_pwr_ex.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_rcc.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_rcc_ex.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_hal_uart.c ^
 %FW%\Drivers\STM32F4xx_HAL_Driver\Src\stm32f4xx_ll_usb.c ^
 %FW%\Middlewares\ST\STM32_USB_Host_Library\Core\Src\usbh_core.c ^
 %FW%\Middlewares\ST\STM32_USB_Host_Library\Core\Src\usbh_ctlreq.c ^
 %FW%\Middlewares\ST\STM32_USB_Host_Library\Core\Src\usbh_ioreq.c ^
 %FW%\Middlewares\ST\STM32_USB_Host_Library\Core\Src\usbh_pipes.c ^
 patched_usb_host\usbh_hid.c ^
 %FW%\Middlewares\ST\STM32_USB_Host_Library\Class\HID\Src\usbh_hid_keybd.c ^
 %FW%\Middlewares\ST\STM32_USB_Host_Library\Class\HID\Src\usbh_hid_mouse.c
for %%f in (%SRCS%) do (
  "%GCC%\arm-none-eabi-gcc.exe" %CFLAGS% -c "%%f" -o "build\%%~nf.o" || exit /b 1
)
"%GCC%\arm-none-eabi-gcc.exe" -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -T "%FW%\Projects\STM32F446ZE-Nucleo\Applications\USB_Host\HID_Standalone\STM32CubeIDE\STM32F446ZETX_FLASH.ld" "%FW%\Projects\STM32F446ZE-Nucleo\Applications\USB_Host\HID_Standalone\STM32CubeIDE\Application\Startup\startup_stm32f446zetx.s" build\*.o -Wl,--gc-sections -Wl,-Map=build\firmware.map -o build\firmware.elf || exit /b 1
"%GCC%\arm-none-eabi-objcopy.exe" -O binary build\firmware.elf build\firmware.bin || exit /b 1
"%GCC%\arm-none-eabi-size.exe" build\firmware.elf
