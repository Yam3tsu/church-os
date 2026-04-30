
KERNEL := church_os

CC := gcc
CFLAGS := -m32 -ffreestanding -fno-pie -c

OBJS := protected.o io.o paging.o protected_allocator.o globals.o switch_to_long_mode.o
SRCS := $(patsubst %.o, %.c, $(OBJS))


all: $(KERNEL)

$(KERNEL): loader.bin protected.bin
	cat loader.bin protected.bin > $(KERNEL)

loader.bin: loader.asm
	nasm -f bin loader.asm -o loader.bin

switch_to_long_mode.o: switch_to_long_mode.asm
	nasm -f elf32 switch_to_long_mode.asm -o switch_to_long_mode.o

protected.bin: $(OBJS)
	ld -m elf_i386 -T linker.ld $(OBJS) -o protected.bin

%.o : %.c *.h
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf *.o *.bin $(KERNEL)