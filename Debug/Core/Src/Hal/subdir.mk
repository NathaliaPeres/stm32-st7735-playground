################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Core/Src/Hal/SPIHal.cpp 

OBJS += \
./Core/Src/Hal/SPIHal.o 

CPP_DEPS += \
./Core/Src/Hal/SPIHal.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/Hal/%.o Core/Src/Hal/%.su Core/Src/Hal/%.cyclo: ../Core/Src/Hal/%.cpp Core/Src/Hal/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m3 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/manza/Desktop/Pastas/trabalhos/MiniTela/lib/st7735" -I"C:/Users/manza/Desktop/Pastas/trabalhos/MiniTela/Core/Src/Hal" -I"C:/Users/manza/Desktop/Pastas/trabalhos/MiniTela/Core/Src/Logic" -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-Hal

clean-Core-2f-Src-2f-Hal:
	-$(RM) ./Core/Src/Hal/SPIHal.cyclo ./Core/Src/Hal/SPIHal.d ./Core/Src/Hal/SPIHal.o ./Core/Src/Hal/SPIHal.su

.PHONY: clean-Core-2f-Src-2f-Hal

