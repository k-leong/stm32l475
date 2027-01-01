TARGET   := firmware
BUILD    := build
TIDY	 := clang-tidy
FORMAT	 := clang-format
VALID_TESTS = $(patsubst $(TEST_DIR)/test_%.cpp,%,$(TEST_SRC))

# Sources in the project root
CSRCS    := system_stm32l4xx.c
CXXSRCS  := $(notdir $(wildcard src/*.cpp drivers/src/*.cpp))
CXX_SOURCES := \
			src/main.cpp \
			$(wildcard drivers/src/*.c drivers/src/*.cpp)
FORMAT_SRCS := $(CXX_SOURCES) \
			$(filter-out test/mock_%.cpp, $(wildcard drivers/inc/*.h drivers/inc/*.hpp test/*.cpp))
ASMS     := startup_stm32l475vgtx.s
LDSCRIPT := linker/STM32L475VGTX_FLASH.ld

# Test configuration
TEST_DIR := test
TEST_SRC := $(wildcard $(TEST_DIR)/test_*.cpp)
TEST_BIN := $(BUILD)/test_$(TEST)
TEST_CXX := g++
TEST_CXXFLAGS := -std=c++17 -Wall -Wextra -g \
                 -I. -isystem CMSIS/core \
                 -isystem CMSIS/device/Include \
                 -Idrivers/inc
TEST_LDFLAGS := -lgtest_main -lgtest -lgmock -pthread
TEST_MOCKS := $(wildcard test/mock_*.cpp)

vpath %.c   CMSIS/device/Source
vpath %.s   startup
vpath %.cpp src drivers/src

INCLUDES := -I. \
            -ICMSIS/core \
            -ICMSIS/device/Include \
			-Idrivers/inc

# -isystem for CMSIS keeps vendor warnings out of the results
TIDY_COMMON_FLAGS := -DSTM32L475xx \
    -I. -Idrivers/inc \
    -isystem CMSIS/core -isystem CMSIS/device/Include
TIDY_FLAGS := --target=arm-none-eabi $(CPU) $(TIDY_COMMON_FLAGS)
TIDY_TEST_FLAGS := $(TIDY_COMMON_FLAGS) -pthread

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

tidy: tidy-firmware tidy-test

tidy-firmware:
	$(TIDY) $(filter %.cpp,$(CXX_SOURCES)) -- \
	    -x c++ -std=c++17 \
	    -fno-exceptions -fno-rtti \
	    $(TIDY_FLAGS) $(call gcc_isystem,c++)
	$(if $(filter %.c,$(CXX_SOURCES)),$(TIDY) \
	    $(filter %.c,$(CXX_SOURCES)) -- \
	    -x c $(TIDY_FLAGS) $(call gcc_isystem,c))

tidy-test:
	$(TIDY) $(TEST_SRC) -- \
	    -x c++ -std=c++17 \
	    $(TIDY_TEST_FLAGS)

# Actually format files
format:
	$(FORMAT) -i $(FORMAT_SRCS)

# Dry run: check formatting without modifying files
format-check:
	$(FORMAT) --dry-run --Werror $(FORMAT_SRCS)

test: check-tests
	@echo "Running test $(TEST)..."
	@mkdir -p $(BUILD)
	$(TEST_CXX) $(TEST_CXXFLAGS) \
		$(TEST_DIR)/test_$(TEST).cpp \
		drivers/src/*.cpp \
		$(TEST_MOCKS) \
		-o $(TEST_BIN) \
		$(TEST_LDFLAGS)
	./$(TEST_BIN)

check-tests:
ifeq ($(strip $(TEST)),)
	$(error TEST is required, choose from: $(VALID_TESTS))
endif
ifneq ($(words $(TEST)),1)
	$(error Only one TEST may be selected)
endif
ifeq ($(filter $(VALID_TESTS),$(TEST)),)
	$(error Invalid TEST '$(TEST)', choose from: $(VALID_TESTS))
endif

clean:
	rm -rf $(BUILD)

-include $(OBJS:.o=.d)

.PHONY: all build flash clean tidy tidy-firmware tidy-test format format-check test check-tests

.DELETE_ON_ERROR:

WARN := -Wall -Wextra -Wshadow -Wdouble-promotion -Wformat=2
ifdef WERROR
WARN += -Werror
endif