unexport COMPILER_PATH
unexport LIBRARY_PATH

SRC_DIR := src
BUILD_DIR := build
ALIB_DIR := $(DEVKITARM)/arm-none-eabi/lib

CC := arm-none-eabi-gcc

CFLAGS := -Wall -Wextra -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft \
          -I$(DEVKITPRO)/libctru/include -mfpu=vfp

LDFLAGS := -specs=$(ALIB_DIR)/3dsx.specs -mtune=mpcore -mfloat-abi=hard -mtp=soft \
           -L$(DEVKITPRO)/libctru/lib -lctru 
SRCS := $(wildcard $(SRC_DIR)/*.c)

OBJS := $(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SRCS))

TARGET := $(BUILD_DIR)/blink

.PHONY : all clean debug-env

all: $(TARGET).3dsx

$(TARGET).3dsx : $(TARGET).elf
	3dsxtool $< $@

$(TARGET).elf : $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(BUILD_DIR)/%.o : $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c -o $@ $<

$(BUILD_DIR):
	mkdir -p $@

clean :
	rm -rf $(BUILD_DIR)

