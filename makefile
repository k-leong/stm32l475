TARGET   := firmware
BUILD    := build
TIDY	 := clang-tidy

# Sources in the project root
CSRCS    := system_stm32l4xx.c
CXXSRCS  := $(notdir $(wildcard src/*.cpp drivers/src/*.cpp))
CXX_SOURCES := \
	src/main.cpp \
	$(wildcard drivers/src/*.cpp)
ASMS     := startup_stm32l475vgtx.s
LDSCRIPT := linker/STM32L475VGTX_FLASH.ld

vpath %.c   CMSIS/device/Source
vpath %.s   startup
vpath %.cpp src drivers/src

INCLUDES := -I. \
            -ICMSIS/core \
            -ICMSIS/device/Include \
			-Idrivers/inc

CC      := arm-none-eabi-gcc
CXX     := arm-none-eabi-g++
OBJCOPY := arm-none-eabi-objcopy
SIZE    := arm-none-eabi-size

CPU      := -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard

COMMON   := $(CPU) -DSTM32L475xx $(INCLUDES) -Os -g3 -Wall -Wextra \
            -ffunction-sections -fdata-sections -MMD -MP
CFLAGS   := $(COMMON)
CXXFLAGS := $(COMMON) -std=c++17 -fno-exceptions -fno-rtti -fno-threadsafe-statics
ASFLAGS  := $(CPU) -g3
LDFLAGS  := $(CPU) -T$(LDSCRIPT) --specs=nano.specs --specs=nosys.specs \
            -Wl,-Map=$(BUILD)/$(TARGET).map -Wl,--gc-sections

OBJS := $(addprefix $(BUILD)/,$(CSRCS:.c=.o) $(CXXSRCS:.cpp=.o) $(ASMS:.s=.o))

build: all

all: $(BUILD)/$(TARGET).elf $(BUILD)/$(TARGET).bin
	$(SIZE) $<

# Link with g++ so the C++ runtime pieces are pulled in correctly
$(BUILD)/$(TARGET).elf: $(OBJS) $(LDSCRIPT)
	$(CXX) $(OBJS) $(LDFLAGS) -o $@

$(BUILD)/%.bin: $(BUILD)/%.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/%.o: %.c
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD)/%.o: %.s
	@mkdir -p $(@D)
	$(CC) $(ASFLAGS) -c $< -o $@

flash: $(BUILD)/$(TARGET).elf
	openocd -f interface/stlink.cfg -f target/stm32l4x.cfg \
	        -c "program $< verify reset exit"

tidy:
	$(TIDY) -p . --extra-arg=--target=arm-none-eabi $(CXX_SOURCES)

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)

.PHONY: all build flash clean tidy

.DELETE_ON_ERROR:

WARN := -Wall -Wextra -Wshadow -Wdouble-promotion -Wformat=2
ifdef WERROR
WARN += -Werror
endif