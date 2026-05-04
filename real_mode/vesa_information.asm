bits 16

get_vesa_modes:
    push dx
    push di
    push es

    mov ax, 0x4f00
    xor dx, dx
    mov es, dx
    mov di, VGA_INFORMATIONS
    int 0x10

    mov di, VGA_INFORMATIONS
    add di, 0xe
    mov ax, [es:di]

    pop es
    pop di
    pop dx
    ret

load_vesa_mode_information:     ; load_vesa_mode_information(ax = mode)
    push cx
    push dx
    push di

    mov cx, ax
    mov ax, 0x4f01
    
    xor dx, dx
    mov es, dx
    mov di, VGA_MODE_INFORMATION
    int 0x10

    pop di
    pop dx
    pop cx
    ret

get_vesa_mode_info:             ; get_vesa_mode_info(ax = mode)
    push di

    call load_vesa_mode_information

    mov di, VGA_MODE_INFORMATION
    add di, 0x12
    mov ax, [es:di]     ; width in pixel

    add di, 0x2
    mov bx, [es:di]     ; heigth in pixel

    add di, 0x5
    xor cx, cx
    mov cl, [es:di]     ; bytes per pixel

    pop di

    ret

print_vesa_mode_info:           ; print_vesa_mode_info(ax = width, bx = heigth; cl = bytes per pixel)
    push ax
    mov ax, VESA_DIMENSION
    call printf

    pop ax
    call printd
    
    mov ax, 'x'
    call putc
    
    mov ax, bx
    call printd

    mov ax, 0xa
    call putc
    
    mov ax, VESA_BYTES
    call printf
    
    mov ax, cx
    and ax, 0xff
    call printd

    mov ax, 0xa
    call putc

    ret


print_vesa_mode:                ; print_vesa_mode(ax = mode)
    call get_vesa_mode_info
    call print_vesa_mode_info
    ret


print_vesa_modes:
    call get_vesa_modes
    mov di, ax
    print_vesa_modes_loop:
        mov cx, [di]
        cmp cx, 0xffff
        je print_vesa_mode_end

        non_looppa:
        mov ax, VESA_MODE
        call printf
        mov ax, cx
        call printx

        mov ax, 0xa
        call putc

        mov ax, cx
        call print_vesa_mode
        
        add di, 0x2
        jmp print_vesa_modes_loop
    
    print_vesa_mode_end:
    ret


select_vesa_mode:                   ; select_vesa_mode(ax = width, bx = heigth, cx = bytes per pixel)
    push ax
    push bx
    push cx
    call get_vesa_modes
    mov di, ax

    select_vesa_mode_loop:
        mov dx, [di]
        cmp dx, 0xffff
        je select_vesa_mode_end

        mov ax, dx
        call get_vesa_mode_info

        pop dx
        cmp dx, cx
        jne select_vesa_mode_fail_first

        pop dx
        cmp dx, bx
        jne select_vesa_mode_fail_second

        pop dx
        cmp dx, ax
        jne select_vesa_mode_fail_third

        mov ax, [di]
        ret

        select_vesa_mode_fail_third:
        sub sp, 0x2

        select_vesa_mode_fail_second:
        sub sp, 0x2
        
        select_vesa_mode_fail_first:
        sub sp, 0x2
        add di, 2
        jmp select_vesa_mode_loop


    select_vesa_mode_end:
    pop cx
    pop bx
    pop ax
    mov ax, 0xffff
    ret

get_vesa_mode_buffer:               ; get_vesa_mode_buffer()
    push di

    mov di, VGA_MODE_INFORMATION
    add di, 0x28
    mov ax, [di]
    add di, 0x2
    mov bx, [di]

    pop di
    ret

get_vesa_mode_color:                ; get_vesa_mode_color()
    push di

    mov di, VGA_MODE_INFORMATION
    mov ax, [di]
    shr ax, 3
    and ax, 0x1
    
    pop di
    ret

get_vesa_mode_graphic:                ; get_vesa_mode_graphic()
    push di

    mov di, VGA_MODE_INFORMATION
    mov ax, [di]
    shr ax, 4
    and ax, 0x1
    
    pop di
    ret

set_vesa_graphic_mode:                ; set_vesa_graphic_mode(ax = mode)
    push bx

    mov bx, ax
    mov ax, 0x4f02
    or bx, 1 << 14      ; use linear frame buffer
    int 0x10
    
    pop bx
    ret

VESA_DIMENSION  db  "Dimension: ", 0x0
VESA_BYTES      db  "Bytes per pixel: ", 0x0
VESA_MODE       db  "Mode: 0x", 0x0

VGA_MODE_INFORMATION equ 0x8000
VGA_INFORMATIONS     equ 0x8200 