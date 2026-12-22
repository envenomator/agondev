# Memory layout defaults if not set by the user
RAM_START ?= 0x040000
RAM_SIZE  ?= 0x070000
STACKTOP ?= $(shell printf '0x%06X' $$(( $(RAM_START) + $(RAM_SIZE) )))

# Emulator SDcard destination defaults to /bin if not set by the user
FAE_DEST ?= /bin

# verbosity - comment next line to show all output
V = @

# Tool directories
AGONDEV_TOOLCHAIN ?= $(shell agondev-config --prefix)
TOOLBINDIR=$(AGONDEV_TOOLCHAIN)/bin
INCLUDEDIR=$(AGONDEV_TOOLCHAIN)/include
PROJECTINCLUDEDIR=./include
LINKERCONFIG=$(AGONDEV_TOOLCHAIN)/config/linker.conf
LIBDIR=$(AGONDEV_TOOLCHAIN)/lib
PROJECTLIBDIR=./lib

# Architecture
ARCH=ez80+full
TARGET=ez80-none-elf

# Tools and flags
## Compiler
CLANG_VERSION ?= $(or $(shell cat $(LIBDIR)/libagon.compiler 2>/dev/null),19)
include $(AGONDEV_TOOLCHAIN)/config/compiler.mk
CFLAGS=-mllvm -z80-gas-style $(Z80_OFFSET_FLAG) -B$(TOOLBINDIR)/z80-none-elf- -fno-integrated-as -fno-addrsig -Xclang -mdouble=64 -nostdinc -I$(PROJECTINCLUDEDIR) -isystem $(INCLUDEDIR) -target $(TARGET) -DAGONDEV -Oz $(if $(filter 19,$(CC_MAJOR)),-mllvm -split-spill-mode=size) -Wa,-march=$(ARCH) -fno-threadsafe-statics -fcolor-diagnostics
CXXFLAGS=$(CFLAGS) -isystem $(INCLUDEDIR)/c++

## Assembler
ASM=$(TOOLBINDIR)/z80-none-elf-as
ASMFLAGS=-march=$(ARCH) -I $(INCLUDEDIR)

## Linker
LINKER=$(TOOLBINDIR)/z80-none-elf-ld
ifeq ($(LDHAS_ARG_PROCESSING),1)
  # Link with alternative symbols that handle arg_processing code:
	LINKER_ARG=-defsym=_parse_option=___arg_processing -defsym=_putchar=_putchar_arg_processing -defsym=_getchar=_getchar_arg_processing
endif
ifeq ($(LDHAS_EXIT_HANDLER), 1)
    LINKER_EXIT=-defsym=_has_exit_handler=1
else
    LINKER_EXIT=-defsym=_has_exit_handler=0
endif
MEMCONFIG=-defsym=RAM_START=$(RAM_START) -defsym=RAM_SIZE=$(RAM_SIZE) -defsym=STACKTOP=$(STACKTOP)
LINKERFLAGS=$(MEMCONFIG) $(LINKER_ARG) $(LINKER_EXIT) -Map=$(BINDIR)/$(NAME).map -T $(LINKERCONFIG) --oformat binary -o 
LINKERLIBFLAGS=-L$(PROJECTLIBDIR) $(LIBS) -L$(LIBDIR) -l agon
SETPROGNAME=$(TOOLBINDIR)/agondev-setname

## Archiver
AR=$(TOOLBINDIR)/z80-none-elf-ar
ARFLAGS=rcs

# project directories
SRCDIR=src
OBJDIR=obj/ez80/clang$(CC_MAJOR)
BINDIR=bin
# Intermediate linker binary - no program name set yet
LINKBINARY=$(BINDIR)/$(NAME).noname.bin
# Final binary
BINARY=$(BINDIR)/$(NAME).bin
# Final library
LIBRARY=$(BINDIR)/lib$(NAME).a

# Automatically get all object names from sourcefiles
OBJS=$(patsubst $(SRCDIR)/%.asm, $(OBJDIR)/%.o, $(shell find $(SRCDIR) -name '*.asm')) \
     $(patsubst $(SRCDIR)/%.s,   $(OBJDIR)/%.o, $(shell find $(SRCDIR) -name '*.s')) \
     $(patsubst $(SRCDIR)/%.src, $(OBJDIR)/%.o, $(shell find $(SRCDIR) -name '*.src')) \
     $(patsubst $(SRCDIR)/%.c,   $(OBJDIR)/%.o, $(shell find $(SRCDIR) -name '*.c')) \
     $(patsubst $(SRCDIR)/%.cpp, $(OBJDIR)/%.o, $(shell find $(SRCDIR) -name '*.cpp'))

