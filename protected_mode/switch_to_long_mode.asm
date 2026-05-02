bits 32

%DEFINE LONG_MODE_CODE 0xffffffff80200000

extern pml4

section .text
global switch_to_long_mode

switch_to_long_mode:
    ; Enable PAE
    mov eax, cr4
    or eax, (1 << 5)
    mov cr4, eax

    ; Set LME (Long Mode Enable)
    mov ecx, 0xC0000080
    rdmsr
    or eax, (1 << 8)
    wrmsr

    ; Set pml4
    mov eax, pml4
    mov cr3, eax

    ; Enable paging
    mov eax, cr0
    or eax, (1 << 31)
    mov cr0, eax

    ; Reload segments
    mov ax, 0x18
    mov ds, ax
    mov es, ax
    mov ss, ax
    mov fs, ax
    mov gs, ax
    
    jmp 0x20:long_mode_init

bits 64
long_mode_init:
    mov rsp, 0x9000
    jmp LONG_MODE_CODE