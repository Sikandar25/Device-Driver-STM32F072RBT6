################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Src/Button_Bink.c \
../Src/syscalls.c \
../Src/sysmem.c 

OBJS += \
./Src/Button_Bink.o \
./Src/syscalls.o \
./Src/sysmem.o 

C_DEPS += \
./Src/Button_Bink.d \
./Src/syscalls.d \
./Src/sysmem.d 


# Each subdirectory must supply rules for building sources it contributes
Src/%.o Src/%.su Src/%.cyclo: ../Src/%.c Src/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F0 -DSTM32F072RBTx -DNUCLEO_F072RB -c -I"C:/Users/HP/Desktop/C_Test Workspac/Stm_Test/Own_Device Driver/Inc/BSP" -I"C:/Users/HP/Desktop/C_Test Workspac/Stm_Test/Own_Device Driver/Drivers/Inc" -I../Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Src

clean-Src:
	-$(RM) ./Src/Button_Bink.cyclo ./Src/Button_Bink.d ./Src/Button_Bink.o ./Src/Button_Bink.su ./Src/syscalls.cyclo ./Src/syscalls.d ./Src/syscalls.o ./Src/syscalls.su ./Src/sysmem.cyclo ./Src/sysmem.d ./Src/sysmem.o ./Src/sysmem.su

.PHONY: clean-Src