# Default rule
all: $(BINDIR) $(BINARY)
	@echo [Done]

# Cached objects may predate a binary built by the other compiler.
ifneq ($(CC_MAJOR),$(shell cat $(BINDIR)/.$(NAME).compiler 2>/dev/null))
.PHONY: FORCE_RELINK
$(LINKBINARY) $(BINARY): FORCE_RELINK
endif

# Final binary
$(BINARY): $(BINDIR) $(LINKBINARY)
	@echo '[Start address $(RAM_START)]'
	@echo '[Stack top     $(STACKTOP)]'
	@echo [Setting name \'$(NAME).bin\' in binary]
	@cp $(LINKBINARY) $(BINARY)
	$(V)$(SETPROGNAME) $(BINARY) >/dev/null
	@echo $(CC_MAJOR) > $(BINDIR)/.$(NAME).compiler

# Temporary 'program.bin' linked binary
$(LINKBINARY): $(BINDIR) $(OBJS) $(LIBDIR)/libagon.a
	@echo [Linking $(LINKBINARY)]
	$(V)$(LINKER) $(LINKERFLAGS)$@ $(OBJS) $(LINKERLIBFLAGS)

# Create a library of all project objects
lib: $(BINDIR) $(LIBRARY)
	@echo [Done]

ifneq ($(CC_MAJOR),$(shell cat $(LIBRARY).compiler 2>/dev/null))
.PHONY: FORCE_LIBRARY
$(LIBRARY): FORCE_LIBRARY
endif
$(LIBRARY): $(OBJS) | $(BINDIR)
	@echo [Creating library $(LIBRARY)]
	$(V)$(AR) $(ARFLAGS) $(LIBRARY) $(OBJS)
	@echo $(CC_MAJOR) > $(LIBRARY).compiler

# Compile each .c file into .o file
$(OBJDIR)/%.o: $(SRCDIR)/%.c
	@echo [compiling $<]
	@mkdir -p $(dir $@)
	$(V)$(CC) $(CFLAGS) $< -c -o $@
# Compile each .cpp file into .o file
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@echo [compiling $<]
	@mkdir -p $(dir $@)
	$(V)$(CC) $(CXXFLAGS) $< -c -o $@
# Assemble each .s file into .o file
$(OBJDIR)/%.o: $(SRCDIR)/%.s
	@echo [assembling $<]
	@mkdir -p $(dir $@)
	$(V)$(ASM) $(ASMFLAGS) $< -o $@
# Assemble each .asm file into .o file
$(OBJDIR)/%.o: $(SRCDIR)/%.asm
	@echo [assembling $<]
	@mkdir -p $(dir $@)
	$(V)$(ASM) $(ASMFLAGS) $< -o $@
# Assemble each .src file into .o file
$(OBJDIR)/%.o: $(SRCDIR)/%.src
	@echo [assembling $<]
	@mkdir -p $(dir $@)
	$(V)$(ASM) $(ASMFLAGS) $< -o $@

upload: $(BINDIR) $(BINARY)
ifeq ($(SERIALPORT),)
	@echo [No SERIALPORT in Makefile - autodetect]
	@SERIALPORT=auto
endif
	@echo [Starting hexload-send]
	@hexload-send $(BINARY) $(SERIALPORT) $(BAUDRATE)

.PHONY: emulator emu em
emu: emulator
em: emulator
emulator: copy
	@echo [Starting emulator]
	@cd $(FAE_HOME) && ./fab-agon-emulator $(FAE_ARGS)

.PHONY: copy cp cp2em
cp: copy
cp2em: copy
copy: all
	@if [ -z "$(FAE_HOME)" ]; then \
		echo "ERROR: FAE_HOME is not set!"; \
		exit 1; \
	fi
	@echo [Copying $(BINARY) to emulator sdcard:$(FAE_DEST)]
	@cp -f $(BINARY) $(FAE_HOME)/sdcard$(FAE_DEST)
	@echo [Done]

# Directories to create
$(BINDIR):
	@mkdir $(BINDIR)

clean:
	@$(RM) -r $(BINDIR) obj/ez80
