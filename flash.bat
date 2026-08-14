@echo off
setlocal
cd /d %~dp0
"C:\Program Files\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin\STM32_Programmer_CLI.exe" -c port=SWD mode=UR -d build\firmware.elf -v -rst
