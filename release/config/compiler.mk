# Override with CLANG_VERSION=15 or CLANG_VERSION=19, or supply CC directly.
CC := $(firstword $(wildcard $(TOOLBINDIR)/ez80-clang$(CLANG_VERSION)) $(TOOLBINDIR)/ez80-clang)
CC_MAJOR := $(shell $(CC) --version | sed -n '1s/.*clang version \([0-9]*\).*/\1/p')
ifneq ($(filter command line environment,$(origin CLANG_VERSION)),)
ifneq ($(CC_MAJOR),$(CLANG_VERSION))
$(error Requested Clang $(CLANG_VERSION), found $(CC_MAJOR) at $(CC))
endif
endif
# GAS requires an explicit zero displacement on LEA with older Clang.
Z80_OFFSET_FLAG :=
ifeq ($(CC_MAJOR),15)
Z80_OFFSET_FLAG := -mllvm -z80-print-zero-offset
endif
