# Build Embench DSP for the Cheshire SoC
#
# SPDX-License-Identifier: GPL-3.0-or-later

PORT_DIR    := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))
EMBENCH_DIR := $(abspath $(PORT_DIR)/../../..)
CHS_SW_DIR  ?= $(abspath $(EMBENCH_DIR)/../..)
BUILD_DIR   ?= $(EMBENCH_DIR)/bd-cheshire

CC          := riscv64-unknown-elf-gcc
SCONS       ?= scons
MARCH       ?= rv64gc_zba_zbb_zbc_zbs_zicond_zicbom
MABI        ?= lp64d
OPT         ?= -O2

ARCH_FLAGS := -march=$(MARCH) -mabi=$(MABI) -mcmodel=medany
CFLAGS     := $(ARCH_FLAGS) $(OPT) -std=gnu17 -fdata-sections -ffunction-sections \
              -I$(CHS_SW_DIR)/include -I$(CHS_SW_DIR)/deps/printf \
              -include printf.h
LDFLAGS    := $(ARCH_FLAGS) -static -nostartfiles -Wl,--gc-sections -Wl,--wrap=main \
              -T$(CHS_SW_DIR)/link/dram.ld -L$(CHS_SW_DIR)/link -L$(CHS_SW_DIR)/lib
LIBS       := cheshire m

.PHONY: all clean

all:
	cd $(EMBENCH_DIR) && $(SCONS) --config-dir=$(PORT_DIR) --build-dir=$(BUILD_DIR) \
	  cc=$(CC) ld=$(CC) cflags="$(CFLAGS)" ldflags="$(LDFLAGS)" user_libs="$(LIBS)"

clean:
	rm -rf $(BUILD_DIR)
