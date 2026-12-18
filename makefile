TARGET   := firmware
BUILD    := build
TIDY	 := clang-tidy
FORMAT	 := clang-format

# Sources in the project root
CSRCS    := system_stm32l4xx.c
CXXSRCS  := $(notdir $(wildcard src/*.cpp drivers/src/*.cpp))
CXX_SOURCES := \
			src/main.cpp \
			$(wildcard drivers/src/*.c drivers/src/*.cpp)
FORMAT_SRCS := $(CXX_SOURCES) \
			$(wildcard drivers/inc/*.h drivers/inc/*.hpp)
TEST_DIRS := $(wildcard tests/*)
TEST_BIN := $(addprefix $(BUILD)/,$(notdir $(TEST_DIRS)))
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

# Ask GCC where its system headers are ($1 = c or c++)
gcc_isystem = $(shell $(CXX) $(CPU) -E -x $1 - -v </dev/null 2>&1 | \
    sed -n '/include <\.\.\.>/,/End of search/p' | sed '1d;$$d;s/^ */-isystem /')

# -isystem for CMSIS keeps vendor warnings out of the results
TIDY_FLAGS = --target=arm-none-eabi $(CPU) -DSTM32L475xx \
             -I. -Idrivers/inc \
             -isystem CMSIS/core -isystem CMSIS/device/Include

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
	$(TIDY) $(filter %.cpp,$(CXX_SOURCES)) -- -x c++ -std=c++17 \
	    -fno-exceptions -fno-rtti $(TIDY_FLAGS) $(call gcc_isystem,c++)
	$(if $(filter %.c,$(CXX_SOURCES)),$(TIDY) $(filter %.c,$(CXX_SOURCES)) -- \
	    -x c $(TIDY_FLAGS) $(call gcc_isystem,c))

# Actually format files
format:
	$(FORMAT) -i $(FORMAT_SRCS)

# Dry run: check formatting without modifying files
format-check:
	$(FORMAT) --dry-run --Werror $(FORMAT_SRCS)

test: $(TEST_BIN)
	@echo "Running tests..."

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)

.PHONY: all build flash clean tidy format format-check test

.DELETE_ON_ERROR:

WARN := -Wall -Wextra -Wshadow -Wdouble-promotion -Wformat=2
ifdef WERROR
WARN += -Werror
endif