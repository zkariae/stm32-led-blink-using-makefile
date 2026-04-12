##############################################################
# Makefile — STM32F407VGT Discovery LED Blink
# Toolchain : arm-none-eabi-gcc
# Author    : z_benakka193
##############################################################

##############################################################
# TOOLCHAIN
##############################################################
CC      = arm-none-eabi-gcc
AS      = arm-none-eabi-gcc -x assembler-with-cpp
LD      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size
RM      = rm -rf
MKDIR   = mkdir -p

##############################################################
# PROJECT
##############################################################
TARGET  = led_blink
BUILD   ?= release

##############################################################
# DIRECTORIES
##############################################################
SRC_DIR  = src
INC_DIR  = include
LNK_DIR  = linker
OBJ_DIR  = build/obj
BIN_DIR  = build/bin

##############################################################
# SOURCE FILES
##############################################################
C_SRCS   = $(wildcard $(SRC_DIR)/*.c)
ASM_SRCS = $(wildcard $(SRC_DIR)/*.s)

##############################################################
# OBJECT FILES
##############################################################
C_OBJS   = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(C_SRCS))
ASM_OBJS = $(patsubst $(SRC_DIR)/%.s, $(OBJ_DIR)/%.o, $(ASM_SRCS))
OBJS     = $(C_OBJS) $(ASM_OBJS)
DEPS     = $(OBJS:.o=.d)

##############################################################
# CPU / ARCH FLAGS
##############################################################
CPU   = -mcpu=cortex-m4
FPU   = -mfpu=fpv4-sp-d16  
FLOAT = -mfloat-abi=hard
ARCH  = $(CPU) $(FPU) $(FLOAT) -mthumb

##############################################################
# COMPILER FLAGS
##############################################################
CFLAGS  = $(ARCH)
CFLAGS += -Wall -Wextra
CFLAGS += -fdata-sections -ffunction-sections
CFLAGS += -MMD -MP
CFLAGS += -I$(INC_DIR)
CFLAGS += -DSTM32F407xx

ifeq ($(BUILD), debug)
    CFLAGS += -g3 -O0 -DDEBUG
    $(info [INFO] Build mode : DEBUG)
else
    CFLAGS += -O2
    $(info [INFO] Build mode : RELEASE)
endif

##############################################################
# LINKER FLAGS
##############################################################
LDFLAGS  = $(ARCH)
LDFLAGS += -T$(LNK_DIR)/STM32F407VGTx.ld
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,-Map=$(BIN_DIR)/$(TARGET).map
LDFLAGS += -nostdlib -specs=nosys.specs

##############################################################
# MAIN RULES
##############################################################
.PHONY: all clean flash size help

all: $(BIN_DIR)/$(TARGET).hex
	@$(SIZE) $(BIN_DIR)/$(TARGET).elf

$(BIN_DIR)/$(TARGET).hex: $(BIN_DIR)/$(TARGET).elf
	@echo "[HEX]  $@"
	@$(OBJCOPY) -O ihex $< $@

$(BIN_DIR)/$(TARGET).elf: $(OBJS) | $(BIN_DIR)
	@echo "[LD]   $@"
	@$(LD) $(LDFLAGS) $^ -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	@echo "[CC]   $<"
	@$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.s | $(OBJ_DIR)
	@echo "[AS]   $<"
	@$(AS) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	@$(MKDIR) $@

$(BIN_DIR):
	@$(MKDIR) $@

-include $(DEPS)

##############################################################
# UTILITY TARGETS
##############################################################
clean:
	@echo "[CLEAN] Removing build directory..."
	@$(RM) build/

flash: $(BIN_DIR)/$(TARGET).hex
	@echo "[FLASH] Flashing $(TARGET).hex via OpenOCD..."
	openocd -f interface/stlink.cfg \
	        -f target/stm32f4x.cfg \
	        -c "program $(BIN_DIR)/$(TARGET).hex verify reset exit"

size: $(BIN_DIR)/$(TARGET).elf
	@$(SIZE) $<

help:
	@echo "========================================"
	@echo "  STM32F407 LED Blink - Makefile help"
	@echo "========================================"
	@echo "  make              -> build release"
	@echo "  make BUILD=debug  -> build debug"
	@echo "  make clean        -> clean build/"
	@echo "  make flash        -> flash via OpenOCD"
	@echo "  make size         -> show memory usage"
	@echo "========================================"