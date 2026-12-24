.DEFAULT_GOAL := all
MAKEFLAGS += --no-print-directory

### Environment
OS_NAME := $(shell uname -s | tr 'A-Z' 'a-z')
ARCH    := $(shell uname -m | tr 'A-Z' 'a-z')
EZ80ARCH := ez80-none-elf

### Directories
SRC_DIR         := ./src
RELEASE_DIR     := ./release
RELEASE_LIB_DIR := $(RELEASE_DIR)/lib
RELEASE_INC_DIR := $(RELEASE_DIR)/include
TOOL_DIR        := $(RELEASE_DIR)/bin
TAR_DIR         := ./agondev

### Tools
TOOLBINDIR := $(TOOL_DIR)
CLANG_VERSION ?= 19
include $(RELEASE_DIR)/config/compiler.mk
BUILD_DIR := ./build/lib/clang$(CC_MAJOR)
AS :=$(TOOL_DIR)/z80-none-elf-as
AR :=$(TOOL_DIR)/z80-none-elf-ar

### Arguments
CCFLAGS := -mllvm -z80-gas-style $(Z80_OFFSET_FLAG) -B$(TOOL_DIR)/z80-none-elf- -fno-integrated-as -fno-addrsig -Xclang -mdouble=64 -target $(EZ80ARCH) -Oz $(if $(filter 19,$(CC_MAJOR)),-mllvm -split-spill-mode=size) -Wa,-march=ez80+full -I $(RELEASE_INC_DIR)
ARFLAGS := rcs
ASFLAGS := -march=ez80+full -I $(RELEASE_INC_DIR)

### Sources
C_SRCS   := $(shell find $(SRC_DIR) -type f -name '*.c'   | sed 's|^$(SRC_DIR)/||')
ASM_SRCS := $(shell find $(SRC_DIR) -type f -name '*.asm' | sed 's|^$(SRC_DIR)/||')
SRC_SRCS := $(shell find $(SRC_DIR) -type f -name '*.src' | sed 's|^$(SRC_DIR)/||')

### Objects to build - convert source paths → object file paths
OBJS := \
    $(addprefix $(BUILD_DIR)/,$(C_SRCS:.c=.o)) \
    $(addprefix $(BUILD_DIR)/,$(ASM_SRCS:.asm=.o)) \
    $(addprefix $(BUILD_DIR)/,$(SRC_SRCS:.src=.o))

# AGON LIBRARY to build
LIBAGON := $(RELEASE_LIB_DIR)/libagon.a

# Release tarball to build
RELEASE := agondev-$(OS_NAME)_$(ARCH).tar.gz

# Default rule
all: $(RELEASE)
	@echo [ Done ]

$(RELEASE): $(RELEASE_DIR) $(LIBAGON) | check-libagon
	@$(RM) -r $(TAR_DIR)
	@mkdir -p $(TAR_DIR)
	@cp -R $(RELEASE_DIR)/* $(TAR_DIR)/
	@echo [ Creating TAR binary for release ]
	@tar -zcvf $(RELEASE) $(TAR_DIR) > /dev/null 2>&1
	@$(RM) -r $(TAR_DIR)
 
# Ranlib all library objects into single AGON library
# Recreate the shared archive even when switching back to cached objects.
ifneq ($(CC_MAJOR),$(shell cat $(RELEASE_LIB_DIR)/libagon.compiler 2>/dev/null))
.PHONY: FORCE_ARCHIVE
$(LIBAGON): FORCE_ARCHIVE
endif
$(LIBAGON): $(OBJS) | $(RELEASE_LIB_DIR)
	@echo [ Creating AGON library ]
	@$(RM) -f $(LIBAGON)
	$(AR) $(ARFLAGS) $(LIBAGON) $(OBJS)
	@echo $(CC_MAJOR) > $(RELEASE_LIB_DIR)/libagon.compiler

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(@D)
	$(CC) $(CCFLAGS) -c $< -o $@
# Rule for assembling all .src files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.src
	@mkdir -p $(@D)
	$(AS) $(ASFLAGS) $< -o $@
# Rule for assembling all .asm files
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.asm
	@mkdir -p $(@D)
	$(AS) $(ASFLAGS) $< -o $@

$(RELEASE_LIB_DIR): $(RELEASE_DIR)
	@mkdir -p $(RELEASE_DIR)/lib

.PHONY: clean
clean:
	@$(RM) -r $(RELEASE_LIB_DIR)
	@$(RM) -r ./build
	@$(RM) $(RELEASE)


.PHONY: libraries check-libagon
libraries: check-libagon

# Force every archive member into a real application link, even on incremental builds.
CHECK_MAIN := $(BUILD_DIR)/check-libagon/main.o
CHECK_SCRIPT := $(RELEASE_DIR)/config/linker.conf
$(CHECK_MAIN): tests/check-libagon/main.c Makefile $(RELEASE_DIR)/config/compiler.mk
	@mkdir -p $(@D)
	$(CC) $(CCFLAGS) -c $< -o $@

check-libagon: $(LIBAGON) $(CHECK_MAIN) $(CHECK_SCRIPT)
	@echo [ Checking all libagon.a members ]
	$(TOOL_DIR)/z80-none-elf-ld --no-gc-sections --no-undefined \
	    -defsym=RAM_START=0x040000 -defsym=RAM_SIZE=0x070000 \
	    -defsym=STACKTOP=0x0B0000 -defsym=_has_exit_handler=0 \
	    -T $(CHECK_SCRIPT) --oformat binary -o $(BUILD_DIR)/check-libagon/test.bin \
	    $(CHECK_MAIN) --whole-archive $(LIBAGON) --no-whole-archive

$(OBJS): Makefile $(RELEASE_DIR)/config/compiler.mk $(wildcard $(SRC_DIR)/softfloat/*.h $(SRC_DIR)/libmath64/*.h $(SRC_DIR)/libmath/*.h $(RELEASE_INC_DIR)/*.h)
$(BUILD_DIR)/libc/nanoprintf.o: $(SRC_DIR)/libc/nanoprintf.h $(SRC_DIR)/libc/format_float.h
