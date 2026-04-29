
KERNEL := church_os

CC := gcc
CFLAGS := -m32 -ffreestanding -fno-pie -c

OBJS := protected.o io.o paging.o protected_allocator.o globals.o
SRCS := $(patsubst %.o, %.c, $(OBJS))


all: $(KERNEL)

$(KERNEL): loader.bin protected.bin
	cat loader.bin protected.bin > $(KERNEL)

loader.bin: loader.asm
	nasm -f bin loader.asm -o loader.bin

protected.bin: $(OBJS)
	ld -m elf_i386 -T linker.ld $(OBJS) -o protected.bin

%.o : %.c *.h
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -rf *.o *.bin $(KERNEL)