bits 16
org 0x7c00

%DEFINE COM1 0x3f8
%DEFINE COM1LSR 0x3fd
%DEFINE STACK 0x9000

%DEFINE RSECTORS 3

%include "real_mode/sectors.inc"

%define LONG_SECTORS 50

_start:
    mov sp, STACK

    call load_real

    mov ax, HELLO_WORLD
    call puts

    mov ax, PSECTORS_STRING
    call printf
    mov ax, PROTECTED_SECTORS
    call printd
    mov ax, 0xa
    call putc

    mov ax, LSECTORS_STRING
    call printf
    mov ax, LONG_SECTORS
    call printd
    mov ax, 0xa
    call putc

    mov ax, VESA_FIND
    call printf
    mov ax, 1280
    mov bx, 768
    mov cx, 32
    call select_vesa_mode
    push ax
    call printx
    mov ax, 0xa
    call putc

    mov ax, 0x177
    call set_vesa_graphic_mode

    call load_sectors
    call enter_protect

    _end:
    hlt
    jmp _end

load_real:
    mov ah, 0x2
    mov al, RSECTORS-1
    xor ch, ch
    mov cl, 0x2
    xor dh, dh
    mov dl, 0x80

    xor bx, bx
    mov es, bx
    mov bx, 0x7c00+512
    int 0x13
    ret

load_sectors:
    mov ah, 0x2
    mov al, PROTECTED_SECTORS + LONG_SECTORS
    xor ch, ch
    mov cl, 1 + RSECTORS
    xor dh, dh
    mov dl, 0x80

    mov bx, 0x1000
    mov es, bx
    xor bx, bx
    int 0x13
    ret


enter_protect:
    cli
    lgdt [gdtinfo]
    
    mov eax, cr0
    or al, 1
    mov cr0, eax

    jmp 0x10:protected
    
    protected:
    bits 32

    mov ax, 0x8
    mov ds, ax
    mov ss, ax
    mov es, ax
    mov fs, ax
    mov gs, ax

    ; Load Protected Mode code
    mov esp, 0x90000
    mov esi, 0x10000
    mov edi, 0x100000
    mov ecx, 128 * PROTECTED_SECTORS
    rep movsd

    ; Load Long Mode code
    mov esi, 0x10000 + (512 * PROTECTED_SECTORS)
    mov edi, 0x200000
    mov ecx, 128 * LONG_SECTORS
    rep movsd
    
    jmp 0x10:0x100000
    bits 16

gdtinfo:
    dw gdt_end - gdt - 1
    dq gdt

HELLO_WORLD db 0xa, "Welcome to Real Church OS!", 0xa, "Loading Protected Church OS...", 0x0
PSECTORS_STRING db "Settori protected mode: ", 0x0
LSECTORS_STRING db "Settori long mode: ", 0x0

VESA_FIND       db  "Mode finded: 0x", 0x0
VESA_BUFFER     db  "Buffer: 0x", 0x0

align 16
gdt dd 0, 0
data db 0xff, 0xff, 0x0, 0x0, 0x0, 0b10010011, 0b11001111, 0x0                      ; 0x8
code db 0xff, 0xff, 0x0, 0x0, 0x0, 0b10011011, 0b11001111, 0x0                      ; 0x10

long_data_kernel db 0xff, 0xff, 0x00, 0x00, 0x00, 0b10010011, 0b11001111, 0x0       ; 0x18
long_code_kernel db 0xff, 0xff, 0x00, 0x00, 0x00, 0b10011011, 0b10101111, 0x0       ; 0x20

long_data_user db 0xff, 0xff, 0x00, 0x00, 0x00, 0b11110011, 0b11001111, 0x0         ; 0x28
long_code_user db 0xff, 0xff, 0x00, 0x00, 0x00, 0b11111011, 0b10101111, 0x0         ; 0x30


gdt_end:

times 510-($-$$) db 0
dw 0xAA55

%include "real_mode/io.asm"
%include "real_mode/vesa_information.asm"

times ( (RSECTORS) * 512 )-($-$$) db 0