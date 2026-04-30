
KERNEL := church_os

CC := gcc
CFLAGS32 := -m32 -ffreestanding -fno-pie -Iincludes -c

# OBJS := protected.o io.o paging.o protected_allocator.o globals.o switch_to_long_mode.o

OBJ16 := real_mode/loader.o

OBJ32 := protected_mode/protected.o protected_mode/io.o protected_mode/paging.o protected_mode/protected_allocator.o \
		 protected_mode/globals.o protected_mode/switch_to_long_mode.o


all: $(KERNEL)

$(KERNEL): real_mode/loader.bin protected_mode/kernel32.bin
	cat real_mode/loader.bin protected_mode/kernel32.bin > $(KERNEL)

real_mode/sectors.inc: protected_mode/kernel32.bin
	@PSIZE=$$(stat -c%s protected_mode/kernel32.bin); \
	PSECTORS=$$(($$PSIZE / 512 + ($$PSIZE % 512 > 0))); \
	echo "PROTECTED_SECTORS equ $$PSECTORS" > $@

real_mode/loader.bin: real_mode/loader.asm real_mode/io.asm real_mode/sectors.inc
	nasm -f bin real_mode/loader.asm -o real_mode/loader.bin

protected_mode/switch_to_long_mode.o: protected_mode/switch_to_long_mode.asm
	nasm -f elf32 protected_mode/switch_to_long_mode.asm -o protected_mode/switch_to_long_mode.o

protected_mode/kernel32.bin: $(OBJ32) linker.ld
	ld -m elf_i386 -T linker.ld $(OBJ32) -o protected_mode/kernel32.bin

protected_mode/%.o : protected_mode/%.c protected_mode/*.h
	$(CC) $(CFLAGS32) $< -o $@

clean:
	rm -rf */*.o */*.bin */*.inc $(KERNEL)