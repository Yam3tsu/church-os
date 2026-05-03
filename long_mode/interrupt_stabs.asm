bits 64

extern interrupt_handler


interrupt_stub:
    push rbp
    push rax
    push rbx
    push rcx
    push rdx
    push rdi
    push rsi
    push r8
    push r9
    push r10
    push r11
    push r12
    push r13
    push r14
    push r15

    mov rdi, rsp
    call interrupt_handler

    pop r15
    pop r14
    pop r13
    pop r12
    pop r11
    pop r10
    pop r9
    pop r8
    pop rsi
    pop rdi
    pop rdx
    pop rcx
    pop rbx
    pop rax
    pop rbp

    add rsp, 0x10
    iretq


%macro INTERRUPT_HANDLER 2      ; INTERRUPT_HANDLER(int_number, is_error)

int_handler_%1:
    %if %2 == 0
        push qword 0x0
    %endif

    push qword %1
    jmp interrupt_stub

%endmacro

%assign i 0
%rep 256

    %if i == 8 || (i >= 0x0a && i <= 0x0e) || i == 17 || i == 21
        INTERRUPT_HANDLER i, 0x1
    %else
        INTERRUPT_HANDLER i, 0x0
    %endif
    %assign i i+1
%endrep

section .data
global interrupt_stubs_table

align 8
interrupt_stubs_table:
%assign i 0
%rep 256
    dq int_handler_%+i
    %assign i i+1
%endrep