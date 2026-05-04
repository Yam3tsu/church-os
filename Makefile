
KERNEL := church_os

CC := gcc
CFLAGS32 := -m32 -ffreestanding -fno-pie -Iincludes -c
CFLAGS64 := -m64 -mno-red-zone -O2 -mcmodel=kernel -ffreestanding -fno-pie -Iincludes -c

OBJ16 := real_mode/loader.o

OBJ32 := protected_mode/protected.o protected_mode/io.o protected_mode/paging.o protected_mode/protected_allocator.o \
		 protected_mode/globals.o protected_mode/switch_to_long_mode.o

OBJ64 := long_mode/long.o long_mode/io.o long_mode/globals.o long_mode/summon.o long_mode/string.o \
		 long_mode/paging.o long_mode/interrupts.o long_mode/interrupt_stabs.o long_mode/keyboard_handler.o \
		 long_mode/graphics.o long_mode/pata.o


all: $(KERNEL)

$(KERNEL): real_mode/loader.bin protected_mode/kernel32.bin long_mode/kernel64.bin
	@cat real_mode/loader.bin protected_mode/kernel32.bin long_mode/kernel64.bin > $(KERNEL)

#
#	REAL MODE
#

real_mode/sectors.inc: protected_mode/kernel32.bin long_mode/kernel64.bin
	@PSIZE=$$(stat -c%s protected_mode/kernel32.bin); \
	PSECTORS=$$(($$PSIZE / 512 + ($$PSIZE % 512 > 0))); \
	LSIZE=$$(stat -c%s long_mode/kernel64.bin); \
	LSECTORS=$$(($$LSIZE / 512 + ($$LSIZE % 512 > 0))); \
	echo "PROTECTED_SECTORS equ $$PSECTORS" > $@; \
	echo "LONG_SECTORS equ $$LSECTORS" >> $@

real_mode/loader.bin: real_mode/loader.asm real_mode/io.asm real_mode/vesa_information.asm real_mode/sectors.inc
	@nasm -f bin real_mode/loader.asm -o real_mode/loader.bin
	@echo "AS $@"


#
#	PROTECTED MODE
#

protected_mode/switch_to_long_mode.o: protected_mode/switch_to_long_mode.asm
	@nasm -f elf32 $< -o $@
	@echo "AS $@"

protected_mode/kernel32.bin: $(OBJ32) protected_mode/linker.ld
	@ld -m elf_i386 -T protected_mode/linker.ld $(OBJ32) -o $@
	@echo "LD $@"

protected_mode/%.o : protected_mode/%.c protected_mode/*.h includes/*.h
	@$(CC) $(CFLAGS32) $< -o $@
	@echo "CC $@"


#
#	LONG MODE
#

long_mode/interrupt_stabs.o : long_mode/interrupt_stabs.asm
	@nasm -f elf64 $< -o $@
	@echo "AS $@"

long_mode/%.o : long_mode/%.c long_mode/*.h includes/*.h
	@$(CC) $(CFLAGS64) $< -o $@
	@echo "CC $@"

long_mode/kernel64.bin: $(OBJ64) long_mode/linker.ld
	@ld -m elf_x86_64 -T long_mode/linker.ld $(OBJ64) -o $@
	@echo "LD $@"

clean:
	@rm -rf */*.o */*.bin */*.inc $(KERNEL)