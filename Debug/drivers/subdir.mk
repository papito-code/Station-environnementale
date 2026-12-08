################################################################################
# Automatically-generated file. Do not edit!
################################################################################

# Add inputs and outputs from these tool invocations to the build variables 
C_SRCS += \
../drivers/fsl_clock.c \
../drivers/fsl_common.c \
../drivers/fsl_gpio.c \
../drivers/fsl_lpuart.c \
../drivers/fsl_smc.c 

C_DEPS += \
./drivers/fsl_clock.d \
./drivers/fsl_common.d \
./drivers/fsl_gpio.d \
./drivers/fsl_lpuart.d \
./drivers/fsl_smc.d 

OBJS += \
./drivers/fsl_clock.o \
./drivers/fsl_common.o \
./drivers/fsl_gpio.o \
./drivers/fsl_lpuart.o \
./drivers/fsl_smc.o 


# Each subdirectory must supply rules for building sources it contributes
drivers/%.o: ../drivers/%.c drivers/subdir.mk
	@echo 'Building file: $<'
	@echo 'Invoking: MCU C Compiler'
	arm-none-eabi-gcc -std=gnu99 -D__REDLIB__ -DCPU_MKL28Z512VLL7 -DCPU_MKL28Z512VLL7_cm0plus -DFRDM_KL28Z -DFREEDOM -DFSL_RTOS_FREE_RTOS -DSDK_DEBUGCONSOLE=1 -DCR_INTEGER_PRINTF -DPRINTF_FLOAT_ENABLE=0 -D__MCUXPRESSO -D__USE_CMSIS -DDEBUG -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\source" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\drivers" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\amazon-freertos\include" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\amazon-freertos\FreeRTOS\portable" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\device" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\utilities" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\component\uart" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\component\serial_manager" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\component\lists" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\CMSIS" -I"C:\Users\Abdramane\Documents\MCUXpressoIDE_25.6.136\workspace\Projet_Station_Env\board" -O0 -fno-common -g3 -gdwarf-4 -Wall -c  -ffunction-sections  -fdata-sections  -ffreestanding  -fno-builtin -fmerge-constants -fmacro-prefix-map="$(<D)/"= -mcpu=cortex-m0plus -mthumb -D__REDLIB__ -fstack-usage -specs=redlib.specs -MMD -MP -MF"$(@:%.o=%.d)" -MT"$(@:%.o=%.o)" -MT"$(@:%.o=%.d)" -o "$@" "$<"
	@echo 'Finished building: $<'
	@echo ' '


clean: clean-drivers

clean-drivers:
	-$(RM) ./drivers/fsl_clock.d ./drivers/fsl_clock.o ./drivers/fsl_common.d ./drivers/fsl_common.o ./drivers/fsl_gpio.d ./drivers/fsl_gpio.o ./drivers/fsl_lpuart.d ./drivers/fsl_lpuart.o ./drivers/fsl_smc.d ./drivers/fsl_smc.o

.PHONY: clean-drivers

