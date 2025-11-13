# Minimal Makefile for host simulation or cross-compilation.
# Adjust MCU, paths, and toolchain as needed when integrating with STM32Cube.

PROJECT = embedded_ppg_monitor

# Build modes: host (default) or stm32
BUILD ?= host

SRC_DIRS = Core/Src dsp
INCLUDES = -ICore/Inc -Idsp

SRCS = $(foreach d,$(SRC_DIRS),$(wildcard $(d)/*.c))
OBJS = $(SRCS:.c=.o)

CFLAGS_COMMON = -std=c11 -O2 -Wall -Wextra -Wshadow -ffast-math

ifeq ($(BUILD),host)
CC = gcc
CFLAGS = $(CFLAGS_COMMON) $(INCLUDES)
LDFLAGS = -lm
TARGET = $(PROJECT)_host
else
# Example cross settings (update for actual MCU)
CC = arm-none-eabi-gcc
MCU = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS = $(CFLAGS_COMMON) $(INCLUDES) $(MCU) -DUSE_CMSIS_DSP
LDFLAGS = $(MCU) -lm
TARGET = $(PROJECT).elf
endif

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
