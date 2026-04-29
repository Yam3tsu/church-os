putc:
    mov dx, COM1
    out dx, al
    ret


printf:
    mov di, ax

    printf_loop:
    mov al, [di]
    cmp al, 0x0
    je printf_end
    call putc
    inc di
    jmp printf_loop

    printf_end:
    ret

puts:
    call printf
    mov ax, 0x0a
    call putc
    ret


getc:
    getc_loop:
    mov dx, COM1LSR
    xor ax, ax
    in al, dx
    test al, 1
    jz getc_loop

    mov dx, COM1
    xor ax, ax
    in al, dx
    ret


text_editor:
    call getc
    push ax
    call putc
    
    pop ax
    cmp ax, 0xd
    jne not_carry
    mov ax, 0xa
    call putc

    not_carry:
    cmp ax, 0x7f
    jne text_editor
    mov ax, 0x8
    call putc
    mov ax, 0x20
    call putc
    mov ax, 0x8
    call putc

    jmp text_editor
