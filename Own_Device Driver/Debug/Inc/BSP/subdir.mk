################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../Inc/BSP/ds1307.c \
../Inc/BSP/lcd.c 

OBJS += \
./Inc/BSP/ds1307.o \
./Inc/BSP/lcd.o 

C_DEPS += \
./Inc/BSP/ds1307.d \
./Inc/BSP/lcd.d 


# Each subdirectory must supply rules for building sources it contributes
Inc/BSP/%.o Inc/BSP/%.su Inc/BSP/%.cyclo: ../Inc/BSP/%.c Inc/BSP/subdir.mk
	arm-none-eabi-gcc "$<" -mcpu=cortex-m0 -std=gnu11 -g3 -DDEBUG -DSTM32 -DSTM32F0 -DSTM32F072RBTx -DNUCLEO_F072RB -c -I"C:/Users/HP/Desktop/C_Test Workspac/Stm_Test/Own_Device Driver/Inc/BSP" -I"C:/Users/HP/Desktop/C_Test Workspac/Stm_Test/Own_Device Driver/Drivers/Inc" -I../Inc -O0 -ffunction-sections -fdata-sections -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Inc-2f-BSP

clean-Inc-2f-BSP:
	-$(RM) ./Inc/BSP/ds1307.cyclo ./Inc/BSP/ds1307.d ./Inc/BSP/ds1307.o ./Inc/BSP/ds1307.su ./Inc/BSP/lcd.cyclo ./Inc/BSP/lcd.d ./Inc/BSP/lcd.o ./Inc/BSP/lcd.su

.PHONY: clean-Inc-2f-BSP

