putc:
    push dx
    mov dx, COM1
    out dx, al
    pop dx
    ret


printf:
    push ax
    push di
    mov di, ax

    printf_loop:
    mov al, [di]
    cmp al, 0x0
    je printf_end
    call putc
    inc di
    jmp printf_loop

    printf_end:
    pop di
    pop ax
    ret

puts:
    call printf
    mov ax, 0x0a
    call putc
    ret

printd:
    push ax
    push bx
    push cx
    push dx
    push di

    mov bx, 10
    xor dx, dx
    xor di, di
    printd_loop:
    div bx
    mov cx, ax
    
    mov ax, dx
    and ax, 0xff
    add ax, '0'
    push ax

    mov ax, cx
    xor dx, dx
    inc di

    test ax, ax
    jnz printd_loop
    
    printd_print:
    pop ax
    call putc
    dec di
    test di, di
    jnz printd_print

    pop di
    pop dx
    pop cx
    pop bx
    pop ax
    ret

printx:
    push ax
    push bx
    push cx
    mov bx, ax
    xor cx, cx
    printx_loop:
        mov ax, bx
        and ax, 0xf
        cmp ax, 0x9
        ja printx_letter
        
        add ax, '0'
        push ax
        jmp printx_check_loop

        printx_letter:
        add ax, 0x37
        push ax

        printx_check_loop:
        inc cx
        shr bx, 4
        test bx, bx
        jnz printx_loop

    printx_print:
        pop ax
        call putc
        dec cx
        test cx, cx
        jnz printx_print
    pop cx
    pop bx
    pop ax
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
