SET PATH=D:\Browser\ARM\ARMCC\Bin;G:\嵌入式\VmPlayer\虚拟机\bin\;%Syst;mRoot%\system32;C:\Windows;C:\Windows\System32\Wbem;C:\Windows\System32\WindowsPowerShell\v1.0\;C:\Windows\System32\OpenSSH\;C:\Program Files (x86)\NVIDIA Corporation\PhysX\Common;C:\Program Files\NVIDIA Corporation\NVIDIA NvDLISR;C:\Program Files\dotnet\;G:\MATLAB  25 12 16\matlab route MATLAB R2025a\runtime\win64;G:\MATLAB  25 12 16\matlab route MATLAB R2025a\bin;D:\Browser\Git\cmd;C:\Users\10293\AppData\Local\Microsoft\WindowsApps;D:\Program Files\软件D盘\Microsoft VS Code\bin;D:\Program Files\软件D盘\Microsoft VS Code\bin\copilot-shim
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
"D:\Browser\ARM\ARMCC\Bin\ArmCC" --Via "..\..\output\main.__i"
"D:\Browser\ARM\ARMCC\Bin\ArmLink" --Via "..\..\Output\Taco-11.lnp"
"D:\Browser\ARM\ARMCC\Bin\fromelf.exe" "..\..\Output\Taco-11.axf" --i32combined --output "..\..\Output\Taco-11.hex"
