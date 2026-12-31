TARGET    := motor-control-examples
BUILD_DIR := build
PREFIX    ?= arm-none-eabi-

CC	  		   := $(PREFIX)gcc 
OBJCOPY 	   := $(PREFIX)objcopy
SIZE		   := $(PREFIX)size 
RM			   := rm -r 
FILE 		   := file 

C_SOURCES := $(shell find src/ -type f -name '*.c')
C_SOURCES += $(shell find libs/STM32G4xx_HAL_Driver -type f -name '*.c')

INC_DIRS := $(shell find src -type d)
INCLUDES := $(addprefix -I,$(INC_DIRS))

INCLUDES += -Ilibs/CMSIS/Device/ST/STM32G4xx/Include
INCLUDES += -Ilibs/STM32G4xx_HAL_Driver/Inc 
INCLUDES += -Ilibs/CMSIS/Include

include libs/motor-control-lib/motor-control-lib.mk
C_SOURCES += $(MCL_SOURCES)
INCLUDES  += $(MCL_INCLUDES)

# INCLUDES := \
# 	-Isrc/board/adc   					     \
# 	-Isrc/board/clock 					     \
# 	-Isrc/board/cordic					     \
# 	-Isrc/board/dac   					     \
# 	-Isrc/board/gpio  					     \
# 	-Isrc/board/i2c   					     \
# 	-Isrc/board/timer 					     \
# 	-Isrc/board/usart 					     \
# 	-Isrc/board		  					     \
# 	-Ilibs/CMSIS/Device/ST/STM32G4xx/Include \
# 	-Ilibs/CMSIS/Device/Include 			 \
# 	-Ilibs/STM32G4xx_HAL_Driver/Inc/         \

ASM_SOURCES := startup/startup_stm32g473ceux.s
	
DEFS := -DDEBUG -DUSE_HAL_DRIVER -DSTM32G473xx

OPT ?= -O2

CORTEX_FLAGS := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

CFLAGS  := $(CORTEX_FLAGS) -std=gnu11 -g3 $(DEFS) $(INCLUDES) $(OPT) \
           -ffunction-sections -fdata-sections -Wall -fstack-usage \
           --specs=nano.specs -MMD -MP

ASFLAGS := $(CORTEX_FLAGS) -g3 -DDEBUG -x assembler-with-cpp --specs=nano.specs -MMD -MP

LDSCRIPT := startup/STM32G473CEUX_FLASH.ld

LDFLAGS  := $(CORTEX_FLAGS) -T$(LDSCRIPT) --specs=nosys.specs --specs=nano.specs \
            -Wl,-Map=$(BUILD_DIR)/$(TARGET).map -Wl,--gc-sections -static \
            -u _printf_float -Wl,--start-group -lc -lm -Wl,--end-group

OBJECTS := $(addprefix $(BUILD_DIR)/,$(C_SOURCES:.c=.o) $(ASM_SOURCES:.s=.o))

.PHONY: all clean flash size install

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).hex $(BUILD_DIR)/$(TARGET).bin size

$(BUILD_DIR)/%.o: %.c Makefile
	@mkdir -p $(dir $@)
	@$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.s Makefile
	@mkdir -p $(dir $@)
	@$(CC) $(ASFLAGS) -c $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJECTS) $(LDSCRIPT) Makefile
	@$(CC) $(OBJECTS) $(LDFLAGS) -o $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf
	@$(OBJCOPY) -O ihex $< $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf
	@$(OBJCOPY) -O binary $< $@

size: $(BUILD_DIR)/$(TARGET).elf
	@$(SIZE) $<

flash: $(BUILD_DIR)/$(TARGET).bin
	st-flash --reset write $< 0x08000000

install: $(BUILD_DIR)/$(TARGET).bin
	"$(OWN_CUBE_PROGRAMMER_FILE_PATH)" -c port=SWD mode=UR -w "$(BUILD_DIR)/$(TARGET).bin" 0x08000000 -v -rst
clean:
	rm -rf $(BUILD_DIR)

-include $(OBJECTS:.o=.d)
