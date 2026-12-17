SET PATH=D:\Browser\ARM\ARMCC\Bin;D;D:\Browser\workbuddy\versions\5.12.3\resources\app.asar.unpacked\cli\vendor\sandbox-center-runtime-kit\shim\safe-bin;C:\Users\10293\.workbuddy\binaries\node\versions\22.23.4-6;C:\Users\10293\.workbuddy\binaries\node\versions\.locks;C:\Users\10293\.workbuddy\binaries\python\versions\3.13.12;C:\Users\10293\.workbuddy\binaries\node\cli-connector-packages;C:\Users\10293\.workbuddy\binaries\python\envs\default\Scripts;C:\Users\10293\.workbuddy\external-packages\pdf-cli;D;D:\Browser\workbuddy\versions\5.12.3\resources\app.asar.unpacked\cli\vendor\sandbox-center-runtime-kit\shim\safe-bin;D:\Browser\workbuddy\versions\5.12.3\resources\vendor\PortableGit\mingw64\bin;D:\Browser\workbuddy\versions\5.12.3\resources\vendor\PortableGit\usr\bin;C:\Users\10293\bin;D:\Browser\workbuddy\versions\5.12.3\resources\app.asar.unpacked\cli\vendor\sandbox-center-runtime-kit\shim\safe-bin;C:\Users\10293\.workbuddy\plugins\cache\workbuddy-builtin\weixinpay\1.11.107\bin;C:\Users\10293\.workbuddy\binaries\node\versions\22.23.4-6;C:\Users\10293\.workbuddy\binaries\node\versions\.locks;C:\Users\10293\.workbuddy\binaries\python\versions\3.13.12;C:\Users\10293\.workbuddy\binaries\node\cli-connector-packages;C:\Users\10293\.workbuddy\binaries\python\envs\default\Scripts;C:\Users\10293\.workbuddy\external-packages\pdf-cli;C:\Users\10293\.workbuddy\binaries\node\versions\22.23.4-6;C:\Users\10293\.workbuddy\binaries\node\versions\.locks;G:\嵌入式\VmPlayer\虚拟机\bin\;%Syst;mRoot%\system32;C:\Windows;C:\Windows\System32\Wbem;C:\Windows\System32\WindowsPowerShell\v1.0\;C:\Windows\System32\OpenSSH\;C:\Program Files (x86)\NVIDIA Corporation\PhysX\Common;C:\Program Files\NVIDIA Corporation\NVIDIA NvDLISR;C:\Program Files\dotnet\;G:\MATLAB  25 12 16\matlab route MATLAB R2025a\runtime\win64;G:\MATLAB  25 12 16\matlab route MATLAB R2025a\bin;D:\Browser\Git\cmd;C:\Users\10293\AppData\Local\Microsoft\WindowsApps;D:\Program Files\软件D盘\Microsoft VS Code\bin;D:\Program Files\软件D盘\Microsoft VS Code\bin\copilot-shim;C:\Users\10293\.workbuddy\binaries\PortableGit\versions\1.3.0\bin;C:\Users\10293\.workbuddy\binaries\PortableGit\versions\1.3.0\usr\bin
SET ARMCC5_ASMOPT=--diag_suppress=9931
SET ARMCC5_CCOPT=--diag_suppress=9931
SET ARMCC5_LINKOPT=--diag_suppress=9931
SET CPU_TYPE=STM32F103ZE
SET CPU_VENDOR=STMicroelectronics
SET UV2_TARGET=代码模板
SET CPU_CLOCK=0x00B71B00
"D:\Browser\ARM\ARMCC\Bin\ArmAsm" --Via "..\..\output\startup_stm32f10x_hd._ia"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\core_cm3.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\system_stm32f10x.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\misc.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\stm32f10x_gpio.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\stm32f10x_rcc.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\stm32f10x_tim.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\stm32f10x_exti.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\stm32f10x_usart.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\main.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\app.config.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\bsp_led.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\bsp_delay.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\bsp_exti.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\bsp_beep.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\bsp_usart.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\bsp_dht11.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\led_task.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\beep_task.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\key_task.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\uart_task.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\dht11_task.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\stm32f10x_it.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\tasks.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\queue.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\list.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\event_groups.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\stream_buffer.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\heap_4.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\port.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmLink" --Via "..\..\Output\DHT11_FreeRTOS.lnp"
"D:\Browser\ARM\ARMCC\Bin\fromelf.exe" "..\..\Output\DHT11_FreeRTOS.axf" --i32combined --output "..\..\Output\DHT11_FreeRTOS.hex"
