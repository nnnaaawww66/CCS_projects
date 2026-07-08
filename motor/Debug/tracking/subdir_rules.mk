################################################################################
# Automatically-generated file. Do not edit!
################################################################################

SHELL = cmd.exe

# Each subdirectory must supply rules for building sources it contributes
tracking/%.o: ../tracking/%.c $(GEN_OPTS) | $(GEN_FILES) $(GEN_MISC_FILES)
	@echo 'Arm Compiler - building file: "$<"'
	"D:/ti/ccs2100/ccs/tools/compiler/ti-cgt-armllvm_5.1.1.LTS/bin/tiarmclang.exe" -c @"device.opt"  -march=thumbv6m -mcpu=cortex-m0plus -mfloat-abi=soft -mlittle-endian -mthumb -O0 -I"D:/ti/Projects/motor/oled" -I"D:/ti/Projects/motor/decoder" -I"D:/ti/Projects/motor/pid" -I"D:/ti/Projects/motor/motor" -I"D:/ti/Projects/motor/tracking" -I"D:/ti/Projects/motor" -I"D:/ti/Projects/motor/Debug" -I"D:/ti/ccs2100/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -I"D:/ti/ccs2100/mspm0_sdk_2_10_00_04/source" -gdwarf-3 -Wall -MMD -MP -MF"tracking/$(basename $(<F)).d_raw" -MT"$(@)"  $(GEN_OPTS__FLAG) -o"$@" "$<"
	@echo 'Finished building: "$<"'
	@echo ' '


