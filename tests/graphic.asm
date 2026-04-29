bits 16
org 0x7c00

%DEFINE STACK 0x9000

_start:
    mov sp, STACK
    xor ax, ax
    mov ds, ax

    mov ax, HELLO_WORLD
    call puts

    mov ax, 0xBCAB
    call print_hex

    jmp $


putc:
    xor bh, bh
    mov ah, 0xe
    int 0x10
    
    ret

printf:
    mov di, ax
    print_loop:
    
    mov al, [di]
    cmp al, 0x0
    je print_end
    call putc
    inc di
    jmp print_loop
    
    print_end:
    ret

puts:
    call printf

    mov ax, 0x0a
    call putc
    mov ax, 0xd
    call putc
    ret


print_hex:
    push ax
    mov ax, HEX_PREFIX
    call printf
    pop ax
    
    push ax
    shr ax, 8
    call print_hex_digit
    
    pop ax
    call print_hex_digit
    
    ret


print_hex_digit:
    push ax
    shr al, 0x4
    call print_nibble
    pop ax
    and al, 0xF
    call print_nibble
    ret


print_nibble:
    cmp al, 0x9
    ja print_hex_digit_letter
    add al, '0'
    jmp print_hex_digit_finish

    print_hex_digit_letter:
    add al, 0x37

    print_hex_digit_finish:
    call putc
    ret
    



HELLO_WORLD db "Hello World", 0x0
HEX_PREFIX db "0x", 0x0

times 510-($-$$) db 0
dw 0xAA55