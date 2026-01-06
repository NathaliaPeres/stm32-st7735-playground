################################################################################
# Automatically-generated file. Do not edit!
# Toolchain: GNU Tools for STM32 (13.3.rel1)
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
CPP_SRCS += \
../Core/Src/Logic/DisplayDriver.cpp \
../Core/Src/Logic/DisplayRenderer.cpp 

OBJS += \
./Core/Src/Logic/DisplayDriver.o \
./Core/Src/Logic/DisplayRenderer.o 

CPP_DEPS += \
./Core/Src/Logic/DisplayDriver.d \
./Core/Src/Logic/DisplayRenderer.d 


# Each subdirectory must supply rules for building sources it contributes
Core/Src/Logic/%.o Core/Src/Logic/%.su Core/Src/Logic/%.cyclo: ../Core/Src/Logic/%.cpp Core/Src/Logic/subdir.mk
	arm-none-eabi-g++ "$<" -mcpu=cortex-m3 -std=gnu++14 -g3 -DDEBUG -DUSE_HAL_DRIVER -DSTM32F103xB -c -I../Core/Inc -I../Drivers/STM32F1xx_HAL_Driver/Inc/Legacy -I../Drivers/STM32F1xx_HAL_Driver/Inc -I../Drivers/CMSIS/Device/ST/STM32F1xx/Include -I../Drivers/CMSIS/Include -I"C:/Users/manza/Desktop/Pastas/trabalhos/MiniTela/lib/st7735" -I"C:/Users/manza/Desktop/Pastas/trabalhos/MiniTela/Core/Src/Hal" -I"C:/Users/manza/Desktop/Pastas/trabalhos/MiniTela/Core/Src/Logic" -O0 -ffunction-sections -fdata-sections -fno-exceptions -fno-rtti -fno-use-cxa-atexit -Wall -fstack-usage -fcyclomatic-complexity -MMD -MP -MF"$(@:%.o=%.d)" -MT"$@" --specs=nano.specs -mfloat-abi=soft -mthumb -o "$@"

clean: clean-Core-2f-Src-2f-Logic

clean-Core-2f-Src-2f-Logic:
	-$(RM) ./Core/Src/Logic/DisplayDriver.cyclo ./Core/Src/Logic/DisplayDriver.d ./Core/Src/Logic/DisplayDriver.o ./Core/Src/Logic/DisplayDriver.su ./Core/Src/Logic/DisplayRenderer.cyclo ./Core/Src/Logic/DisplayRenderer.d ./Core/Src/Logic/DisplayRenderer.o ./Core/Src/Logic/DisplayRenderer.su

.PHONY: clean-Core-2f-Src-2f-Logic

